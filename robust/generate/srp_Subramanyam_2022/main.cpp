//
// Created by Henri on 17/06/2026.
//
#include <fstream>
#include <iostream>
#include <filesystem>
#include <vector>
#include <string>
#include "../to_files.h"

using namespace idol;

struct Instance {
    unsigned int n_regular = 0;
    unsigned int n_part_time = 0;
    unsigned int n_periods = 0;
    unsigned int shift_capacity = 0;
    std::vector<std::vector<double>> fixed_cost_regular;        // [n_regular][n_periods]
    std::vector<std::vector<double>> fixed_cost_part_time;      // [n_part_time][n_periods]
    std::vector<std::vector<double>> hourly_cost_part_time;     // [n_part_time][n_periods]
    std::vector<int> min_shifts_regular, max_shifts_regular;    // [n_regular]
    std::vector<int> min_shifts_part_time, max_shifts_part_time;// [n_part_time]
    std::vector<double> penalty_cost, demand_avg, demand_dev;   // [n_periods]
};

Instance read_instance(const std::string& t_filename) {

    std::ifstream file(t_filename);

    if (!file.is_open()) {
        throw idol::Exception("Could not open source file " + t_filename);
    }

    Instance instance;
    std::string keyword;

    while (file >> keyword) {
        if (keyword == "I")          { file >> instance.n_regular; }
        else if (keyword == "J")     { file >> instance.n_part_time; }
        else if (keyword == "T")     { file >> instance.n_periods; }
        else if (keyword == "N")     { file >> instance.shift_capacity; }
        else if (keyword == "FIXED_COST_REGULAR") {
            instance.fixed_cost_regular.assign(instance.n_regular, std::vector<double>(instance.n_periods));
            for (int i = 0; i < (int) instance.n_regular; i++)
                for (int t = 0; t < (int) instance.n_periods; t++)
                    file >> instance.fixed_cost_regular[i][t];
        }
        else if (keyword == "FIXED_COST_PART_TIME") {
            instance.fixed_cost_part_time.assign(instance.n_part_time, std::vector<double>(instance.n_periods));
            for (int j = 0; j < (int) instance.n_part_time; j++)
                for (int t = 0; t < (int) instance.n_periods; t++)
                    file >> instance.fixed_cost_part_time[j][t];
        }
        else if (keyword == "HOURLY_COST_PART_TIME") {
            instance.hourly_cost_part_time.assign(instance.n_part_time, std::vector<double>(instance.n_periods));
            for (int j = 0; j < (int) instance.n_part_time; j++)
                for (int t = 0; t < (int) instance.n_periods; t++)
                    file >> instance.hourly_cost_part_time[j][t];
        }
        else if (keyword == "MIN_SHIFTS_REGULAR") {
            instance.min_shifts_regular.resize(instance.n_regular);
            for (int i = 0; i < (int) instance.n_regular; i++) file >> instance.min_shifts_regular[i];
        }
        else if (keyword == "MAX_SHIFTS_REGULAR") {
            instance.max_shifts_regular.resize(instance.n_regular);
            for (int i = 0; i < (int) instance.n_regular; i++) file >> instance.max_shifts_regular[i];
        }
        else if (keyword == "MIN_SHIFTS_PART_TIME") {
            instance.min_shifts_part_time.resize(instance.n_part_time);
            for (int j = 0; j < (int) instance.n_part_time; j++) file >> instance.min_shifts_part_time[j];
        }
        else if (keyword == "MAX_SHIFTS_PART_TIME") {
            instance.max_shifts_part_time.resize(instance.n_part_time);
            for (int j = 0; j < (int) instance.n_part_time; j++) file >> instance.max_shifts_part_time[j];
        }
        else if (keyword == "PENALTY_COST") {
            instance.penalty_cost.resize(instance.n_periods);
            for (int t = 0; t < (int) instance.n_periods; t++) file >> instance.penalty_cost[t];
        }
        else if (keyword == "DEMAND_AVG") {
            instance.demand_avg.resize(instance.n_periods);
            for (int t = 0; t < (int) instance.n_periods; t++) file >> instance.demand_avg[t];
        }
        else if (keyword == "DEMAND_DEV") {
            instance.demand_dev.resize(instance.n_periods);
            for (int t = 0; t < (int) instance.n_periods; t++) file >> instance.demand_dev[t];
        }
    }

    return instance;
}

std::tuple<Model, Robust::Description, Bilevel::Description>
build_uncertain_rhs_model(Env& t_env, const Instance& t_instance) {

    Model model(t_env);
    Model uncertainty_set(t_env);

    const auto x = model.add_vars(Dim<2>(t_instance.n_regular,   t_instance.n_periods), 0, 1,   Binary,     0., "x");
    const auto y = model.add_vars(Dim<2>(t_instance.n_part_time, t_instance.n_periods), 0, 1,   Binary,     0., "y");
    const auto z = model.add_vars(Dim<2>(t_instance.n_part_time, t_instance.n_periods), 0, (double) t_instance.shift_capacity, Continuous, 0., "z");
    const auto w = model.add_vars(Dim<1>(t_instance.n_periods),                         0, Inf,                                  Continuous, 0., "w");
    const auto u = uncertainty_set.add_vars(Dim<1>(t_instance.n_periods), 0, 1, Binary, 0., "u");

    for (int t = 0; t < (int) t_instance.n_periods; t++) {
        model.set_var_ub(w[t], t_instance.demand_avg[t] + t_instance.demand_dev[t]);
    }

    Bilevel::Description bilevel_description(t_env);
    Robust::Description  robust_description(uncertainty_set);

    // First-stage constraints (regular employees, prefixed "fs_")
    for (int i = 0; i < (int) t_instance.n_regular; i++) {
        for (int t = 0; t < (int) t_instance.n_periods - 2; t++) {
            model.add_ctr(x[i][t] + x[i][t+1] + x[i][t+2] <= 2,
                "fs_no3consec_" + std::to_string(i) + "_" + std::to_string(t));
        }
        model.add_ctr(idol_Sum(t, Range(t_instance.n_periods), x[i][t]) <= t_instance.max_shifts_regular[i],
            "fs_max_reg_" + std::to_string(i));
        model.add_ctr(idol_Sum(t, Range(t_instance.n_periods), x[i][t]) >= t_instance.min_shifts_regular[i],
            "fs_min_reg_" + std::to_string(i));
    }

    // Second-stage constraints (part-time employees)
    for (int j = 0; j < (int) t_instance.n_part_time; j++) {
        for (int t = 0; t < (int) t_instance.n_periods - 1; t++) {
            model.add_ctr(y[j][t] + y[j][t+1] <= 1,
                "no_consec_pt_" + std::to_string(j) + "_" + std::to_string(t));
        }
        model.add_ctr(idol_Sum(t, Range(t_instance.n_periods), y[j][t]) <= t_instance.max_shifts_part_time[j],
            "max_pt_" + std::to_string(j));
        model.add_ctr(idol_Sum(t, Range(t_instance.n_periods), y[j][t]) >= t_instance.min_shifts_part_time[j],
            "min_pt_" + std::to_string(j));
        for (int t = 0; t < (int) t_instance.n_periods; t++) {
            model.add_ctr(z[j][t] <= (double) t_instance.shift_capacity * y[j][t],
                "max_hours_" + std::to_string(j) + "_" + std::to_string(t));
        }
    }

    // Demand constraints: uncertain RHS demand_avg[t] + demand_dev[t] * u[t]
    for (int t = 0; t < (int) t_instance.n_periods; t++) {
        const auto c = model.add_ctr(
            idol_Sum(i, Range(t_instance.n_regular), (double) t_instance.shift_capacity * x[i][t])
            + idol_Sum(j, Range(t_instance.n_part_time), z[j][t])
            + w[t] >= t_instance.demand_avg[t],
            "demand_" + std::to_string(t)
        );
        robust_description.set_uncertain_rhs(c, t_instance.demand_dev[t] * u[t]);
    }

    // Objective
    model.set_obj_expr(
        idol_Sum(i, Range(t_instance.n_regular),
            idol_Sum(t, Range(t_instance.n_periods), t_instance.fixed_cost_regular[i][t] * x[i][t])
        )
        + idol_Sum(j, Range(t_instance.n_part_time),
            idol_Sum(t, Range(t_instance.n_periods),
                t_instance.fixed_cost_part_time[j][t]  * y[j][t]
                + t_instance.hourly_cost_part_time[j][t] * z[j][t]
            )
        )
        + idol_Sum(t, Range(t_instance.n_periods), t_instance.penalty_cost[t] * w[t])
    );

    // Second-stage variables: everything except x
    for (const auto& var : model.vars()) {
        if (!var.name().starts_with('x')) {
            bilevel_description.make_lower_level(var);
        }
    }

    // Second-stage constraints: everything except first-stage ones (prefixed "fs_")
    for (const auto& ctr : model.ctrs()) {
        if (!ctr.name().starts_with("fs_")) {
            bilevel_description.make_lower_level(ctr);
        }
    }

    return {
        std::move(model),
        std::move(robust_description),
        std::move(bilevel_description)
    };
}

int main(int t_argc, const char** t_argv) {

    if (t_argc != 3) {
        std::cerr << "Usage: " << t_argv[0] << " <src_folder> <destination_folder>\n";
        return 1;
    }

    const std::string src_folder         = t_argv[1];
    const std::string destination_folder = t_argv[2];
    Env env;

    for (const auto& entry : std::filesystem::directory_iterator(src_folder)) {

        if (entry.path().extension() != ".txt") { continue; }

        const auto instance      = read_instance(entry.path().string());
        // instance_srp_I12_J3_T21__0 -> srp_I12_J3_T21_0
        auto instance_name = entry.path().stem().string();
        if (instance_name.starts_with("instance_")) { instance_name = instance_name.substr(9); }
        if (const auto pos = instance_name.rfind("__"); pos != std::string::npos) { instance_name.replace(pos, 2, "_"); }
        const auto instance_folder = destination_folder + "/" + instance_name;

        to_files(build_uncertain_rhs_model(env, instance), instance_folder + "/models/uncertain_rhs/");

        generate_budgeted_uncertainty_set_files(
            Dim<1>(instance.n_periods),
            { 1., 2., 3., 6., 9. },
            Binary,
            instance_folder + "/uncertainty_sets"
        );
    }

    return 0;
}
