//
// Two-stage robust single-machine scheduling with uncertain start-time dependent costs, from
//   S. Rodríguez-Ballesteros, J. Alcaraz, L. Anton-Sanchez, M. Goerigk, D. Henke (2026). A robust optimization
//   approach for scheduling with uncertain start-time dependent costs. Computers & Operations Research 196, 107637.
//   arXiv:2604.15161.
//
// The raw data are the 160 instances Problem_n<n>_g4_c1.2_run<k>.txt of the authors' repository
// (https://github.com/soofiarodriguez/Robust-Scheduling-Uncertainty, Instances.zip): durations d_j, nominal
// start-time costs cbar_jt and maximal deviations chat_jt, for t = 0, ..., T - 1 (T = number of columns).
//
//   min_{y in Y} max_{c in U} min_{x in X(y)} sum_{j,t} c_jt x_jt,     c_jt = cbar_jt + chat_jt u_jt,
//
// Y: complete orders, y_ij + y_ji = 1 and y_ij + y_jk <= 1 + y_ik (first stage).
// X(y): each job starts once, sum_t x_jt = 1, and if y_ij = 1, job j starts after job i completes (second stage).
//
// Two models:
//   - time_indexed: the paper's constraints (12), for every ordered pair (i, j) and t,
//         sum_{s >= t} x_is + sum_{s <= t + d_i - 1} x_js <= 1 when y_ij = 1,
//     written with the cumulative variables X_jt = sum_{s <= t} x_js as
//         X_{j, min(t + d_i - 1, T - 1)} - X_{i, t - 1} + y_ij <= 1     (X_{i, -1} = 0).
//     This is the same polytope in x (X is a linear function of x), so for a fixed order the second stage is
//     integral (Lemma 3 of the paper) and x is declared continuous.
//   - start_time_big_m: start times S_j = sum_t t x_jt (continuous, second stage) and
//     S_j - S_i >= d_i - M_ij (1 - y_ij), M_ij = T - 1 + d_i, with binary x. Exact for binary x only (with continuous x
//     the recourse is a relaxation); much smaller, weaker LP relaxation.
//
// Uncertainty sets (u_<j>_<t>): continuous_budgeted-<Gamma> = { u in [0,1]^{n x T} : sum u <= Gamma } and
// discrete_budgeted-<Gamma> (u binary), with Gamma = ceil(u n / 100) for the (n, u) settings of the paper:
// continuous for n >= 15 (compact formulation), discrete for n <= 15 (iterative discrete method).
//
#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <regex>
#include <set>
#include <sstream>

#include "../to_files.h"

using namespace idol;

struct Instance {
    std::string name;
    unsigned int n = 0, T = 0;
    std::vector<int> duration;
    std::vector<std::vector<double>> cost, deviation;   // [job][time]
};

std::vector<double> read_numbers(const std::string& t_line) {
    std::vector<double> result;
    std::istringstream ss(std::regex_replace(t_line, std::regex(R"([^0-9.eE+-]+)"), " "));
    double value;
    while (ss >> value) { result.push_back(value); }
    return result;
}

Instance read_instance(const std::filesystem::path& t_path) {
    std::ifstream file(t_path);
    if (!file) { throw std::runtime_error("Could not open " + t_path.string()); }
    Instance result;
    result.name = t_path.stem().string();
    std::string line;
    std::vector<std::vector<double>>* matrix = nullptr;
    while (std::getline(file, line)) {
        if (line.starts_with("Jobs")) {
            result.n = (unsigned int) read_numbers(line.substr(line.find('=') + 1)).at(0);
        } else if (line.starts_with("Durations")) {
            for (const double d : read_numbers(line.substr(line.find('=') + 1))) { result.duration.push_back((int) d); }
        } else if (line.starts_with("Nominal cost")) {
            matrix = &result.cost;
        } else if (line.starts_with("Max. deviation cost")) {
            matrix = &result.deviation;
        } else if (matrix) {
            const auto row = read_numbers(line);
            if (!row.empty()) { matrix->push_back(row); }
        }
    }
    if (result.duration.size() != result.n || result.cost.size() != result.n || result.deviation.size() != result.n) {
        throw std::runtime_error("Inconsistent number of jobs in " + t_path.string());
    }
    result.T = result.cost[0].size();
    for (unsigned int j = 0 ; j < result.n ; ++j) {
        if (result.cost[j].size() != result.T || result.deviation[j].size() != result.T) {
            throw std::runtime_error("Inconsistent horizon in " + t_path.string());
        }
    }
    return result;
}

std::string name(const std::string& t_prefix, unsigned int t_i, unsigned int t_j) {
    return t_prefix + "_" + std::to_string(t_i) + "_" + std::to_string(t_j);
}

// First stage: order variables y_<i>_<j> (i != j) and the constraints of Y
std::vector<std::vector<std::optional<Var>>> add_order(Model& t_model, unsigned int t_n) {
    std::vector<std::vector<std::optional<Var>>> y(t_n, std::vector<std::optional<Var>>(t_n));
    for (unsigned int i = 0 ; i < t_n ; ++i) {
        for (unsigned int j = 0 ; j < t_n ; ++j) {
            if (i != j) { y[i][j] = t_model.add_var(0, 1, Binary, 0, name("y", i, j)); }
        }
    }
    for (unsigned int i = 0 ; i < t_n ; ++i) {
        for (unsigned int j = i + 1 ; j < t_n ; ++j) {
            t_model.add_ctr(*y[i][j] + *y[j][i] == 1, name("order", i, j));
        }
    }
    for (unsigned int i = 0 ; i < t_n ; ++i) {
        for (unsigned int j = 0 ; j < t_n ; ++j) {
            for (unsigned int k = 0 ; k < t_n ; ++k) {
                if (i == j || j == k || i == k) { continue; }
                t_model.add_ctr(*y[i][j] + *y[j][k] - *y[i][k] <= 1,
                                "trans_" + std::to_string(i) + "_" + std::to_string(j) + "_" + std::to_string(k));
            }
        }
    }
    return y;
}

std::tuple<Model, Robust::Description, Bilevel::Description>
build_model(Env& t_env, const Instance& t_instance, bool t_time_indexed) {

    const unsigned int n = t_instance.n, T = t_instance.T;

    Model model(t_env);
    Model uncertainty_set(t_env);
    const auto u = uncertainty_set.add_vars(Dim<2>(n, T), 0, 1, Continuous, 0, "u");
    Robust::Description robust_description(uncertainty_set);
    Bilevel::Description bilevel_description(t_env);

    const auto y = add_order(model, n);

    // Second stage: start variables x_<j>_<t>, with the nominal costs; the deviations enter the objective
    const auto x = model.add_vars(Dim<2>(n, T), 0, 1, t_time_indexed ? Continuous : Binary, 0, "x");
    for (unsigned int j = 0 ; j < n ; ++j) {
        for (unsigned int t = 0 ; t < T ; ++t) {
            model.set_var_obj(x[j][t], t_instance.cost[j][t]);
            robust_description.set_uncertain_obj(x[j][t], t_instance.deviation[j][t] * u[j][t]);
            bilevel_description.make_lower_level(x[j][t]);
        }
        const auto c = model.add_ctr(idol_Sum(t, Range(T), x[j][t]) == 1, "start_" + std::to_string(j));
        bilevel_description.make_lower_level(c);
    }

    if (t_time_indexed) {
        // cumulative variables X_<j>_<t> = sum_{s <= t} x_js
        const auto X = model.add_vars(Dim<2>(n, T), 0, 1, Continuous, 0, "X");
        for (unsigned int j = 0 ; j < n ; ++j) {
            for (unsigned int t = 0 ; t < T ; ++t) {
                bilevel_description.make_lower_level(X[j][t]);
                const auto c = t == 0 ? model.add_ctr(X[j][t] - x[j][t] == 0, name("cum", j, t))
                                      : model.add_ctr(X[j][t] - X[j][t - 1] - x[j][t] == 0, name("cum", j, t));
                bilevel_description.make_lower_level(c);
            }
        }
        for (unsigned int i = 0 ; i < n ; ++i) {
            for (unsigned int j = 0 ; j < n ; ++j) {
                if (i == j) { continue; }
                for (unsigned int t = 0 ; t < T ; ++t) {
                    const unsigned int s = std::min<unsigned int>(t + t_instance.duration[i] - 1, T - 1);
                    const auto c = t == 0 ? model.add_ctr(X[j][s] + *y[i][j] <= 1, "prec_" + std::to_string(i) + "_" + std::to_string(j) + "_" + std::to_string(t))
                                          : model.add_ctr(X[j][s] - X[i][t - 1] + *y[i][j] <= 1, "prec_" + std::to_string(i) + "_" + std::to_string(j) + "_" + std::to_string(t));
                    bilevel_description.make_lower_level(c);
                }
            }
        }
    } else {
        // start times S_<j> = sum_t t x_jt
        std::vector<Var> S;
        for (unsigned int j = 0 ; j < n ; ++j) {
            S.emplace_back(model.add_var(0, T - 1, Continuous, 0, "S_" + std::to_string(j)));
            bilevel_description.make_lower_level(S.back());
            const auto c = model.add_ctr(S.back() - idol_Sum(t, Range(T), (double) t * x[j][t]) == 0, "start_time_" + std::to_string(j));
            bilevel_description.make_lower_level(c);
        }
        for (unsigned int i = 0 ; i < n ; ++i) {
            for (unsigned int j = 0 ; j < n ; ++j) {
                if (i == j) { continue; }
                const double M = T - 1. + t_instance.duration[i];
                // S_j - S_i - M y_ij >= d_i - M
                const auto c = model.add_ctr(S[j] - S[i] - M * *y[i][j] >= t_instance.duration[i] - M, name("prec", i, j));
                bilevel_description.make_lower_level(c);
            }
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
        if (std::regex_match(entry.path().filename().string(), std::regex(R"(Problem_n\d+_g4_c1\.2_run\d+\.txt)"))) {
            files.insert(entry.path());
        }
    }

    for (const auto& file : files) {
        Env env;
        const auto instance = read_instance(file);
        const auto folder = destination_folder / instance.name;
        to_files(build_model(env, instance, true), folder / "models" / "time_indexed");
        to_files(build_model(env, instance, false), folder / "models" / "start_time_big_m");

        // Gamma = ceil(u n / 100) for the uncertainty levels u (in %) used in the paper for this n, computed in integers:
        // continuous sets for the compact formulation (Tables 2, 3 and 8), discrete sets for the iterative discrete
        // method (Tables 5 and 9)
        const auto gamma = [&](unsigned int t_u) { return (double) ((t_u * instance.n + 99) / 100); };
        const std::map<unsigned int, std::vector<unsigned int>> continuous_levels {
            { 15, { 30, 50, 70 } }, { 20, { 30, 50, 70 } }, { 25, { 10, 20, 30, 50 } },
            { 30, { 10, 20, 30 } }, { 35, { 10, 20 } }, { 40, { 10, 20 } }
        };
        const std::map<unsigned int, std::vector<unsigned int>> discrete_levels {
            { 5, { 20, 30 } }, { 10, { 20, 30 } }, { 15, { 20, 30 } }
        };
        if (const auto it = continuous_levels.find(instance.n) ; it != continuous_levels.end()) {
            for (const unsigned int u : it->second) {
                Env set_env;
                idol_instances::write_mps(build_budgeted_uncertainty_set(set_env, Dim<2>(instance.n, instance.T), gamma(u), Continuous),
                                          folder / "uncertainty_sets", "continuous_budgeted-" + idol_instances::format_number(gamma(u)));
            }
        }
        if (const auto it = discrete_levels.find(instance.n) ; it != discrete_levels.end()) {
            for (const unsigned int u : it->second) {
                Env set_env;
                idol_instances::write_mps(build_budgeted_uncertainty_set(set_env, Dim<2>(instance.n, instance.T), gamma(u), Binary),
                                          folder / "uncertainty_sets", "discrete_budgeted-" + idol_instances::format_number(gamma(u)));
            }
        }
        std::cout << instance.name << std::endl;
    }

    return 0;
}
