//
// Two-stage robust resource-constrained project scheduling problem (RCPSP) with uncertain activity durations,
// as in Bold and Goerigk (2021), "A compact reformulation of the two-stage robust resource-constrained project
// scheduling problem", Computers & Operations Research (arXiv:2004.06547). The problem was introduced by
// Bruni et al. (2017), Omega 71:66-84, whose instances are the same.
//
// Instances: the 480 PSPLIB j30 instances (Kolisch and Sprecher, 1997), activities 0 and n+1 being the dummy
// source and sink. Nominal durations theta_i are those of PSPLIB, deviations are thetahat_i = ceil(theta_i / 2).
//
// First stage (sufficient selection, resource-flow formulation of Artigues et al., 2003):
//   y_ij in {0,1}  for i != j, i != n+1, j != 0     (y_ij = 1 if j cannot start before i is finished)
//   f_ijk >= 0     resource flows, f_ijk <= R_k y_ij
//   sum_i f_ijk = r_jk (j != 0),  sum_j f_ijk = r_ik (i != n+1),  r_0k = r_{n+1}k = R_k
//   y_ij = 1 for every precedence (i,j) of the project
// Second stage (start times, makespan):
//   min S_{n+1}  s.t.  S_j - S_i >= theta_i + thetahat_i u_i - M (1 - y_ij),  S >= 0,   M = sum_i (theta_i + thetahat_i)
// Uncertainty set (budgeted): { u in [0,1]^n : sum_i u_i <= Gamma },  Gamma in {3, 5, 7}.
// The uncertain parameter of activity i (1 <= i <= n) is u_<i-1>.
//
#include <cmath>
#include <fstream>
#include <iostream>
#include <regex>
#include <sstream>

#include "../to_files.h"

using namespace idol;

struct Project {
    unsigned int n_jobs = 0; // including source and sink
    std::vector<std::vector<unsigned int>> successors;
    std::vector<double> duration;
    std::vector<std::vector<double>> request; // [job][resource]
    std::vector<double> availability;
};

std::vector<double> numbers(const std::string& t_line) {
    std::vector<double> result;
    const std::regex number(R"(\d+)");
    for (auto it = std::sregex_iterator(t_line.begin(), t_line.end(), number) ; it != std::sregex_iterator() ; ++it) {
        result.push_back(std::stod(it->str()));
    }
    return result;
}

Project read_project(const std::filesystem::path& t_path) {
    std::ifstream file(t_path);
    if (!file) { throw std::runtime_error("Could not open " + t_path.string()); }
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(file, line)) { lines.push_back(line); }

    Project result;
    unsigned int n_resources = 0;
    for (const auto& l : lines) {
        if (l.starts_with("jobs (incl. supersource/sink )")) { result.n_jobs = (unsigned int) numbers(l)[0]; }
        if (l.find("- renewable") != std::string::npos) { n_resources = (unsigned int) numbers(l)[0]; }
    }
    result.successors.resize(result.n_jobs);
    result.duration.resize(result.n_jobs);
    result.request.assign(result.n_jobs, std::vector<double>(n_resources));

    for (unsigned int k = 0 ; k < lines.size() ; ++k) {
        if (lines[k].starts_with("PRECEDENCE RELATIONS:")) {
            for (unsigned int j = 0 ; j < result.n_jobs ; ++j) {
                const auto v = numbers(lines[k + 2 + j]); // jobnr, #modes, #successors, successors...
                for (unsigned int s = 3 ; s < v.size() ; ++s) { result.successors[(unsigned int) v[0] - 1].push_back((unsigned int) v[s] - 1); }
            }
        }
        if (lines[k].starts_with("REQUESTS/DURATIONS:")) {
            for (unsigned int j = 0 ; j < result.n_jobs ; ++j) {
                const auto v = numbers(lines[k + 3 + j]); // jobnr, mode, duration, requests...
                result.duration[(unsigned int) v[0] - 1] = v[2];
                for (unsigned int r = 0 ; r < n_resources ; ++r) { result.request[(unsigned int) v[0] - 1][r] = v[3 + r]; }
            }
        }
        if (lines[k].starts_with("RESOURCEAVAILABILITIES:")) {
            result.availability = numbers(lines[k + 2]);
        }
    }
    if (result.availability.size() != n_resources) { throw std::runtime_error("Could not parse " + t_path.string()); }
    return result;
}

std::tuple<Model, Robust::Description, Bilevel::Description> build_model(Env& t_env, const Project& t_project) {

    Model model(t_env);
    Model uncertainty_set(t_env);
    const unsigned int N = t_project.n_jobs;       // activities 0, ..., N-1 (0 = source, N-1 = sink)
    const unsigned int sink = N - 1;
    const unsigned int K = t_project.availability.size();

    std::vector<double> deviation(N);
    double M = 0;
    for (unsigned int i = 0 ; i < N ; ++i) {
        deviation[i] = std::ceil(.5 * t_project.duration[i]);
        M += t_project.duration[i] + deviation[i];
    }
    const auto request = [&](unsigned int t_i, unsigned int t_k) {
        return (t_i == 0 || t_i == sink) ? t_project.availability[t_k] : t_project.request[t_i][t_k];
    };
    const auto& u = uncertainty_set.add_vars(Dim<1>(N - 2), 0, 1, Continuous, 0, "u");

    Robust::Description robust_description(uncertainty_set);
    Bilevel::Description bilevel_description(t_env);

    const auto suffix = [](auto... t_indices) { std::string result; ((result += "_" + std::to_string(t_indices)), ...); return result; };
    const auto is_arc = [&](unsigned int t_i, unsigned int t_j) { return t_i != t_j && t_i != sink && t_j != 0; };

    std::map<std::pair<unsigned int, unsigned int>, Var> y;
    std::map<std::tuple<unsigned int, unsigned int, unsigned int>, Var> f;
    for (unsigned int i = 0 ; i < N ; ++i) {
        for (unsigned int j = 0 ; j < N ; ++j) {
            if (!is_arc(i, j)) { continue; }
            y.emplace(std::make_pair(i, j), model.add_var(0, 1, Binary, 0, "y" + suffix(i, j)));
        }
    }
    for (unsigned int i = 0 ; i < N ; ++i) {
        for (unsigned int j = 0 ; j < N ; ++j) {
            if (!is_arc(i, j)) { continue; }
            for (unsigned int k = 0 ; k < K ; ++k) {
                f.emplace(std::make_tuple(i, j, k), model.add_var(0, Inf, Continuous, 0, "f" + suffix(i, j, k)));
            }
        }
    }
    std::vector<Var> S;
    for (unsigned int i = 0 ; i < N ; ++i) {
        S.push_back(model.add_var(0, Inf, Continuous, 0, "S" + suffix(i)));
        bilevel_description.make_lower_level(S.back());
    }

    // First stage
    for (unsigned int i = 0 ; i < N ; ++i) {
        for (const unsigned int j : t_project.successors[i]) {
            model.add_ctr(y.at({ i, j }) >= 1, "precedence" + suffix(i, j));
        }
    }
    for (const auto& [key, var] : f) {
        const auto& [i, j, k] = key;
        model.add_ctr(var <= t_project.availability[k] * y.at({ i, j }), "flow_bound" + suffix(i, j, k));
    }
    for (unsigned int j = 1 ; j < N ; ++j) {
        for (unsigned int k = 0 ; k < K ; ++k) {
            AffExpr<Var> inflow;
            for (unsigned int i = 0 ; i < N ; ++i) { if (is_arc(i, j)) { inflow += f.at({ i, j, k }); } }
            model.add_ctr(std::move(inflow) == request(j, k), "flow_in" + suffix(j, k));
        }
    }
    for (unsigned int i = 0 ; i < sink ; ++i) {
        for (unsigned int k = 0 ; k < K ; ++k) {
            AffExpr<Var> outflow;
            for (unsigned int j = 0 ; j < N ; ++j) { if (is_arc(i, j)) { outflow += f.at({ i, j, k }); } }
            model.add_ctr(std::move(outflow) == request(i, k), "flow_out" + suffix(i, k));
        }
    }

    // Second stage
    for (const auto& [key, var] : y) {
        const auto& [i, j] = key;
        const auto c = model.add_ctr(S[j] - S[i] - M * var >= t_project.duration[i] - M, "start" + suffix(i, j));
        if (i != 0 && deviation[i] > 0) {
            robust_description.set_uncertain_rhs(c, deviation[i] * u[i - 1]);
        }
        bilevel_description.make_lower_level(c);
    }

    model.set_obj_expr(S[sink]);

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
        if (entry.path().extension() == ".sm") { files.insert(entry.path()); }
    }

    Env env;
    for (const auto& file : files) {
        const auto project = read_project(file);
        const auto folder = destination_folder / file.stem();
        to_files(build_model(env, project), folder / "models" / "uncertain_rhs");
        generate_budgeted_uncertainty_set_files(Dim<1>(project.n_jobs - 2), { 3., 5., 7. }, Continuous, folder / "uncertainty_sets");
    }

    return 0;
}
