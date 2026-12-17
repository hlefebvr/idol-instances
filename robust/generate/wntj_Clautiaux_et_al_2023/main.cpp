//
// Two-stage robust single-machine scheduling minimizing the weighted number of tardy jobs (1|r_j|sum w_j U_j) with
// uncertain penalties, from Clautiaux, Detienne, Lefebvre (2023), "A two-stage robust approach for minimizing the
// weighted number of tardy jobs with objective uncertainty", Journal of Scheduling 26:169-191.
//
// Raw data: the instances instance_n<N>_r<R1>_d<R2>_<k>.txt of the authors (one line per job:
// w r d p tau deltabar f, i.e., weight, release date, deadline, processing time, repair time, maximum penalty,
// outsourcing cost), generated as in Section 5.2.
//
// Job occurrences (Section 2.2): every job i is an occurrence (r_i, d_i); for every job j with r_i < r_j, d_i > d_j
// and r_i + p_i + p_j <= d_j, an occurrence (r_i, d_j) of i is added. Occurrences are sorted by non-decreasing
// deadline, ties broken by non-decreasing release date (Dominance rule 2). G_j are the occurrences of job j.
//
// Model "P" (problem (P), Section 2.2):
//   min_{U in {0,1}^J} sum_j [w_j U_j + f_j (1 - U_j)] + max_{xi in Xi} min_{(y,z,t)} sum_k (deltabar_k xi_j(k) - f_k) y_k - deltabar_k xi_j(k) z_k
//   s.t. sum_{k in G_j} y_k <= 1 - U_j,  z_k <= y_k,  t_k <= dbar_k,  t_k - t_{k-1} - (p_k y_k + tau_k z_k) >= 0,
//        t_k - (p_k y_k + tau_k z_k) - M_k y_k >= r_k - M_k,  y, z binary, t >= 0,
// where the processing time rho_k = p_k y_k + tau_k z_k of (10) is substituted, and M_k = max(0, r_k - min_{l > k} r_l)
// (M_k = 0 for the last occurrence), which makes (15) redundant for unscheduled occurrences.
// Model "order_fixing" (problem (P~), Section 4.1): the occurrences x_k are selected in the first stage,
//   sum_{k in G_j} x_k + U_j = 1, and the recourse satisfies y_k <= x_k instead of sum_{k in G_j} y_k <= 1 - U_j.
//
// Uncertainty: Xi = { xi in [0,1]^J : sum_j xi_j <= Gamma }, Gamma in {1, 2, 3} for 5 jobs, {1, ..., 7} for 10 jobs
// and {1, ..., 10} otherwise.
//
#include <algorithm>
#include <fstream>
#include <iostream>
#include <regex>

#include "../to_files.h"

using namespace idol;

struct Job { double w, r, d, p, tau, deltabar, f; };
struct Occurrence { unsigned int job; double r, d; };

std::vector<Job> read_jobs(const std::filesystem::path& t_path) {
    std::ifstream file(t_path);
    if (!file) { throw std::runtime_error("Could not open " + t_path.string()); }
    unsigned int n;
    file >> n;
    std::vector<Job> result(n);
    for (auto& job : result) {
        file >> job.w >> job.r >> job.d >> job.p >> job.tau >> job.deltabar >> job.f;
    }
    if (!file) { throw std::runtime_error("Could not parse " + t_path.string()); }
    return result;
}

std::vector<Occurrence> make_occurrences(const std::vector<Job>& t_jobs) {
    std::vector<Occurrence> result;
    for (unsigned int i = 0 ; i < t_jobs.size() ; ++i) {
        const auto& job_i = t_jobs[i];
        std::vector<double> deadlines = { job_i.d };
        for (const auto& job_j : t_jobs) {
            if (job_i.r < job_j.r && job_i.d > job_j.d && job_i.r + job_i.p + job_j.p <= job_j.d) {
                deadlines.push_back(job_j.d);
            }
        }
        std::sort(deadlines.begin(), deadlines.end());
        deadlines.erase(std::unique(deadlines.begin(), deadlines.end()), deadlines.end());
        for (const double d : deadlines) { result.push_back({ i, job_i.r, d }); }
    }
    std::stable_sort(result.begin(), result.end(), [](const Occurrence& a, const Occurrence& b) {
        return std::make_pair(a.d, a.r) < std::make_pair(b.d, b.r);
    });
    return result;
}

std::tuple<Model, Robust::Description, Bilevel::Description> build_model(Env& t_env, const std::vector<Job>& t_jobs, bool t_order_fixing) {

    const auto occurrences = make_occurrences(t_jobs);
    const unsigned int J = t_jobs.size();
    const unsigned int K = occurrences.size();

    Model model(t_env);
    Model uncertainty_set(t_env);

    const auto& U = model.add_vars(Dim<1>(J), 0, 1, Binary, 0, "U");
    const auto& y = model.add_vars(Dim<1>(K), 0, 1, Binary, 0, "y");
    const auto& z = model.add_vars(Dim<1>(K), 0, 1, Binary, 0, "z");
    const auto& t = model.add_vars(Dim<1>(K), 0, Inf, Continuous, 0, "t");
    const auto& xi = uncertainty_set.add_vars(Dim<1>(J), 0, 1, Continuous, 0, "u");

    Robust::Description robust_description(uncertainty_set);
    Bilevel::Description bilevel_description(t_env);

    std::vector<std::vector<unsigned int>> G(J);
    for (unsigned int k = 0 ; k < K ; ++k) { G[occurrences[k].job].push_back(k); }

    // Non-anticipativity
    if (t_order_fixing) {
        const auto& x = model.add_vars(Dim<1>(K), 0, 1, Binary, 0, "x");
        for (unsigned int j = 0 ; j < J ; ++j) {
            model.add_ctr(idol_Sum(k, G[j], x[k]) + U[j] == 1, "sequence_" + std::to_string(j));
        }
        for (unsigned int k = 0 ; k < K ; ++k) {
            bilevel_description.make_lower_level(model.add_ctr(y[k] <= x[k], "linking_" + std::to_string(k)));
        }
    } else {
        for (unsigned int j = 0 ; j < J ; ++j) {
            bilevel_description.make_lower_level(model.add_ctr(idol_Sum(k, G[j], y[k]) + U[j] <= 1, "linking_" + std::to_string(j)));
        }
    }

    // Schedule feasibility (10)-(18)
    for (unsigned int k = 0 ; k < K ; ++k) {
        const auto& occ = occurrences[k];
        const auto& job = t_jobs[occ.job];
        const auto rho = job.p * y[k] + job.tau * z[k];
        double min_later_release = Inf;
        for (unsigned int l = k + 1 ; l < K ; ++l) { min_later_release = std::min(min_later_release, occurrences[l].r); }
        const double M = k + 1 < K ? std::max(0., occ.r - min_later_release) : 0.;
        const auto name = std::to_string(k);
        bilevel_description.make_lower_level(model.add_ctr(z[k] <= y[k], "fix_if_scheduled_" + name));
        bilevel_description.make_lower_level(model.add_ctr(t[k] <= occ.d, "deadline_" + name));
        if (k > 0) {
            bilevel_description.make_lower_level(model.add_ctr(t[k] - t[k - 1] - rho >= 0, "non_overlap_" + name));
        }
        bilevel_description.make_lower_level(model.add_ctr(t[k] - rho - M * y[k] >= occ.r - M, "release_date_" + name));
    }

    // Objective
    AffExpr<Var> objective;
    double constant = 0;
    for (unsigned int j = 0 ; j < J ; ++j) {
        objective += (t_jobs[j].w - t_jobs[j].f) * U[j];
        constant += t_jobs[j].f;
    }
    for (unsigned int k = 0 ; k < K ; ++k) {
        const auto& job = t_jobs[occurrences[k].job];
        objective += -job.f * y[k];
        robust_description.set_uncertain_obj(y[k], job.deltabar * xi[occurrences[k].job]);
        robust_description.set_uncertain_obj(z[k], -job.deltabar * xi[occurrences[k].job]);
    }
    model.set_obj_expr(std::move(objective) + constant);

    for (const auto& var : model.vars()) {
        const auto& name = var.name();
        if (name.starts_with("y_") || name.starts_with("z_") || name.starts_with("t_")) {
            bilevel_description.make_lower_level(var);
        }
    }

    return { std::move(model), std::move(robust_description), std::move(bilevel_description) };
}

int main(int t_argc, const char** t_argv) {

    if (t_argc != 3) {
        std::cerr << "Usage: " << t_argv[0] << " <src_folder> <destination_folder>\n";
        return 1;
    }

    const std::filesystem::path src_folder = t_argv[1];
    const std::filesystem::path destination_folder = t_argv[2];

    std::set<std::filesystem::path> files;
    for (const auto& entry : std::filesystem::directory_iterator(src_folder)) {
        if (std::regex_match(entry.path().filename().string(), std::regex(R"(instance_n\d+_r\d+_d\d+_\d+\.txt)"))) {
            files.insert(entry.path());
        }
    }

    Env env;
    for (const auto& file : files) {
        const auto jobs = read_jobs(file);
        const auto folder = destination_folder / file.stem();
#ifdef ORDER_FIXING
        to_files(build_model(env, jobs, true), folder / "models" / "order_fixing");
#else
        to_files(build_model(env, jobs, false), folder / "models" / "P");
#endif
        const unsigned int max_gamma = jobs.size() <= 5 ? 3 : jobs.size() <= 10 ? 7 : 10;
        std::list<double> gammas;
        for (unsigned int gamma = 1 ; gamma <= max_gamma ; ++gamma) { gammas.push_back(gamma); }
        generate_budgeted_uncertainty_set_files(Dim<1>(jobs.size()), gammas, Continuous, folder / "uncertainty_sets");
    }

    return 0;
}
