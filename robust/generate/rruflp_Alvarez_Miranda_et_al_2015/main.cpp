//
// Recoverable robust uncapacitated facility location (RRUFL), from
//   E. Álvarez-Miranda, E. Fernández, I. Ljubić (2015). The recoverable robust facility location problem.
//   Transportation Research Part B 79, 93-120.
//
// The instances of the paper are not available: this generator builds the ND-II (Dis) group of Section 4.1 from the
// random draws written by generate_data.py (documented seeds), for all parameter combinations of the paper:
// t in {25, 50, 75} (% of customers in R0), f in {0, 0.10, 0.25, 0.50} (fraction of interdicted links),
// sigma3 in {0, 1}, sigma4 in {0.1, 1, 4}, and |K| in {25, 50, 75} (the first |K| of 75 scenarios).
//
// Costs (Section 4.1, Dis instances), with d the Euclidean distances of the network N = (V, A):
//   c0_ij = shortest path from i to j with costs d;   c^k_ij = shortest path with d^k (100 d on interdicted links);
//   r^k_ij = 1.5 c^k_ij;   f0_j = sum_{i in R0} c0_ij / |R0|;   f^k_j = (1 + sigma3) f0_j;   p^k_j = (1 + sigma4) f0_j.
// All costs are multiplied by 1000 and rounded to the nearest integer (the coordinates lie in the unit square).
//
// Scenario k is selected by the binary parameters u_k, sum_k u_k = 1. With a_j(u) = sum_{k : j in J^k} u_k
// (facility j available) and b_i(u) = sum_{k : i in R^k} u_k (customer i requires service), the recovery problem
// (R.1)-(R.6) of scenario k is written with second-stage variables over J0 and A0 = R0 x J0:
//   min  sum_j f_j o_j + sum_j p_j q_j + sum_ij c_ij(u) x_ij + sum_ij r_ij(u) z_ij
//   s.t. y_j <= a_j(u)                                        (j can be used only if available)
//        y_j - y0_j >= a_j(u) - 1                             (R.5: a first-stage facility stays open)
//        o_j >= y_j - y0_j,  q_j >= y0_j - a_j(u)            (opening cost f (y - y0) on J^k, penalty p y0 on J0 \ J^k)
//        sum_j x0_ij + sum_j x_ij >= b_i(u),  <= 1            (R.2)
//        sum_j x_ij <= b_i(u),  sum_l z_il <= b_i(u)          (only customers of R^k are (re-)allocated)
//        sum_l z_il >= sum_j (1 - a_j(u)) x0_ij + b_i(u) - 1  (R.3: re-allocate if the first-stage facility is lost)
//        x_ij + z_ij <= y_j                                    (R.4)
//        y, x, z binary,  o, q >= 0
// where c_ij(u) = sum_{k : i in R^k, j in J^k} c^k_ij u_k (and r alike).
//
#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <sstream>

#include "../to_files.h"

using namespace idol;

struct Network {
    unsigned int n = 0;
    std::vector<std::pair<double, double>> points;
    std::vector<std::pair<unsigned int, unsigned int>> links;
};

struct Scenarios {
    std::vector<unsigned int> R0;
    std::vector<std::vector<unsigned int>> R, J;   // [k]
};

struct Interdiction {
    std::vector<double> rho;                        // [k]
    std::vector<std::vector<unsigned int>> order;   // [k] link indices
};

std::vector<unsigned int> read_list(std::istringstream& t_stream) {
    std::vector<unsigned int> result;
    unsigned int v;
    while (t_stream >> v) { result.push_back(v); }
    return result;
}

std::ifstream open(const std::filesystem::path& t_path) {
    std::ifstream file(t_path);
    if (!file) { throw std::runtime_error("Could not open " + t_path.string()); }
    return file;
}

Network read_network(const std::filesystem::path& t_path) {
    auto file = open(t_path);
    Network result;
    std::string line, keyword;
    unsigned int count;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') { continue; }
        std::istringstream ss(line);
        ss >> keyword >> count;
        if (keyword == "nodes") {
            result.n = count;
            for (unsigned int v = 0 ; v < count ; ++v) {
                std::getline(file, line);
                std::istringstream node(line);
                unsigned int id; double x, y; long population;
                node >> id >> x >> y >> population;
                result.points.emplace_back(x, y);
            }
        } else if (keyword == "links") {
            for (unsigned int e = 0 ; e < count ; ++e) {
                std::getline(file, line);
                std::istringstream link(line);
                unsigned int u, v;
                link >> u >> v;
                result.links.emplace_back(u, v);
            }
        }
    }
    return result;
}

Scenarios read_scenarios(const std::filesystem::path& t_path) {
    auto file = open(t_path);
    Scenarios result;
    std::string line, keyword;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') { continue; }
        std::istringstream ss(line);
        ss >> keyword;
        if (keyword == "R0") { result.R0 = read_list(ss); continue; }
        unsigned int k;
        ss >> k;
        (keyword == "R" ? result.R : result.J).push_back(read_list(ss));
    }
    return result;
}

Interdiction read_interdiction(const std::filesystem::path& t_path) {
    auto file = open(t_path);
    Interdiction result;
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') { continue; }
        std::istringstream ss(line);
        unsigned int k; double rho;
        ss >> k >> rho;
        result.rho.push_back(rho);
        result.order.push_back(read_list(ss));
    }
    return result;
}

// All-pairs shortest paths (Dijkstra from every node), link costs given per link index
std::vector<std::vector<double>> shortest_paths(const Network& t_network, const std::vector<double>& t_cost) {
    std::vector<std::vector<std::pair<unsigned int, double>>> adjacency(t_network.n);
    for (unsigned int e = 0 ; e < t_network.links.size() ; ++e) {
        const auto [u, v] = t_network.links[e];
        adjacency[u].emplace_back(v, t_cost[e]);
        adjacency[v].emplace_back(u, t_cost[e]);
    }
    std::vector<std::vector<double>> result(t_network.n, std::vector<double>(t_network.n, std::numeric_limits<double>::infinity()));
    for (unsigned int s = 0 ; s < t_network.n ; ++s) {
        auto& dist = result[s];
        using Item = std::pair<double, unsigned int>;
        std::priority_queue<Item, std::vector<Item>, std::greater<>> queue;
        dist[s] = 0;
        queue.emplace(0., s);
        while (!queue.empty()) {
            const auto [d, u] = queue.top();
            queue.pop();
            if (d > dist[u]) { continue; }
            for (const auto& [v, c] : adjacency[u]) {
                if (dist[u] + c < dist[v]) { dist[v] = dist[u] + c; queue.emplace(dist[v], v); }
            }
        }
    }
    return result;
}

double scaled(double t_value) { return std::round(1000. * t_value); }

std::string format(double t_value) {
    std::ostringstream ss;
    ss << t_value;
    return ss.str();
}

std::tuple<Model, Robust::Description, Bilevel::Description>
build_model(Env& t_env,
            const Network& t_network,
            const Scenarios& t_scenarios,
            const Interdiction& t_interdiction,
            unsigned int t_K,
            double t_f,
            double t_sigma3,
            double t_sigma4) {

    const auto& R0 = t_scenarios.R0;
    std::set<unsigned int> J0_set;
    for (unsigned int k = 0 ; k < t_K ; ++k) { J0_set.insert(t_scenarios.J[k].begin(), t_scenarios.J[k].end()); }
    const std::vector<unsigned int> J0(J0_set.begin(), J0_set.end());

    // first-stage costs
    std::vector<double> length;
    for (const auto& [u, v] : t_network.links) {
        const auto& [xu, yu] = t_network.points[u];
        const auto& [xv, yv] = t_network.points[v];
        length.push_back(std::hypot(xu - xv, yu - yv));
    }
    const auto sp0 = shortest_paths(t_network, length);

    // per scenario: availability, presence and second-stage costs
    std::vector<std::vector<double>> available(t_K, std::vector<double>(t_network.n, 0.)), present = available;
    std::vector<std::vector<std::vector<double>>> sp(t_K);
    for (unsigned int k = 0 ; k < t_K ; ++k) {
        for (const unsigned int j : t_scenarios.J[k]) { available[k][j] = 1.; }
        for (const unsigned int i : t_scenarios.R[k]) { present[k][i] = 1.; }
        auto length_k = length;
        const auto n_interdicted = (unsigned int) std::lround(t_f * (double) t_network.links.size() * t_interdiction.rho[k]);
        for (unsigned int e = 0 ; e < n_interdicted ; ++e) { length_k[t_interdiction.order[k][e]] *= 100.; }
        sp[k] = shortest_paths(t_network, length_k);
    }

    Model model(t_env);
    Model uncertainty_set(t_env);
    const auto u = uncertainty_set.add_vars(Dim<1>(t_K), 0, 1, Binary, 0, "u");
    Robust::Description robust_description(uncertainty_set);
    Bilevel::Description bilevel_description(t_env);

    const auto a = [&](unsigned int t_j) {
        LinExpr<Var> result;
        for (unsigned int k = 0 ; k < t_K ; ++k) { if (available[k][t_j] > 0) { result += u[k]; } }
        return result;
    };
    const auto b = [&](unsigned int t_i) {
        LinExpr<Var> result;
        for (unsigned int k = 0 ; k < t_K ; ++k) { if (present[k][t_i] > 0) { result += u[k]; } }
        return result;
    };
    const auto second_stage_var = [&](const Var& t_var) { bilevel_description.make_lower_level(t_var); return t_var; };
    const auto second_stage_ctr = [&](const Ctr& t_ctr) { bilevel_description.make_lower_level(t_ctr); return t_ctr; };
    const auto id = [](unsigned int t_i, unsigned int t_j) { return std::to_string(t_i) + "_" + std::to_string(t_j); };

    std::map<unsigned int, Var> y0, y, o, q;
    std::map<std::pair<unsigned int, unsigned int>, Var> x0, x, z;
    for (const unsigned int j : J0) {
        double f0 = 0;
        for (const unsigned int i : R0) { f0 += sp0[i][j]; }
        f0 /= (double) R0.size();
        y0.emplace(j, model.add_var(0, 1, Binary, scaled(f0), "y0_" + std::to_string(j)));
        y.emplace(j, second_stage_var(model.add_var(0, 1, Binary, 0, "y_" + std::to_string(j))));
        o.emplace(j, second_stage_var(model.add_var(0, 1, Continuous, scaled((1 + t_sigma3) * f0), "o_" + std::to_string(j))));
        q.emplace(j, second_stage_var(model.add_var(0, 1, Continuous, scaled((1 + t_sigma4) * f0), "q_" + std::to_string(j))));
    }
    for (const unsigned int i : R0) {
        for (const unsigned int j : J0) {
            x0.emplace(std::make_pair(i, j), model.add_var(0, 1, Binary, scaled(sp0[i][j]), "x0_" + id(i, j)));
            const auto& x_ij = x.emplace(std::make_pair(i, j), second_stage_var(model.add_var(0, 1, Binary, 0, "x_" + id(i, j)))).first->second;
            const auto& z_ij = z.emplace(std::make_pair(i, j), second_stage_var(model.add_var(0, 1, Binary, 0, "z_" + id(i, j)))).first->second;
            LinExpr<Var> c, r;
            for (unsigned int k = 0 ; k < t_K ; ++k) {
                if (present[k][i] > 0 && available[k][j] > 0) {
                    c += scaled(sp[k][i][j]) * u[k];
                    r += scaled(1.5 * sp[k][i][j]) * u[k];
                }
            }
            if (!c.empty()) {
                robust_description.set_uncertain_obj(x_ij, c);
                robust_description.set_uncertain_obj(z_ij, r);
            }
        }
    }

    // first stage: (FS.1), (FS.2)
    for (const unsigned int i : R0) {
        for (const unsigned int j : J0) { model.add_ctr(x0.at({ i, j }) <= y0.at(j), "fs1_" + id(i, j)); }
        model.add_ctr(idol_Sum(j, J0, x0.at({ i, j })) <= 1, "fs2_" + std::to_string(i));
    }

    // second stage
    for (const unsigned int j : J0) {
        const auto avail = second_stage_ctr(model.add_ctr(y.at(j) <= 0, "avail_" + std::to_string(j)));
        robust_description.set_uncertain_rhs(avail, a(j));
        const auto keep = second_stage_ctr(model.add_ctr(y.at(j) - y0.at(j) >= -1, "keep_" + std::to_string(j)));
        robust_description.set_uncertain_rhs(keep, a(j));
        second_stage_ctr(model.add_ctr(o.at(j) - y.at(j) + y0.at(j) >= 0, "open_" + std::to_string(j)));
        const auto penalty = second_stage_ctr(model.add_ctr(q.at(j) - y0.at(j) >= 0, "penalty_" + std::to_string(j)));
        robust_description.set_uncertain_rhs(penalty, -a(j));
    }
    for (const unsigned int i : R0) {
        const auto first = idol_Sum(j, J0, x0.at({ i, j }));
        const auto second = idol_Sum(j, J0, x.at({ i, j }));
        const auto reallocated = idol_Sum(j, J0, z.at({ i, j }));
        const auto serve = second_stage_ctr(model.add_ctr(first + second >= 0, "serve_" + std::to_string(i)));
        robust_description.set_uncertain_rhs(serve, b(i));
        second_stage_ctr(model.add_ctr(first + second <= 1, "once_" + std::to_string(i)));
        const auto present_x = second_stage_ctr(model.add_ctr(second <= 0, "present_x_" + std::to_string(i)));
        robust_description.set_uncertain_rhs(present_x, b(i));
        const auto present_z = second_stage_ctr(model.add_ctr(reallocated <= 0, "present_z_" + std::to_string(i)));
        robust_description.set_uncertain_rhs(present_z, b(i));
        const auto realloc = second_stage_ctr(model.add_ctr(reallocated - first >= -1, "realloc_" + std::to_string(i)));
        robust_description.set_uncertain_rhs(realloc, b(i));
        for (const unsigned int j : J0) {
            robust_description.set_uncertain_mat_coeff(realloc, x0.at({ i, j }), a(j));
            second_stage_ctr(model.add_ctr(x.at({ i, j }) + z.at({ i, j }) <= y.at(j), "link_" + id(i, j)));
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

    const auto network = read_network(src_folder / "network.txt");
    const auto interdiction = read_interdiction(src_folder / "interdiction.txt");

    for (const unsigned int t : { 25u, 50u, 75u }) {
        const auto scenarios = read_scenarios(src_folder / ("scenarios_t" + std::to_string(t) + ".txt"));
        for (const unsigned int K : { 25u, 50u, 75u }) {
            for (const double f : { 0., .1, .25, .5 }) {
                for (const double sigma3 : { 0., 1. }) {
                    for (const double sigma4 : { .1, 1., 4. }) {
                        Env env;
                        const std::string name = "ndII_t" + std::to_string(t) + "_K" + std::to_string(K) + "_f" + format(f)
                                                 + "_s3-" + format(sigma3) + "_s4-" + format(sigma4);
                        const auto folder = destination_folder / name;
                        to_files(build_model(env, network, scenarios, interdiction, K, f, sigma3, sigma4), folder / "models" / "scenarios");

                        Model set(env);
                        const auto u = set.add_vars(Dim<1>(K), 0, 1, Binary, 0, "u");
                        set.add_ctr(idol_Sum(k, Range(K), u[k]) == 1, "one_scenario");
                        idol_instances::write_mps(set, folder / "uncertainty_sets", "scenarios");
                        std::cout << name << std::endl;
                    }
                }
            }
        }
    }

    return 0;
}
