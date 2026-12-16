//
// Shortest path (route planning) with uncertain arc weights, from Hanasusanto, Kuhn, Wiesemann (2015),
// "K-adaptability in two-stage robust binary programming", Operations Research 63(4):877-891, Section 4.2,
// also studied by Subramanyam, Gounaris, Wiesemann (2020), Mathematical Programming Computation, Section 4.1.
//
// Instances are generated with the generator gen_SPP of Subramanyam et al.
// (https://github.com/AnirudhSubramanyam/KAdaptabilitySolver, inc/instance_spp.hpp), with the random number
// generator of libstdc++ (std::default_random_engine = std::minstd_rand0, std::uniform_real_distribution through
// std::generate_canonical), re-implemented here so that the instances do not depend on the standard library:
//   - N nodes uniformly in [0, 10]^2, weights d0_ij = Euclidean distance;
//   - the 70% longest arcs (floor(0.7 N (N - 1))) are removed, the longest one defining the source and the target;
//   - seeds without any path from the source to the target are skipped (7 of the first 140), and the first 20
//     remaining seeds are kept for every N; instances are named spp_N<n>_<seed>, with the seed of gen_SPP;
//   - d_ij(xi) = (1 + xi_ij / 2) d0_ij, xi in { xi in [0,1]^A : sum xi <= Gamma }, Gamma in {3, 6}.
// There are no first-stage decisions:  max_xi min_{y in Y} d(xi)^T y, where Y is the set of s-t paths
//   sum_{(j,l)} y_jl - sum_{(i,j)} y_ij >= I[j = s] - I[j = t],  y binary.
//
#include <cmath>
#include <iostream>
#include <limits>
#include <map>

#include "../to_files.h"

using namespace idol;

// std::minstd_rand0
class MinStdRand0 {
    std::uint_fast32_t m_state;
public:
    explicit MinStdRand0(std::uint_fast32_t t_seed) : m_state(t_seed % 2147483647u == 0 ? 1 : t_seed % 2147483647u) {}
    static constexpr std::uint_fast32_t min() { return 1; }
    static constexpr std::uint_fast32_t max() { return 2147483646u; }
    std::uint_fast32_t operator()() { m_state = (std::uint_fast64_t) m_state * 16807u % 2147483647u; return m_state; }
};

// libstdc++'s std::generate_canonical<double, 53> followed by uniform_real_distribution(a, b)
double uniform(MinStdRand0& t_engine, double t_a, double t_b) {
    const long double range = (long double) MinStdRand0::max() - (long double) MinStdRand0::min() + 1.0L;
    const std::size_t log2r = std::log(range) / std::log(2.0L);
    const std::size_t k = std::max<std::size_t>(1UL, (53 + log2r - 1UL) / log2r);
    double sum = 0, factor = 1;
    for (std::size_t i = 0 ; i < k ; ++i) {
        sum += double(t_engine() - MinStdRand0::min()) * factor;
        factor *= (double) range;
    }
    double result = sum / factor;
    if (result >= 1.) { result = std::nextafter(1., 0.); }
    return result * (t_b - t_a) + t_a;
}

struct Instance {
    unsigned int N = 0, source = 0, target = 0;
    std::vector<std::vector<double>> costs; // -1 if the arc does not exist (0-indexed)
};

unsigned int instance_arcs_count(const Instance& t_instance) {
    unsigned int result = 0;
    for (unsigned int i = 0 ; i < t_instance.N ; ++i) for (unsigned int j = 0 ; j < t_instance.N ; ++j) {
        if (i != j && t_instance.costs[i][j] >= 0) { ++result; }
    }
    return result;
}

bool has_path(const Instance& t_instance) {
    std::vector<bool> seen(t_instance.N, false);
    std::vector<unsigned int> stack = { t_instance.source };
    seen[t_instance.source] = true;
    while (!stack.empty()) {
        const unsigned int v = stack.back();
        stack.pop_back();
        for (unsigned int w = 0 ; w < t_instance.N ; ++w) {
            if (v != w && !seen[w] && t_instance.costs[v][w] >= 0) { seen[w] = true; stack.push_back(w); }
        }
    }
    return seen[t_instance.target];
}

// Port of gen_SPP(data, n, seed)
Instance generate(unsigned int t_n, int t_seed) {
    MinStdRand0 engine(1111 + t_seed);
    Instance result;
    result.N = t_n;
    unsigned int A = t_n * (t_n - 1);
    result.costs.assign(t_n, std::vector<double>(t_n, -1.));
    std::vector<std::pair<double, double>> coordinates;
    for (unsigned int i = 0 ; i < t_n ; ++i) {
        const double x = uniform(engine, 0., 10.);
        const double y = uniform(engine, 0., 10.);
        coordinates.emplace_back(x, y);
    }
    for (unsigned int i = 0 ; i < t_n ; ++i) {
        for (unsigned int j = i + 1 ; j < t_n ; ++j) {
            const double xd = std::abs(coordinates[i].first - coordinates[j].first);
            const double yd = std::abs(coordinates[i].second - coordinates[j].second);
            result.costs[i][j] = result.costs[j][i] = std::sqrt(xd * xd + yd * yd);
        }
    }
    const unsigned int D = (7 * A) / 10;
    for (unsigned int count = 1 ; count <= D ; ++count) {
        double max = -1.;
        unsigned int s = 0, t = 0;
        for (unsigned int i = 0 ; i < t_n ; ++i) {
            result.costs[i][i] = -1.;
            for (unsigned int j = 0 ; j < t_n ; ++j) {
                if (i != j && result.costs[i][j] > max) { max = result.costs[i][j]; s = i; t = j; }
            }
        }
        result.costs[s][t] = -1.;
        if (count == 1) { result.source = s; result.target = t; }
    }
    return result;
}

std::tuple<Model, Robust::Description, Bilevel::Description> build_model(Env& t_env, const Instance& t_instance) {
    const unsigned int N = t_instance.N;
    Model model(t_env);
    Model uncertainty_set(t_env);
    Robust::Description robust_description(uncertainty_set);
    Bilevel::Description bilevel_description(t_env);

    std::map<std::pair<unsigned int, unsigned int>, Var> y;
    for (unsigned int i = 0 ; i < N ; ++i) {
        for (unsigned int j = 0 ; j < N ; ++j) {
            const double cost = t_instance.costs[i][j];
            if (i == j || cost < 0) { continue; }
            const auto name = std::to_string(i) + "_" + std::to_string(j);
            const auto var = model.add_var(0, 1, Binary, cost, "y_" + name);
            const auto u = uncertainty_set.add_var(0, 1, Continuous, 0, "u_" + std::to_string(y.size()));
            robust_description.set_uncertain_obj(var, .5 * cost * u);
            bilevel_description.make_lower_level(var);
            y.emplace(std::make_pair(i, j), var);
        }
    }
    for (unsigned int v = 0 ; v < N ; ++v) {
        AffExpr<Var> balance; // outflow - inflow
        for (const auto& [arc, var] : y) {
            if (arc.first == v) { balance += var; }
            if (arc.second == v) { balance -= var; }
        }
        const double rhs = (v == t_instance.source ? 1. : 0.) - (v == t_instance.target ? 1. : 0.);
        bilevel_description.make_lower_level(model.add_ctr(std::move(balance) >= rhs, "flow_" + std::to_string(v)));
    }
    return { std::move(model), std::move(robust_description), std::move(bilevel_description) };
}

int main(int t_argc, const char** t_argv) {

    if (t_argc != 2 && t_argc != 3) {
        std::cerr << "Usage: " << t_argv[0] << " <destination_folder> [--print]\n";
        return 1;
    }
    const std::filesystem::path destination_folder = t_argv[1];
    const bool print = t_argc == 3;

    Env env;
    for (unsigned int n = 20 ; n <= 50 ; n += 5) {
        for (int seed = 1, count = 0 ; count < 20 ; ++seed) {
            const auto instance = generate(n, seed);
            if (!has_path(instance)) { continue; } // the target cannot be reached: infeasible
            ++count;
            if (print) {
                std::cout.precision(17);
                std::cout << n << ' ' << seed << ' ' << instance.source + 1 << ' ' << instance.target + 1;
                for (unsigned int i = 0 ; i < n ; ++i) for (unsigned int j = 0 ; j < n ; ++j) {
                    if (instance.costs[i][j] >= 0) { std::cout << ' ' << i + 1 << ',' << j + 1 << ':' << instance.costs[i][j]; }
                }
                std::cout << '\n';
                continue;
            }
            const auto folder = destination_folder / ("spp_N" + std::to_string(n) + "_" + std::to_string(seed));
            to_files(build_model(env, instance), folder / "models" / "uncertain_obj");
            generate_budgeted_uncertainty_set_files(Dim<1>(instance_arcs_count(instance)), { 3., 6. }, Continuous, folder / "uncertainty_sets");
        }
    }
    return 0;
}
