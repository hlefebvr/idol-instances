//
// Robust bilevel multiple knapsack problem with a wait-and-see follower, from
//   H. Lefebvre, J. Thürauf (2026). Robust Bilevel Optimization with a Wait-and-See Follower:
//   A Column-and-Constraint Generation Approach. https://optimization-online.org/?p=34583
//
// Imported from hlefebvr/idol-robust (wait-and-see-follower/mkp).
//
// Source data: src/instance_<N>_<K>_<A>_<H>__<k>.txt, see Instance.cpp for the format.
// Output instance name: mkp_N<N>_K<K>_A<A>_H<H>_<k>
//
#include <filesystem>
#include <iostream>
#include <regex>
#include <set>
#include "../to_files.h"
#include "Instance.h"

using namespace idol;

// Leader assigns items to knapsacks (x). The follower packs items (y) in the knapsacks they are assigned to,
// maximizing its own profit; the leader's profit depends on the packed items.
// The weight of item j is w_j + u_j * dw_j with u in a budgeted set; z_jk = u_j y_jk is linearized by McCormick.
std::tuple<Model, Robust::Description, Bilevel::Description>
build_uncertain_rhs_model(Env& t_env, const Instance& t_instance) {

    const auto n_items = t_instance.n_items();
    const auto n_knapsacks = t_instance.n_knapsacks();

    Model model(t_env);
    Model uncertainty_set(t_env);

    const auto x = model.add_vars(Dim<2>(n_items, n_knapsacks), 0, 1, Binary, 0, "x");
    const auto y = model.add_vars(Dim<2>(n_items, n_knapsacks), 0, 1, Binary, 0, "y");
    const auto z = model.add_vars(Dim<2>(n_items, n_knapsacks), 0, 1, Continuous, 0, "z");
    const auto u = uncertainty_set.add_vars(Dim<1>(n_items), 0, 1, Binary, 0, "u");

    Bilevel::Description bilevel_description(t_env);
    Robust::Description robust_description(uncertainty_set);

    for (unsigned int j = 0 ; j < n_items ; ++j) {
        model.add_ctr(idol_Sum(k, Range(n_knapsacks), x[j][k]) == 1, "assignment_" + std::to_string(j));
    }

    for (unsigned int k = 0 ; k < n_knapsacks ; ++k) {
        const auto c = model.add_ctr(idol_Sum(j, Range(n_items), t_instance.nominal_weight(j) * y[j][k] + t_instance.weight_max_deviation(j) * z[j][k]) <= t_instance.capacity(k),
                                     "capacity_" + std::to_string(k));
        bilevel_description.make_lower_level(c);
        for (unsigned int j = 0 ; j < n_items ; ++j) {
            const auto c1 = model.add_ctr(y[j][k] <= x[j][k], "non_anticipativity_" + std::to_string(j) + "_" + std::to_string(k));
            const auto c2 = model.add_ctr(z[j][k] <= y[j][k], "mcCormick_1_" + std::to_string(j) + "_" + std::to_string(k));
            const auto c3 = model.add_ctr(z[j][k] >= y[j][k] - 1, "mcCormick_2_" + std::to_string(j) + "_" + std::to_string(k)); // z >= y + u - 1
            robust_description.set_uncertain_rhs(c3, u[j]);
            bilevel_description.make_lower_level(c1);
            bilevel_description.make_lower_level(c2);
            bilevel_description.make_lower_level(c3);
        }
    }

    for (unsigned int j = 0 ; j < n_items ; ++j) {
        for (unsigned int k = 0 ; k < n_knapsacks ; ++k) {
            bilevel_description.make_lower_level(y[j][k]);
            bilevel_description.make_lower_level(z[j][k]);
        }
    }

    model.set_obj_expr(idol_Sum(j, Range(n_items), idol_Sum(k, Range(n_knapsacks), -t_instance.upper_level_profit(j) * y[j][k])));
    bilevel_description.set_lower_level_obj(idol_Sum(j, Range(n_items), idol_Sum(k, Range(n_knapsacks), -t_instance.lower_level_profit(j) * y[j][k])));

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

    // instance_10_2_25_20__0.txt -> N = 10, K = 2, A = 25, H = 20, k = 0
    const std::regex pattern(R"(instance_(\d+)_(\d+)_(\d+)_(\d+)__(\d+)\.txt)");

    std::set<std::filesystem::path> files;
    for (const auto& entry : std::filesystem::directory_iterator(src_folder)) {
        files.insert(entry.path());
    }

    for (const auto& file : files) {

        std::smatch match;
        const auto filename = file.filename().string();
        if (!std::regex_match(filename, match, pattern)) {
            throw Exception("Unexpected file name " + filename);
        }

        const auto instance = Instance::read_instance_Lefebvre_et_al_2025(file.string());
        const auto instance_name = "mkp_N" + match[1].str() + "_K" + match[2].str() + "_A" + match[3].str() + "_H" + match[4].str() + "_" + match[5].str();
        const auto instance_folder = destination_folder + "/" + instance_name;

        to_files(build_uncertain_rhs_model(env, instance), instance_folder + "/models/uncertain_rhs/");

        // Values of Gamma used in the paper
        generate_budgeted_uncertainty_set_files(
            Dim<1>(instance.n_items()),
            { 2., 3. },
            Binary,
            instance_folder + "/uncertainty_sets");
    }

    return 0;
}
