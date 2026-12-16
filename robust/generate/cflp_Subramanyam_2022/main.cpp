//
// Capacitated facility location with facility disruptions, as in Subramanyam (2022), "A Lagrangian dual
// method for two-stage robust optimization with binary uncertainties", Optimization and Engineering,
// Section 5.2, which uses the instances of Cheng, Adulyasak, Rousseau (2021), "Robust facility location
// under demand uncertainty and facility disruptions", Omega 103:102429 (without demand uncertainty).
//
// Data processing follows FacilityLocation(filename, budget) in src/facility.jl of
// https://github.com/Subramanyam-Lab/RobustOptLagrangianDual.jl (default omega_paper = true):
//   - row r of the file gives the coordinates of customer r (r <= |I|) and of facility r (r <= |J|),
//   - demand h_i = (column 4) / 1e5, fixed cost c_j = column 5, capacity C_j = column 6,
//   - d_ij = haversine distance between customer i and facility j (Earth radius 3958.755866 miles),
//   - penalty p_i = max_ij d_ij.
//
//   min  sum_j c_j x_j + max_{xi in U} Q(x, xi),   x in {0,1}^J
//   Q = min  sum_ij d_ij y_ij + sum_i p_i z_i
//       s.t. sum_j y_ij + z_i >= h_i                    for each customer i
//            sum_i y_ij <= C_j x_j (1 - xi_j)            for each facility j
//            y, z >= 0
//   U = { xi in {0,1}^J : sum_j xi_j <= k },  k in {1, 2, 3, 4}
//
#include <array>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>

#include "../to_files.h"

using namespace idol;

struct Instance {
    unsigned int n_facilities = 0, n_customers = 0;
    std::vector<double> demand, fixed_cost, capacity, penalty;
    std::vector<std::vector<double>> distance; // [facility][customer]
};

// Haversine distance as in Distances.jl: points are (longitude, latitude) in degrees.
double haversine(double t_lon1, double t_lat1, double t_lon2, double t_lat2, double t_radius) {
    const double deg = M_PI / 180.;
    const double dlon = (t_lon2 - t_lon1) * deg;
    const double dlat = (t_lat2 - t_lat1) * deg;
    const double a = std::pow(std::sin(dlat / 2), 2) + std::cos(t_lat1 * deg) * std::cos(t_lat2 * deg) * std::pow(std::sin(dlon / 2), 2);
    return 2 * t_radius * std::asin(std::min(std::sqrt(a), 1.));
}

Instance read_instance(const std::filesystem::path& t_path) {
    std::ifstream file(t_path);
    if (!file) { throw std::runtime_error("Could not open " + t_path.string()); }
    std::string label;
    Instance result;
    file >> label >> result.n_facilities >> label >> result.n_customers;
    std::vector<std::array<double, 6>> rows;
    std::array<double, 6> row {};
    while (file >> row[0] >> row[1] >> row[2] >> row[3] >> row[4] >> row[5]) { rows.push_back(row); }

    const unsigned int F = result.n_facilities, C = result.n_customers;
    for (unsigned int i = 0 ; i < C ; ++i) { result.demand.push_back(rows[i][3] / 1e5); }
    for (unsigned int j = 0 ; j < F ; ++j) {
        result.fixed_cost.push_back(rows[j][4]);
        result.capacity.push_back(rows[j][5]);
    }
    double max_distance = 0;
    result.distance.assign(F, std::vector<double>(C));
    for (unsigned int j = 0 ; j < F ; ++j) {
        for (unsigned int i = 0 ; i < C ; ++i) {
            const double d = haversine(rows[i][1], rows[i][2], rows[j][1], rows[j][2], 3958.755866);
            result.distance[j][i] = d;
            max_distance = std::max(max_distance, d);
        }
    }
    result.penalty.assign(C, max_distance);
    return result;
}

// t_rhs_model = true: disruptions enter the right-hand side of sum_i y_ij <= C_j (1 - xi_j) (plus sum_i y_ij <= C_j x_j);
// t_rhs_model = false: disruptions enter the technology matrix, sum_i y_ij <= C_j x_j (1 - xi_j).
std::tuple<Model, Robust::Description, Bilevel::Description> build_model(Env& t_env, const Instance& t_instance, bool t_rhs_model) {

    Model model(t_env);
    Model uncertainty_set(t_env);
    const auto F = t_instance.n_facilities;
    const auto C = t_instance.n_customers;

    const auto& x = model.add_vars(Dim<1>(F), 0, 1, Binary, 0, "x");
    const auto& y = model.add_vars(Dim<2>(F, C), 0, Inf, Continuous, 0, "y");
    const auto& z = model.add_vars(Dim<1>(C), 0, Inf, Continuous, 0, "z");
    const auto& xi = uncertainty_set.add_vars(Dim<1>(F), 0, 1, Binary, 0, "u");

    Robust::Description robust_description(uncertainty_set);
    Bilevel::Description bilevel_description(t_env);

    for (unsigned int i = 0 ; i < C ; ++i) {
        const auto c = model.add_ctr(idol_Sum(j, Range(F), y[j][i]) + z[i] >= t_instance.demand[i], "demand_" + std::to_string(i));
        bilevel_description.make_lower_level(c);
    }

    for (unsigned int j = 0 ; j < F ; ++j) {
        const auto c = model.add_ctr(idol_Sum(i, Range(C), y[j][i]) <= t_instance.capacity[j] * x[j], "capacity_" + std::to_string(j));
        bilevel_description.make_lower_level(c);
        if (t_rhs_model) {
            const auto d = model.add_ctr(idol_Sum(i, Range(C), y[j][i]) <= t_instance.capacity[j], "disruption_" + std::to_string(j));
            robust_description.set_uncertain_rhs(d, -t_instance.capacity[j] * xi[j]);
            bilevel_description.make_lower_level(d);
        } else {
            robust_description.set_uncertain_mat_coeff(c, x[j], t_instance.capacity[j] * xi[j]);
        }
    }

    model.set_obj_expr(
        idol_Sum(j, Range(F), t_instance.fixed_cost[j] * x[j])
        + idol_Sum(j, Range(F), idol_Sum(i, Range(C), t_instance.distance[j][i] * y[j][i]))
        + idol_Sum(i, Range(C), t_instance.penalty[i] * z[i])
    );

    for (const auto& var : model.vars()) {
        if (!var.name().starts_with("x_")) {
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
        if (entry.path().extension() == ".txt") { files.insert(entry.path()); }
    }

    Env env;
    for (const auto& file : files) {
        const auto instance = read_instance(file);
        const auto folder = destination_folder / file.stem();
        to_files(build_model(env, instance, false), folder / "models" / "uncertain_technology_matrix");
        to_files(build_model(env, instance, true), folder / "models" / "uncertain_rhs");
        generate_budgeted_uncertainty_set_files(Dim<1>(instance.n_facilities), { 1., 2., 3., 4. }, Binary, folder / "uncertainty_sets");
    }

    return 0;
}
