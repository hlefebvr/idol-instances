//
// Created by Henri on 22/05/2026.
//
#include <iostream>
#include <optional>
#include <random>

#include "../to_files.h"

using namespace idol;

// Sample a point uniformly from the simplex in R^4
std::vector<double> sample_simplex_4(std::mt19937 &t_engine) {

    std::gamma_distribution<double> gamma(1.0, 1.0);
    std::vector<double> result(4);

    double sum = 0.0;

    for (int i = 0; i < 4; ++i) {
        result[i] = gamma(t_engine);
        sum += result[i];
    }

    for (int i = 0; i < 4; ++i) {
        result[i] /= sum;
    }

    return result;
}

struct Instance {

    std::vector<double> c0;
    std::vector<double> r0;
    std::vector<std::vector<double>> Phi;
    std::vector<std::vector<double>> Psi;
    double B = 0;
    double kappa = 0.8;

    Instance(unsigned int t_n, std::mt19937& t_engine) {
        
        std::uniform_real_distribution uniform(0., 10.);

        c0 = std::vector(t_n, 0.);
        r0 = std::vector(t_n, 0.);

        Phi = std::vector(t_n, std::vector(4, 0.));
        Psi = std::vector(t_n, std::vector(4, 0.));

        // generate c0, r0, B
        for (int i = 0; i < t_n; ++i) {
            c0[i] = uniform(t_engine);
            r0[i] = c0[i] / 5.0;
            B += c0[i] * .5;
        }

        // generate Phi and Psi rows from simplex
        for (int i = 0; i < t_n; ++i) {
            Phi[i] = sample_simplex_4(t_engine);
            Psi[i] = sample_simplex_4(t_engine);
        }

    }

};

// Capital budgeting of Subramanyam et al. (2020), Sections 4.2 and 4.3 (maximization, written as a minimization):
//   max_{x (, x0)} min_{xi in [-1,1]^4} max_{y (, y0)}  r(xi)^T (x + kappa y) [ - lambda (x0 + mu y0) ]
//   s.t. c(xi)^T (x + y) <= B [ + x0 + y0 ],  [ c(xi)^T x <= B + x0, ]  x + y <= e,
// with c_i(xi) = (1 + Phi_i^T xi / 2) c0_i (costs) and r_i(xi) = (1 + Psi_i^T xi / 2) r0_i (profits).
// With t_loans = true, the company may borrow x0 >= 0 before and y0 >= 0 after observing xi, at unit costs
// lambda = 0.12 and lambda mu = 0.12 * 1.2 (Section 4.3, same instances).
std::tuple<Model, Robust::Description, Bilevel::Description>
build_model(Env& t_env, const Instance& t_instance, bool t_loans) {

    const unsigned int n = t_instance.c0.size();
    const double lambda = 0.12, mu = 1.2;

    Model model(t_env);
    Model uncertainty_set(t_env);

    const auto& x = model.add_vars(Dim<1>(n), 0, 1, Binary, 0., "x");
    const auto& y = model.add_vars(Dim<1>(n), 0, 1, Binary, 0., "y");
    const auto& u = uncertainty_set.add_vars(Dim<1>(4), -1., 1., Continuous, 0., "u");

    Bilevel::Description bilevel_description(t_env);
    Robust::Description robust_description(uncertainty_set);

    const auto cost_deviation = [&](unsigned int i) {
        return t_instance.c0[i] * idol_Sum(j, Range(4), t_instance.Phi[i][j] * u[j]) * .5;
    };
    const auto profit_deviation = [&](unsigned int i) {
        return t_instance.r0[i] * idol_Sum(j, Range(4), t_instance.Psi[i][j] * u[j]) * .5;
    };

    // Budget constraint(s)
    AffExpr<Var> total_cost = idol_Sum(i, Range(n), t_instance.c0[i] * (x[i] + y[i]));
    std::optional<Var> x0, y0;
    if (t_loans) {
        x0 = model.add_var(0, Inf, Continuous, 0., "x0");
        y0 = model.add_var(0, Inf, Continuous, 0., "y0");
        total_cost -= *x0 + *y0;
        const auto first = model.add_ctr(idol_Sum(i, Range(n), t_instance.c0[i] * x[i]) - *x0 <= t_instance.B, "first_stage_budget");
        for (auto i : Range(n)) {
            robust_description.set_uncertain_mat_coeff(first, x[i], cost_deviation(i));
        }
    }
    const auto c = model.add_ctr(std::move(total_cost) <= t_instance.B, "budget");
    for (auto i : Range(n)) {
        robust_description.set_uncertain_mat_coeff(c, x[i], cost_deviation(i));
        robust_description.set_uncertain_mat_coeff(c, y[i], cost_deviation(i));
    }

    // Each project is invested in at most once
    for (auto i : Range(n)) {
        model.add_ctr(x[i] + y[i] <= 1, "invest_once_" + std::to_string(i));
    }

    // Objective function (maximization problem, hence the minus signs)
    AffExpr<Var> objective = -1. * idol_Sum(i, Range(n), t_instance.r0[i] * (x[i] + t_instance.kappa * y[i]));
    if (t_loans) {
        objective += lambda * *x0 + lambda * mu * *y0;
    }
    model.set_obj_expr(std::move(objective));
    for (auto i : Range(n)) {
        robust_description.set_uncertain_obj(x[i], -1. * profit_deviation(i));
        robust_description.set_uncertain_obj(y[i], -t_instance.kappa * profit_deviation(i));
    }

    // Variables y (and y0) are second-stage variables
    for (const auto& var : model.vars()) {
        if (var.name().starts_with('y')) {
            bilevel_description.make_lower_level(var);
        }
    }

    // All constraints are second-stage constraints
    for (const auto& ctr : model.ctrs()) {
        bilevel_description.make_lower_level(ctr);
    }

    return {
        std::move(model),
        std::move(robust_description),
        std::move(bilevel_description)
    };
}

int main(int t_argc, const char** t_argv) {

    if (t_argc != 2) {
        std::cerr << "Usage: " << t_argv[0] << " <destination_folder>\n";
        return 1;
    }

    const std::string destination_folder = t_argv[1];
    Env env;

    std::mt19937 engine(0);
    for (unsigned int n = 5 ; n <= 30 ; n += 5) {
        for (unsigned int index = 0 ; index < 20 ; ++index) {

            const auto& instance_name = "cbp_N" + std::to_string(n) + "_" + std::to_string(index);
            const auto instance_folder = destination_folder + "/" + instance_name;

            const Instance instance(n, engine);
#ifdef LOANS
            to_files(build_model(env, instance, true), instance_folder + "/models/uncertain_obj_and_matrix_loans/");
#else
            to_files(build_model(env, instance, false), instance_folder + "/models/uncertain_obj_and_matrix/");
#endif

            // Create uncertainty sets
            generate_box_uncertainty_set_files(
                Dim<1>(4),
                { { -1., 1. } },
                Continuous,
                instance_folder + "/uncertainty_sets");
        }
    }

    return 0;
}
