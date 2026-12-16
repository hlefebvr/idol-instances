//
// Created by Henri on 04/06/2026.
#include <iostream>
#include <filesystem>
#include "../to_files.h"

struct Instance {
    unsigned int n_knapsacks = 0;
    unsigned int n_items = 0;
    std::vector<double> capacity;
    std::vector<double> profit;
    std::vector<std::vector<double>> weights;

};

Instance read_instance(const std::string& t_file) {

    std::ifstream file(t_file);

    if (!file.is_open()) {
        throw idol::Exception("Could not open source file " + t_file);
    }

    Instance inst;
    unsigned int n_devs;
    file >> inst.n_items >> inst.n_knapsacks >> n_devs;
    assert(n_devs == 2);
    inst.capacity.resize(inst.n_knapsacks);

    for (int k = 0; k < inst.n_knapsacks; ++k) {
        file >> inst.capacity[k];
    }

    inst.profit.resize(inst.n_items);
    inst.weights.assign(inst.n_items, std::vector<double>(2));

    for (int i = 0; i < inst.n_items; ++i) {
        file >> inst.profit[i];
        for (int j = 0; j < 2; ++j) {
            file >> inst.weights[i][j];
        }
    }

    return inst;

}

using namespace idol;

std::tuple<Model, Robust::Description, Bilevel::Description>
build_uncertain_rhs_model(Env& t_env, const Instance& t_instance, bool t_paper_weights) {
    // The raw files give w (weights[j][0]) and wbar = floor(w (1 + delta)) (weights[j][1]).
    // t_paper_weights = false: coefficient wbar on z, a deviated item weighs w + wbar (authors' experiment code);
    // t_paper_weights = true:  coefficient wbar - w on z, a deviated item weighs wbar (model of the paper).

    Model model(t_env);
    Model uncertainty_set(t_env);

    const auto x = model.add_vars(Dim<2>(t_instance.n_items, t_instance.n_knapsacks), 0, 1, Binary, 0, "x");
    const auto y = model.add_vars(Dim<2>(t_instance.n_items, t_instance.n_knapsacks), 0, 1, Binary, 0, "y");
    const auto z = model.add_vars(Dim<2>(t_instance.n_items, t_instance.n_knapsacks), 0, 1, Binary, 0, "z");
    const auto u = uncertainty_set.add_vars(Dim<1>(t_instance.n_items), 0, 1, Binary, 0, "u");

    // Assignment constraints
    for (auto j : Range(t_instance.n_items)) {
        model.add_ctr(idol_Sum(k, Range(t_instance.n_knapsacks), x[j][k]) == 1, "assignment_" + std::to_string(j));
    }

    // Capacity constraints
    for (auto k : Range(t_instance.n_knapsacks)) {
        model.add_ctr(idol_Sum(j, Range(t_instance.n_items), t_instance.weights[j][0] * y[j][k] + (t_paper_weights ? t_instance.weights[j][1] - t_instance.weights[j][0] : t_instance.weights[j][1]) * z[j][k]) <= t_instance.capacity[k], "capacity_" + std::to_string(k));
    }

    // Non-anticipativity
    for (auto j : Range(t_instance.n_items)) {
        for (auto k : Range(t_instance.n_knapsacks)) {
            model.add_ctr(y[j][k] <= x[j][k], "non_anticipativity_" + std::to_string(j) + "_" + std::to_string(k));
        }
    }

    // Objective function
    model.set_obj_expr(
        idol_Sum(j, Range(t_instance.n_items),
            idol_Sum(k, Range(t_instance.n_knapsacks),
                -t_instance.profit[j] * y[j][k]
            )
        )
    );

    Bilevel::Description bilevel_description(t_env);
    Robust::Description robust_description(uncertainty_set);

    for (auto j : Range(t_instance.n_items)) {
        for (auto k : Range(t_instance.n_knapsacks)) {
            /*
            const auto c = model.add_ctr(z[j][k] >= y[j][k] - 1); // z[j][k] >= y[j][k] + u[j] - 1
            robust_description.set_uncertain_rhs(c, u[j]);
            */
            const auto c = model.add_ctr(y[j][k] - z[j][k] <= 1, "deviation_" + std::to_string(j) + "_" + std::to_string(k)); // y[j][k] - z[j][k] <= 1 - u[j]
            robust_description.set_uncertain_rhs(c, -u[j]);
        }
    }

    // Variables y and z are second-stage variables
    for (const auto& var : model.vars()) {
        if (!var.name().starts_with('x')) {
            bilevel_description.make_lower_level(var);
        }
    }

    // All constraints are second-stage constraints
    for (const auto& ctr : model.ctrs()) {
        if (!ctr.name().starts_with("assignment_")) {
            bilevel_description.make_lower_level(ctr);
        }
    }

    return {
        std::move(model),
        std::move(robust_description),
        std::move(bilevel_description)
    };
}

std::tuple<Model, Robust::Description, Bilevel::Description>
build_uncertain_technology_matrix_model(Env& t_env, const Instance& t_instance) {
    throw idol::Exception("Not implemented");
}

int main(int t_argc, const char** t_argv) {

    if (t_argc != 3) {
        std::cerr << "Usage: " << t_argv[0] << " <src_folder> <destination_folder>\n";
        return 1;
    }

    const std::string src_folder = t_argv[1];
    const std::string destination_folder = t_argv[2];
    Env env;

    for (const auto& entry : std::filesystem::directory_iterator(src_folder)) {

        const auto instance = read_instance(entry.path());
        const auto& instance_name = entry.path().stem().string();
        const auto instance_folder = destination_folder + "/" + instance_name;

        to_files(build_uncertain_rhs_model(env, instance, false), instance_folder + "/models/uncertain_rhs/");
        to_files(build_uncertain_rhs_model(env, instance, true), instance_folder + "/models/uncertain_rhs_paper_weights/");
        //to_files(build_uncertain_technology_matrix_model(env, instance), instance_folder + "/models/uncertain_technology_matrix/");

        // Create uncertainty sets
        generate_budgeted_uncertainty_set_files(
            Dim<1>(instance.n_items),
            { 1., 2., 3., 4., std::round(instance.n_items * .5), std::round(std::sqrt(instance.n_items)) },
            Binary,
            instance_folder + "/uncertainty_sets");
    }

    return 0;
}
