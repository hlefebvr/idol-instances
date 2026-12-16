//
// Robust bilevel UFLP with a wait-and-see follower, from
//   H. Lefebvre, J. Thürauf (2026). Robust Bilevel Optimization with a Wait-and-See Follower:
//   A Column-and-Constraint Generation Approach. https://optimization-online.org/?p=34583
//
// Imported from hlefebvr/idol-robust (wait-and-see-follower/uflp).
//
// Source data:
//   src/base/Cap_F<F>_C<C>.txt                         base facility location instance (Cheng et al. 2021 format)
//   src/follower_objective/Cap_F<F>_C<C>.txt_<d>_<s>_<k>.txt
//                                                      follower per-unit costs, obtained by perturbing the leader's
//                                                      costs with multiplicative Gaussian noise N(1, s/100)
//
// Output instance name: uflp_F<F>_C<C>_d<d>_s<s>_<k>
//
#include <filesystem>
#include <fstream>
#include <iostream>
#include <regex>
#include <set>
#include "../to_files.h"
#include "idol/mixed-integer/problems/facility-location-problem/FLP_Instance.h"

using namespace idol;

struct Instance : public Problems::FLP::Instance {
    std::vector<std::vector<double>> follower_transportation_costs;
    std::vector<double> follower_penalties;

    Instance(const std::string& t_base_instance, const std::string& t_follower_objective, double t_d)
        : Problems::FLP::Instance(Problems::FLP::read_instance_2021_Cheng_et_al(t_base_instance, t_d, false, false)) {

        std::ifstream file(t_follower_objective);
        if (!file.is_open()) {
            throw Exception("Could not open " + t_follower_objective);
        }

        unsigned int n_facilities, n_customers;
        file >> n_facilities >> n_customers;
        if (n_facilities != this->n_facilities() || n_customers != this->n_customers()) {
            throw Exception("Dimension mismatch between " + t_base_instance + " and " + t_follower_objective);
        }

        follower_transportation_costs.assign(n_facilities, std::vector<double>(n_customers));
        for (unsigned int i = 0 ; i < n_facilities ; ++i) {
            for (unsigned int j = 0 ; j < n_customers ; ++j) {
                file >> follower_transportation_costs[i][j];
            }
        }

        follower_penalties.resize(n_customers);
        for (unsigned int j = 0 ; j < n_customers ; ++j) {
            file >> follower_penalties[j];
        }
    }
};

// Leader: min sum_i f_i x_i + sum_j d_j ( sum_i c_ij y_ij + p_j z_j )
// Follower (wait-and-see): min sum_j d_j ( sum_i c'_ij y_ij + p'_j z_j )
//   s.t. sum_i y_ij + z_j = 1, y_ij <= x_i (1 - u_i), y, z >= 0.
// If t_linearize, the product x_i (1 - u_i) is replaced by y_ij <= x_i and y_ij <= 1 - u_i (uncertain right-hand side).
std::tuple<Model, Robust::Description, Bilevel::Description>
build_model(Env& t_env, const Instance& t_instance, bool t_linearize) {

    const unsigned int n_facilities = t_instance.n_facilities();
    const unsigned int n_customers = t_instance.n_customers();

    Model model(t_env);
    Model uncertainty_set(t_env);

    const auto x = model.add_vars(Dim<1>(n_facilities), 0, 1, Binary, 0, "x");
    const auto y = model.add_vars(Dim<2>(n_facilities, n_customers), 0, Inf, Continuous, 0, "y");
    const auto z = model.add_vars(Dim<1>(n_customers), 0, Inf, Continuous, 0, "z");
    const auto u = uncertainty_set.add_vars(Dim<1>(n_facilities), 0, 1, Binary, 0, "u");

    Bilevel::Description bilevel_description(t_env);
    Robust::Description robust_description(uncertainty_set);

    for (auto j : Range(n_customers)) {
        const auto c = model.add_ctr(idol_Sum(i, Range(n_facilities), y[i][j]) + z[j] == 1, "assignment_" + std::to_string(j));
        bilevel_description.make_lower_level(c);
    }

    for (auto i : Range(n_facilities)) {
        for (auto j : Range(n_customers)) {
            const auto c = model.add_ctr(y[i][j] <= x[i], "activation_" + std::to_string(i) + "_" + std::to_string(j));
            bilevel_description.make_lower_level(c);
            if (!t_linearize) {
                robust_description.set_uncertain_mat_coeff(c, x[i], u[i]);
            }
        }
    }

    if (t_linearize) {
        for (auto i : Range(n_facilities)) {
            for (auto j : Range(n_customers)) {
                const auto c = model.add_ctr(y[i][j] <= 1, "linearized_activation_" + std::to_string(i) + "_" + std::to_string(j));
                bilevel_description.make_lower_level(c);
                robust_description.set_uncertain_rhs(c, -u[i]);
            }
        }
    }

    for (auto i : Range(n_facilities)) {
        for (auto j : Range(n_customers)) {
            bilevel_description.make_lower_level(y[i][j]);
        }
    }
    for (auto j : Range(n_customers)) {
        bilevel_description.make_lower_level(z[j]);
    }

    model.set_obj_expr(
            idol_Sum(i, Range(n_facilities), t_instance.fixed_cost(i) * x[i])
            + idol_Sum(j, Range(n_customers),
                       t_instance.demand(j) * (
                               idol_Sum(i, Range(n_facilities), t_instance.per_unit_transportation_cost(i, j) * y[i][j])
                               + t_instance.per_unit_penalty(j) * z[j]
                       )
            )
    );

    bilevel_description.set_lower_level_obj(
            idol_Sum(j, Range(n_customers),
                     t_instance.demand(j) * (
                             idol_Sum(i, Range(n_facilities), t_instance.follower_transportation_costs[i][j] * y[i][j])
                             + t_instance.follower_penalties[j] * z[j]
                     )
            )
    );

    return { std::move(model), std::move(robust_description), std::move(bilevel_description) };
}

int main(int t_argc, const char** t_argv) {

    if (t_argc != 3) {
        std::cerr << "Usage: " << t_argv[0] << " <src_folder> <destination_folder>\n";
        return 1;
    }

    const std::filesystem::path src_folder = t_argv[1];
    const std::string destination_folder = t_argv[2];
    Env env;

    // Cap_F10_C10.txt_100_30_1.txt -> base Cap_F10_C10, d = 100, s = 30, k = 1
    const std::regex pattern(R"(Cap_F(\d+)_C(\d+)\.txt_(\d+)_(\d+)_(\d+)\.txt)");

    std::set<std::filesystem::path> files;
    for (const auto& entry : std::filesystem::directory_iterator(src_folder / "follower_objective")) {
        files.insert(entry.path());
    }

    for (const auto& file : files) {

        std::smatch match;
        const auto filename = file.filename().string();
        if (!std::regex_match(filename, match, pattern)) {
            throw Exception("Unexpected file name " + filename);
        }

        const auto F = match[1].str(), C = match[2].str(), d = match[3].str(), s = match[4].str(), k = match[5].str();
        const auto base_instance = src_folder / "base" / ("Cap_F" + F + "_C" + C + ".txt");

        const Instance instance(base_instance.string(), file.string(), std::stod(d) / 100.);

        const auto instance_name = "uflp_F" + F + "_C" + C + "_d" + d + "_s" + s + "_" + k;
        const auto instance_folder = destination_folder + "/" + instance_name;

        to_files(build_model(env, instance, false), instance_folder + "/models/uncertain_technology_matrix/");
        to_files(build_model(env, instance, true), instance_folder + "/models/uncertain_rhs/");

        // Values of Gamma used in the paper
        generate_budgeted_uncertainty_set_files(
            Dim<1>(instance.n_facilities()),
            { 2., 3. },
            Binary,
            instance_folder + "/uncertainty_sets");
    }

    return 0;
}
