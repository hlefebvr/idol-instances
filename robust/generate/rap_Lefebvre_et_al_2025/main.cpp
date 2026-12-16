//
// Resource allocation problem (RAP) with uncertain demands, linear version of the RAP of
// Lefebvre, Malaguti, Monaci, "Exact approaches for convex adjustable robust optimization" Mathematical Programming 218:439-476 (2025),
// Section 5.2. The deterministic problem is due to Luedtke (2010).
//
// The paper considers a congested (convex quadratic) variant, sum_j y_ij + b_i (sum_j y_ij)^2 <= x_i. Here, we use
// the linear (uncongested) version (18a)-(18e), i.e., b_i = 0:
//
//   min  sum_i c_i x_i   s.t. x >= 0 and, for all xi in U, there exists y >= 0 with
//        sum_j y_ij <= x_i                                  for each resource i
//        sum_i mu_ij y_ij >= dbar_j + dtilde_j xi_j          for each customer j
//
// with dtilde_j = r dbar_j, r in {0.25, 0.5} (suffix _r25, _r50 of the instance name). Uncertainty sets:
//   - budgeted-<Gamma>:  { xi in [0,1]^J : sum_j xi_j <= Gamma },              Gamma = floor(p |J|), p in {0.1, 0.2, 0.3}
//   - knapsack-<Gamma>:  { xi in [0,1]^J : sum_j dtilde_j xi_j <= beta },      beta = ceil(Gamma sum_j dtilde_j / |J|)
//
// The raw instances instance_S<I>_C<J>__<k>.txt are those of
// https://github.com/hlefebvr/AD-convex-adjustable-robust-optimization (RAP/data); the congestion factors b_i they
// contain are not used.
//
#include <cmath>
#include <fstream>
#include <iostream>
#include <regex>

#include "../to_files.h"

using namespace idol;

struct Instance {
    unsigned int n_resources = 0, n_customers = 0;
    std::vector<double> unit_cost, congestion, demand;
    std::vector<std::vector<double>> service_rate; // [resource][customer]
};

Instance read_instance(const std::filesystem::path& t_path) {
    std::ifstream file(t_path);
    if (!file) { throw std::runtime_error("Could not open " + t_path.string()); }
    Instance result;
    file >> result.n_resources >> result.n_customers;
    result.unit_cost.resize(result.n_resources);
    result.congestion.resize(result.n_resources);
    result.demand.resize(result.n_customers);
    result.service_rate.assign(result.n_resources, std::vector<double>(result.n_customers));
    for (unsigned int i = 0 ; i < result.n_resources ; ++i) { file >> result.unit_cost[i] >> result.congestion[i]; }
    for (unsigned int j = 0 ; j < result.n_customers ; ++j) { file >> result.demand[j]; }
    for (unsigned int i = 0 ; i < result.n_resources ; ++i) {
        for (unsigned int j = 0 ; j < result.n_customers ; ++j) { file >> result.service_rate[i][j]; }
    }
    if (!file) { throw std::runtime_error("Could not parse " + t_path.string()); }
    return result;
}

std::tuple<Model, Robust::Description, Bilevel::Description> build_model(Env& t_env, const Instance& t_instance, double t_ratio) {

    Model model(t_env);
    Model uncertainty_set(t_env);
    const auto I = t_instance.n_resources;
    const auto J = t_instance.n_customers;

    const auto& x = model.add_vars(Dim<1>(I), 0, Inf, Continuous, 0, "x");
    const auto& y = model.add_vars(Dim<2>(I, J), 0, Inf, Continuous, 0, "y");
    const auto& xi = uncertainty_set.add_vars(Dim<1>(J), 0, 1, Continuous, 0, "u");

    Robust::Description robust_description(uncertainty_set);
    Bilevel::Description bilevel_description(t_env);

    for (unsigned int i = 0 ; i < I ; ++i) {
        const auto c = model.add_ctr(idol_Sum(j, Range(J), y[i][j]) <= x[i], "allocation_" + std::to_string(i));
        bilevel_description.make_lower_level(c);
    }

    for (unsigned int j = 0 ; j < J ; ++j) {
        const auto c = model.add_ctr(idol_Sum(i, Range(I), t_instance.service_rate[i][j] * y[i][j]) >= t_instance.demand[j], "demand_" + std::to_string(j));
        robust_description.set_uncertain_rhs(c, t_ratio * t_instance.demand[j] * xi[j]);
        bilevel_description.make_lower_level(c);
    }

    model.set_obj_expr(idol_Sum(i, Range(I), t_instance.unit_cost[i] * x[i]));

    for (const auto& var : model.vars()) {
        if (var.name().starts_with("y_")) {
            bilevel_description.make_lower_level(var);
        }
    }

    return { std::move(model), std::move(robust_description), std::move(bilevel_description) };
}

Model build_knapsack_uncertainty_set(Env& t_env, const Instance& t_instance, double t_ratio, double t_Gamma) {
    Model result(t_env);
    const auto J = t_instance.n_customers;
    const auto& xi = result.add_vars(Dim<1>(J), 0, 1, Continuous, 0, "u");
    double sum_deviations = 0;
    for (unsigned int j = 0 ; j < J ; ++j) { sum_deviations += t_ratio * t_instance.demand[j]; }
    const double beta = std::ceil(t_Gamma * sum_deviations / J);
    result.add_ctr(idol_Sum(j, Range(J), t_ratio * t_instance.demand[j] * xi[j]) <= beta, "knapsack");
    return result;
}

int main(int t_argc, const char** t_argv) {

    if (t_argc != 3) {
        std::cerr << "Usage: " << t_argv[0] << " <src_folder> <destination_folder>\n";
        return 1;
    }

    const std::filesystem::path src_folder = t_argv[1];
    const std::filesystem::path destination_folder = t_argv[2];
    const std::regex pattern(R"(instance_S(\d+)_C(\d+)__(\d+)\.txt)");

    std::set<std::filesystem::path> files;
    for (const auto& entry : std::filesystem::directory_iterator(src_folder)) {
        if (std::regex_match(entry.path().filename().string(), pattern)) { files.insert(entry.path()); }
    }

    Env env;
    for (const auto& file : files) {
        std::smatch match;
        const auto filename = file.filename().string();
        std::regex_match(filename, match, pattern);
        const auto instance = read_instance(file);

        for (const auto& [ratio, suffix] : std::vector<std::pair<double, std::string>>{ { .25, "r25" }, { .5, "r50" } }) {
            const auto folder = destination_folder / ("rap_S" + match[1].str() + "_C" + match[2].str() + "_" + match[3].str() + "_" + suffix);
            to_files(build_model(env, instance, ratio), folder / "models" / "uncertain_rhs");

            std::list<double> Gammas;
            for (const double p : { .1, .2, .3 }) { Gammas.push_back(std::floor(p * instance.n_customers + 1e-9)); }
            generate_budgeted_uncertainty_set_files(Dim<1>(instance.n_customers), Gammas, Continuous, folder / "uncertainty_sets");
            for (const double Gamma : Gammas) {
                idol_instances::write_lp(build_knapsack_uncertainty_set(env, instance, ratio, Gamma),
                                         folder / "uncertainty_sets" / ("knapsack-" + idol_instances::format_number(Gamma) + ".lp"));
            }
        }
    }

    return 0;
}
