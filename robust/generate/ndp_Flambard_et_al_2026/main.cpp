//
// Two-stage robust network design problem with uncertain demands and arc disruptions, as in
// Flambard, Arslan, Detienne (2025), "A semi-infinite constraint generation algorithm for two-stage robust
// optimization problems", INFORMS Journal on Computing (2026). The problem was introduced by Ayoub and Poss (2016).
//
// Networks are SNDlib instances (Orlowski et al., 2010) as provided in https://github.com/INFORMSJoC/2025.1491
// (data/); giul39_5 is the subgraph of giul39 induced by its first 5 nodes. The model and data processing
// follow src/network_data.jl and src/network_framework.jl of that repository:
//   - every link of the file is a directed arc a, with unit capacity cost round(module_cost / module_capacity, 5)
//     of its first module;
//   - the K commodities are the K demands with the largest values, selected and ordered as in network_data.jl;
//   - the demand deviation of a commodity is 0.4 times its nominal demand.
//
//   min  sum_a cost_a x_a   s.t.  x >= 0 and, for all (gamma, delta) in U, there exists y >= 0 with
//        flow conservation for each commodity k: demand dbar_k + dhat_k delta_k from s_k to t_k
//        sum_k y_ka <= x_a (1 - gamma_a)                     for each arc a
//
//   U = { gamma in [0,1]^A, delta in [0,1]^K : sum_a gamma_a <= Gamma, sum_k delta_k <= Delta }
//
// The second stage is a feasibility problem (no recourse cost).
//
#include <cmath>
#include <fstream>
#include <map>
#include <iostream>
#include <sstream>

#include "../to_files.h"

using namespace idol;

struct Arc { std::string name; unsigned int from, to; double unit_cost; };
struct Commodity { std::string name; unsigned int source, target; double nominal, deviation; };
struct Network {
    std::string name;
    std::vector<std::string> nodes;
    std::vector<Arc> arcs;
    std::vector<std::vector<std::string>> demand_lines; // tokens of each line of the DEMANDS section, in file order
};

// Splits a line into whitespace-separated tokens.
std::vector<std::string> tokenize(const std::string& t_line) {
    std::istringstream ss(t_line);
    std::vector<std::string> result;
    std::string token;
    while (ss >> token) { result.push_back(token); }
    return result;
}

double round_to(double t_value, int t_digits) {
    const double factor = std::pow(10., t_digits);
    return std::round(t_value * factor) / factor;
}

Network read_network(const std::filesystem::path& t_path) {
    std::ifstream file(t_path);
    if (!file) { throw std::runtime_error("Could not open " + t_path.string()); }
    Network result;
    result.name = t_path.stem().string();
    std::string line, section;
    std::map<std::string, unsigned int> node_index;
    while (std::getline(file, line)) {
        const auto tokens = tokenize(line);
        if (tokens.empty() || tokens[0][0] == '#' || tokens[0][0] == '?') { continue; }
        if (tokens.size() >= 2 && tokens[1] == "(" && (tokens[0] == "NODES" || tokens[0] == "LINKS" || tokens[0] == "DEMANDS" || tokens[0] == "ADMISSIBLE_PATHS")) {
            section = tokens[0];
            continue;
        }
        if (tokens[0] == ")") { section.clear(); continue; }
        if (section == "NODES") {
            node_index[tokens[0]] = result.nodes.size();
            result.nodes.push_back(tokens[0]);
        } else if (section == "LINKS") {
            // <link_id> ( <source> <target> ) <pre_cap> <pre_cap_cost> <routing_cost> <setup_cost> ( <module_capacity> <module_cost> ... )
            const double module_capacity = std::stod(tokens[10]);
            const double module_cost = std::stod(tokens[11]);
            result.arcs.push_back({ tokens[0], node_index.at(tokens[2]), node_index.at(tokens[3]), round_to(module_cost / module_capacity, 5) });
        } else if (section == "DEMANDS") {
            result.demand_lines.push_back(tokens);
        }
    }
    return result;
}

// Literal port of the commodity selection of network_data.jl (1-based positions as in the original code).
// Returns the selected demand lines (0-based indices), sorted by increasing demand value.
std::vector<unsigned int> select_commodities(const Network& t_network, unsigned int t_K) {
    const auto value = [&](unsigned int t_l) { return std::stod(t_network.demand_lines[t_l - 1][6]); }; // t_l is 1-based
    std::vector<unsigned int> list = { 1 };
    for (unsigned int l_act = 2 ; l_act <= t_K ; ++l_act) {
        unsigned int ind = 1;
        while (ind < l_act && value(l_act) > value(list[ind - 1])) { ++ind; }
        std::vector<unsigned int> new_list(l_act);
        unsigned int el = 1;
        for ( ; el < ind ; ++el) { new_list[el - 1] = list[el - 1]; }
        new_list[ind - 1] = l_act;
        for ( ; el < l_act ; ++el) { new_list[el] = list[el - 1]; }
        list = std::move(new_list);
    }
    for (unsigned int l_act = t_K + 1 ; l_act <= t_network.demand_lines.size() ; ++l_act) {
        unsigned int ind = 0;
        while (ind < t_K && value(l_act) > value(list[ind])) { ++ind; }
        if (ind > 0) {
            std::vector<unsigned int> new_list(t_K);
            unsigned int el = 1;
            for ( ; el < ind ; ++el) { new_list[el - 1] = list[el]; }
            new_list[ind - 1] = l_act;
            for ( ; el < t_K ; ++el) { new_list[el] = list[el]; }
            list = std::move(new_list);
        }
    }
    std::vector<unsigned int> result;
    for (const auto l : list) { result.push_back(l - 1); }
    return result;
}

std::vector<Commodity> make_commodities(const Network& t_network, unsigned int t_K) {
    std::map<std::string, unsigned int> node_index;
    for (unsigned int v = 0 ; v < t_network.nodes.size() ; ++v) { node_index[t_network.nodes[v]] = v; }
    std::vector<Commodity> result;
    for (const auto l : select_commodities(t_network, t_K)) {
        const auto& tokens = t_network.demand_lines[l];
        const double nominal = std::stod(tokens[6]);
        result.push_back({ tokens[0], node_index.at(tokens[2]), node_index.at(tokens[3]), nominal, .4 * nominal });
    }
    return result;
}

std::tuple<Model, Robust::Description, Bilevel::Description>
build_model(Env& t_env, const Network& t_network, const std::vector<Commodity>& t_commodities) {

    Model model(t_env);
    Model uncertainty_set(t_env);
    const unsigned int V = t_network.nodes.size();
    const unsigned int A = t_network.arcs.size();
    const unsigned int K = t_commodities.size();

    const auto& x = model.add_vars(Dim<1>(A), 0, Inf, Continuous, 0, "x");
    const auto& y = model.add_vars(Dim<2>(K, A), 0, Inf, Continuous, 0, "y");
    const auto& gamma = uncertainty_set.add_vars(Dim<1>(A), 0, 1, Continuous, 0, "gamma");
    const auto& delta = uncertainty_set.add_vars(Dim<1>(K), 0, 1, Continuous, 0, "delta");

    Robust::Description robust_description(uncertainty_set);
    Bilevel::Description bilevel_description(t_env);

    // Flow conservation: inflow - outflow = demand at the target, -demand at the source, 0 elsewhere
    for (unsigned int k = 0 ; k < K ; ++k) {
        const auto& commodity = t_commodities[k];
        for (unsigned int v = 0 ; v < V ; ++v) {
            AffExpr<Var> balance;
            for (unsigned int a = 0 ; a < A ; ++a) {
                if (t_network.arcs[a].to == v) { balance += y[k][a]; }
                if (t_network.arcs[a].from == v) { balance -= y[k][a]; }
            }
            double rhs = 0, sign = 0;
            if (v == commodity.source) { rhs = -commodity.nominal; sign = -1; }
            if (v == commodity.target) { rhs = commodity.nominal; sign = 1; }
            const auto c = model.add_ctr(std::move(balance) == rhs, "flow_" + std::to_string(k) + "_" + std::to_string(v));
            if (sign != 0) {
                robust_description.set_uncertain_rhs(c, sign * commodity.deviation * delta[k]);
            }
            bilevel_description.make_lower_level(c);
        }
    }

    // Capacity of (possibly disrupted) arcs
    for (unsigned int a = 0 ; a < A ; ++a) {
        const auto c = model.add_ctr(idol_Sum(k, Range(K), y[k][a]) <= x[a], "capacity_" + std::to_string(a));
        robust_description.set_uncertain_mat_coeff(c, x[a], gamma[a]);
        bilevel_description.make_lower_level(c);
    }

    model.set_obj_expr(idol_Sum(a, Range(A), t_network.arcs[a].unit_cost * x[a]));

    for (const auto& var : model.vars()) {
        if (var.name().starts_with("y_")) {
            bilevel_description.make_lower_level(var);
        }
    }

    return { std::move(model), std::move(robust_description), std::move(bilevel_description) };
}

Model build_uncertainty_set(Env& t_env, unsigned int t_A, unsigned int t_K, double t_Gamma, double t_Delta) {
    Model result(t_env);
    const auto& gamma = result.add_vars(Dim<1>(t_A), 0, 1, Continuous, 0, "gamma");
    const auto& delta = result.add_vars(Dim<1>(t_K), 0, 1, Continuous, 0, "delta");
    result.add_ctr(idol_Sum(a, Range(t_A), gamma[a]) <= std::min<double>(t_Gamma, t_A), "disruption_budget");
    result.add_ctr(idol_Sum(k, Range(t_K), delta[k]) <= std::min<double>(t_Delta, t_K), "demand_budget");
    return result;
}

int main(int t_argc, const char** t_argv) {

    if (t_argc != 3 && t_argc != 4) {
        std::cerr << "Usage: " << t_argv[0] << " <src_folder> <destination_folder> [--print-commodities]\n";
        return 1;
    }

    const std::filesystem::path src_folder = t_argv[1];
    const std::filesystem::path destination_folder = t_argv[2];
    const bool print_commodities = t_argc == 4;

    // Networks, numbers of commodities and budgets of the experiments
    const std::vector<double> Gammas = { 0., 1., 1.5 };
    const std::vector<double> Deltas = { 1., 1.5, 2., 2.5, 3., 3.5, 4., 4.5 };
    const std::vector<std::tuple<std::string, std::vector<unsigned int>, std::vector<double>>> experiments = {
        { "giul39", { 10, 20, 30, 40, 50 }, Deltas },
        { "janos-us", { 10, 20, 30, 40, 50 }, Deltas },
        { "janos-us-ca", { 10, 20, 30, 40, 50 }, Deltas },
        { "sun", { 10, 20, 30, 40, 50 }, Deltas },
        { "giul39_5", { 1, 2, 3, 4, 5 }, { 1. } },
    };

    Env env;
    for (const auto& [network_name, Ks, deltas] : experiments) {
        const auto network = read_network(src_folder / (network_name + ".txt"));
        for (const unsigned int K : Ks) {
            const auto commodities = make_commodities(network, K);
            if (print_commodities) {
                std::cout << network_name << ' ' << K;
                for (const auto& commodity : commodities) { std::cout << ' ' << commodity.name; }
                std::cout << '\n';
                continue;
            }
            const auto folder = destination_folder / (network_name + "_K" + std::to_string(K));
            to_files(build_model(env, network, commodities), folder / "models" / "uncertain_rhs_and_technology_matrix");
            for (const double Gamma : Gammas) {
                for (const double Delta : deltas) {
                    idol_instances::write_mps(
                        build_uncertainty_set(env, network.arcs.size(), K, Gamma, Delta),
                        folder / "uncertainty_sets",
                        "disruption_demand-G" + idol_instances::format_number(Gamma) + "-D" + idol_instances::format_number(Delta)
                    );
                }
            }
        }
    }

    return 0;
}
