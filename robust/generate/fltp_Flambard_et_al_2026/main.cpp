//
// Robust location-transportation problem with uncertain demands and warehouse disruptions,
// as in Flambard, Arslan, Detienne (2025), "A semi-infinite constraint generation algorithm for
// two-stage robust optimization problems", INFORMS Journal on Computing (2026).
//
// The problem was introduced by Zeng and Zhao (2013); the instances RCLP_<I>_<J>_<seed>.txt are those of
// https://github.com/INFORMSJoC/2025.1491 (data/), generated following Gabrel et al. (2014).
// The model follows src/facility_framework.jl of that repository:
//
//   min  sum_i f_i x_i + a_i z_i + max_{(gamma, delta) in U} Q(z, gamma, delta)
//   s.t. z_i <= C_i x_i,  x_i in {0,1},  z_i >= 0
//
//   Q = min  sum_ij c_ij y_ij + c_max sum_j h_j                (c_max = max_ij c_ij, unmet-demand penalty)
//       s.t. sum_j y_ij <= z_i (1 - gamma_i)                     (warehouse disruptions: technology matrix)
//            sum_i y_ij + h_j >= dbar_j + dhat_j delta_j          (demand uncertainty: right-hand side)
//            y, h >= 0
//
//   U = { gamma in [0,1]^I, delta in [0,1]^J : sum_i gamma_i <= Gamma, sum_j delta_j <= Delta }
//
#include <cmath>
#include <fstream>
#include <map>
#include <iostream>
#include <regex>
#include <sstream>

#include "../to_files.h"

using namespace idol;

struct Instance {
    std::string name;
    unsigned int n_warehouses = 0, n_clients = 0;
    std::vector<double> building_cost, capacity_cost, max_capacity, nominal_demand, demand_deviation;
    std::vector<std::vector<double>> transportation_cost; // [warehouse][client]
};

// Reads the whitespace-separated rows of a file, skipping lines starting with '#'.
std::vector<std::vector<double>> read_rows(const std::filesystem::path& t_path) {
    std::ifstream file(t_path);
    if (!file) { throw std::runtime_error("Could not open " + t_path.string()); }
    std::vector<std::vector<double>> rows;
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') { continue; }
        std::istringstream ss(line);
        std::vector<double> row;
        std::string token;
        while (ss >> token) {
            try { row.push_back(std::stod(token)); } catch (...) { row.push_back(0.); }
        }
        rows.push_back(std::move(row));
    }
    return rows;
}

Instance read_instance(const std::filesystem::path& t_path) {
    const auto rows = read_rows(t_path);
    Instance result;
    result.name = t_path.stem().string();
    // rows[0] is the instance ID (e.g. 10_10_47), rows[1] the dimensions
    result.n_warehouses = (unsigned int) rows[1][0];
    result.n_clients = (unsigned int) rows[1][1];
    unsigned int row = 2;
    result.building_cost = rows[row++];
    result.capacity_cost = rows[row++];
    for (unsigned int i = 0 ; i < result.n_warehouses ; ++i) {
        result.transportation_cost.push_back(rows[row++]);
    }
    result.max_capacity = rows[row++];
    result.nominal_demand = rows[row++];
    result.demand_deviation = rows[row++];
    return result;
}

std::tuple<Model, Robust::Description, Bilevel::Description> build_model(Env& t_env, const Instance& t_instance) {

    Model model(t_env);
    Model uncertainty_set(t_env);
    const auto I = t_instance.n_warehouses;
    const auto J = t_instance.n_clients;

    const auto& x = model.add_vars(Dim<1>(I), 0, 1, Binary, 0, "x");
    const auto& z = model.add_vars(Dim<1>(I), 0, Inf, Continuous, 0, "z");
    const auto& y = model.add_vars(Dim<2>(I, J), 0, Inf, Continuous, 0, "y");
    const auto& h = model.add_vars(Dim<1>(J), 0, Inf, Continuous, 0, "h");
    const auto& gamma = uncertainty_set.add_vars(Dim<1>(I), 0, 1, Continuous, 0, "gamma");
    const auto& delta = uncertainty_set.add_vars(Dim<1>(J), 0, 1, Continuous, 0, "delta");

    Robust::Description robust_description(uncertainty_set);
    Bilevel::Description bilevel_description(t_env);

    // First stage: capacity can only be installed in built warehouses
    for (unsigned int i = 0 ; i < I ; ++i) {
        model.add_ctr(z[i] <= t_instance.max_capacity[i] * x[i], "max_capacity_" + std::to_string(i));
    }

    // Second stage: capacity of (possibly disrupted) warehouses
    for (unsigned int i = 0 ; i < I ; ++i) {
        const auto c = model.add_ctr(idol_Sum(j, Range(J), y[i][j]) <= z[i], "capacity_" + std::to_string(i));
        robust_description.set_uncertain_mat_coeff(c, z[i], gamma[i]);
        bilevel_description.make_lower_level(c);
    }

    // Second stage: demand satisfaction (unmet demand is penalized)
    for (unsigned int j = 0 ; j < J ; ++j) {
        const auto c = model.add_ctr(idol_Sum(i, Range(I), y[i][j]) + h[j] >= t_instance.nominal_demand[j], "demand_" + std::to_string(j));
        robust_description.set_uncertain_rhs(c, t_instance.demand_deviation[j] * delta[j]);
        bilevel_description.make_lower_level(c);
    }

    double max_cost = 0;
    for (const auto& row : t_instance.transportation_cost) {
        for (const double c : row) { max_cost = std::max(max_cost, c); }
    }

    model.set_obj_expr(
        idol_Sum(i, Range(I), t_instance.building_cost[i] * x[i] + t_instance.capacity_cost[i] * z[i])
        + idol_Sum(i, Range(I), idol_Sum(j, Range(J), t_instance.transportation_cost[i][j] * y[i][j]))
        + idol_Sum(j, Range(J), max_cost * h[j])
    );

    for (const auto& var : model.vars()) {
        if (var.name().starts_with("y_") || var.name().starts_with("h_")) {
            bilevel_description.make_lower_level(var);
        }
    }

    return { std::move(model), std::move(robust_description), std::move(bilevel_description) };
}

Model build_uncertainty_set(Env& t_env, unsigned int t_I, unsigned int t_J, double t_Gamma, double t_Delta) {
    Model result(t_env);
    const auto& gamma = result.add_vars(Dim<1>(t_I), 0, 1, Continuous, 0, "gamma");
    const auto& delta = result.add_vars(Dim<1>(t_J), 0, 1, Continuous, 0, "delta");
    result.add_ctr(idol_Sum(i, Range(t_I), gamma[i]) <= t_Gamma, "disruption_budget");
    result.add_ctr(idol_Sum(j, Range(t_J), delta[j]) <= t_Delta, "demand_budget");
    return result;
}

int main(int t_argc, const char** t_argv) {

    if (t_argc != 3) {
        std::cerr << "Usage: " << t_argv[0] << " <src_folder> <destination_folder>\n";
        return 1;
    }

    const std::filesystem::path src_folder = t_argv[1];
    const std::filesystem::path destination_folder = t_argv[2];

    // (Gamma, Delta) values of the experiments, per number of warehouses (= number of clients)
    const std::map<unsigned int, std::pair<std::vector<double>, std::vector<double>>> budgets = {
        { 10, { { 0., 2., 2.5 }, { 3., 3.5 } } },
        { 20, { { 0., 4., 4.5 }, { 6., 6.5 } } },
        { 30, { { 0., 6., 6.5 }, { 10., 10.5 } } },
    };

    std::set<std::filesystem::path> files;
    for (const auto& entry : std::filesystem::directory_iterator(src_folder)) {
        if (std::regex_match(entry.path().filename().string(), std::regex(R"(RCLP_\d+_\d+_\d+\.txt)"))) {
            files.insert(entry.path());
        }
    }

    Env env;
    for (const auto& file : files) {
        const auto instance = read_instance(file);
        const auto folder = destination_folder / instance.name;

        to_files(build_model(env, instance), folder / "models" / "uncertain_rhs_and_technology_matrix");

        const auto& [Gammas, Deltas] = budgets.at(instance.n_warehouses);
        for (const double Gamma : Gammas) {
            for (const double Delta : Deltas) {
                idol_instances::write_mps(
                    build_uncertainty_set(env, instance.n_warehouses, instance.n_clients, Gamma, Delta),
                    folder / "uncertainty_sets",
                    "disruption_demand-G" + idol_instances::format_number(Gamma) + "-D" + idol_instances::format_number(Delta)
                );
            }
        }
    }

    return 0;
}
