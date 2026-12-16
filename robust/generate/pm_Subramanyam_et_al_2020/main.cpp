//
// Worst-case makespan of a project with uncertain task durations, from Subramanyam, Gounaris, Wiesemann (2020),
// "K-adaptability in two-stage mixed-integer robust optimization", Mathematical Programming Computation 12:193-224,
// Section 4.4, on the instance class of Wiesemann, Kuhn, Rustem (2012), "Robust resource allocations in temporal
// networks", Mathematical Programming 135:437-471, Example 2.2 (generator gen_PSP of Subramanyam et al.).
//
// Tasks V = {1, ..., N}, N = 3m + 1, arcs A = {(3l+1, 3l+p), (3l+p, 3l+4) : l = 0, ..., m-1, p = 2, 3}, durations
// d_{3l+2}(xi) = xi_{l+1}, d_{3l+3}(xi) = 1 - xi_{l+1}, d_{3l+1} = 0, and
//   sup_{xi in Xi} inf { y_N : y_j - y_i >= d_i(xi) for all (i, j) in A, y >= 0 },
//   Xi = { xi in R^m_+ : || xi - e/2 ||_1 <= 1/2 }.
// The optimal value is (m + 1) / 2, while static and affine decision rules give m (Wiesemann et al., Example 2.2).
// The l1-ball is written with auxiliary variables w_l >= |xi_l - 1/2|, sum_l w_l <= 1/2.
//
#include <iostream>

#include "../to_files.h"

using namespace idol;

std::tuple<Model, Robust::Description, Bilevel::Description> build_model(Env& t_env, const Model& t_uncertainty_set, const std::vector<Var>& t_u) {
    const unsigned int m = t_u.size();
    const unsigned int N = 3 * m + 1;
    Model model(t_env);
    Robust::Description robust_description(t_uncertainty_set);
    Bilevel::Description bilevel_description(t_env);

    std::vector<Var> y;
    for (unsigned int i = 1 ; i <= N ; ++i) {
        y.emplace_back(model.add_var(0, Inf, Continuous, i == N ? 1. : 0., "y_" + std::to_string(i)));
        bilevel_description.make_lower_level(y.back());
    }
    for (unsigned int l = 0 ; l < m ; ++l) {
        const auto& u = t_u[l];
        for (unsigned int p = 2 ; p <= 3 ; ++p) {
            const unsigned int i = 3 * l + 1, j = 3 * l + p, k = 3 * l + 4;
            // (i, j): d_i = 0
            bilevel_description.make_lower_level(model.add_ctr(y[j - 1] - y[i - 1] >= 0, "precedence_" + std::to_string(i) + "_" + std::to_string(j)));
            // (j, k): d_j = xi_{l+1} if p = 2, 1 - xi_{l+1} if p = 3
            const auto ctr = model.add_ctr(y[k - 1] - y[j - 1] >= (p == 2 ? 0. : 1.), "precedence_" + std::to_string(j) + "_" + std::to_string(k));
            bilevel_description.make_lower_level(ctr);
            robust_description.set_uncertain_rhs(ctr, p == 2 ? 1. * u : -1. * u);
        }
    }
    return { std::move(model), std::move(robust_description), std::move(bilevel_description) };
}

int main(int t_argc, const char** t_argv) {

    if (t_argc != 2) {
        std::cerr << "Usage: " << t_argv[0] << " <destination_folder>\n";
        return 1;
    }
    const std::filesystem::path destination_folder = t_argv[1];

    for (unsigned int m = 3 ; m <= 8 ; ++m) {
        Env env;
        Model uncertainty_set(env);
        const auto& u = uncertainty_set.add_vars(Dim<1>(m), 0, Inf, Continuous, 0, "u");
        const auto& w = uncertainty_set.add_vars(Dim<1>(m), 0, Inf, Continuous, 0, "w");
        for (unsigned int l = 0 ; l < m ; ++l) {
            uncertainty_set.add_ctr(w[l] - u[l] >= -.5, "abs_lower_" + std::to_string(l));
            uncertainty_set.add_ctr(w[l] + u[l] >= .5, "abs_upper_" + std::to_string(l));
        }
        uncertainty_set.add_ctr(idol_Sum(l, Range(m), w[l]) <= .5, "radius");

        const auto folder = destination_folder / ("pm_N" + std::to_string(3 * m + 1));
        to_files(build_model(env, uncertainty_set, u), folder / "models" / "uncertain_rhs");
        idol_instances::write_mps(uncertainty_set, folder / "uncertainty_sets", "l1_ball");
    }
    return 0;
}
