//
// Supply chain design with uncertain demands, from Hanasusanto, Kuhn, Wiesemann (2015), "K-adaptability in two-stage
// robust binary programming", Operations Research 63(4):877-891, Section 4.1.
//
// N points are drawn uniformly in [0, 10]^2; point n is both the n-th candidate site and the n-th customer, and
// c_sc is the Euclidean distance between s and c. F = N / 5 factories are built, each serving at most B = N / F
// customers:
//   min_{x in {0,1}^S, e^T x = F} max_{xi in Xi} min_{y in {0,1}^{S x C}} sum_{s,c} c_sc xi_c y_sc
//   s.t. y_sc <= x_s, sum_s y_sc = 1 for all c, sum_c y_sc <= B for all s,
//   Xi = { xi in [0, xibar]^C : e^T xi = 100 }, xibar in {50 e, 100 e}.
// The code of the paper is not available: 20 instances per N in {10, 15, ..., 40} are generated with std::mt19937
// (seed 0), uniform numbers being computed from the raw output of the engine so that they do not depend on the
// standard library.
//
#include <cmath>
#include <iostream>
#include <random>

#include "../to_files.h"

using namespace idol;

double uniform(std::mt19937& t_engine, double t_a, double t_b) {
    return t_a + (t_b - t_a) * (double(t_engine()) / 4294967296.);
}

std::tuple<Model, Robust::Description, Bilevel::Description> build_model(Env& t_env, const Model& t_uncertainty_set, const std::vector<Var>& t_xi, const std::vector<std::vector<double>>& t_costs) {
    const unsigned int N = t_costs.size();
    const unsigned int F = N / 5;
    const unsigned int B = N / F;

    Model model(t_env);
    Robust::Description robust_description(t_uncertainty_set);
    Bilevel::Description bilevel_description(t_env);

    const auto& x = model.add_vars(Dim<1>(N), 0, 1, Binary, 0, "x");
    const auto& y = model.add_vars(Dim<2>(N, N), 0, 1, Binary, 0, "y");

    model.add_ctr(idol_Sum(s, Range(N), x[s]) == F, "n_factories");
    for (unsigned int s = 0 ; s < N ; ++s) {
        for (unsigned int c = 0 ; c < N ; ++c) {
            bilevel_description.make_lower_level(y[s][c]);
            bilevel_description.make_lower_level(model.add_ctr(y[s][c] <= x[s], "open_" + std::to_string(s) + "_" + std::to_string(c)));
            robust_description.set_uncertain_obj(y[s][c], t_costs[s][c] * t_xi[c]);
        }
        bilevel_description.make_lower_level(model.add_ctr(idol_Sum(c, Range(N), y[s][c]) <= B, "capacity_" + std::to_string(s)));
    }
    for (unsigned int c = 0 ; c < N ; ++c) {
        bilevel_description.make_lower_level(model.add_ctr(idol_Sum(s, Range(N), y[s][c]) == 1, "assignment_" + std::to_string(c)));
    }

    return { std::move(model), std::move(robust_description), std::move(bilevel_description) };
}

int main(int t_argc, const char** t_argv) {

    if (t_argc != 2) {
        std::cerr << "Usage: " << t_argv[0] << " <destination_folder>\n";
        return 1;
    }
    const std::filesystem::path destination_folder = t_argv[1];

    std::mt19937 engine(0);
    for (unsigned int N = 10 ; N <= 40 ; N += 5) {
        for (unsigned int k = 0 ; k < 20 ; ++k) {

            std::vector<std::pair<double, double>> points;
            for (unsigned int n = 0 ; n < N ; ++n) {
                const double a = uniform(engine, 0., 10.);
                const double b = uniform(engine, 0., 10.);
                points.emplace_back(a, b);
            }
            std::vector<std::vector<double>> costs(N, std::vector<double>(N));
            for (unsigned int s = 0 ; s < N ; ++s) {
                for (unsigned int c = 0 ; c < N ; ++c) {
                    costs[s][c] = std::hypot(points[s].first - points[c].first, points[s].second - points[c].second);
                }
            }

            const auto folder = destination_folder / ("scd_N" + std::to_string(N) + "_" + std::to_string(k));

            for (const double xibar : { 50., 100. }) {
                Env env;
                Model uncertainty_set(env);
                const auto& xi = uncertainty_set.add_vars(Dim<1>(N), 0, xibar, Continuous, 0, "u");
                uncertainty_set.add_ctr(idol_Sum(c, Range(N), xi[c]) == 100, "total_demand");
                idol_instances::write_mps(uncertainty_set, folder / "uncertainty_sets", "capped_simplex-" + idol_instances::format_number(xibar));
                if (xibar == 100.) {
                    to_files(build_model(env, uncertainty_set, xi, costs), folder / "models" / "uncertain_obj");
                }
            }
        }
    }
    return 0;
}
