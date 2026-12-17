//
// Robust shortest path with a decision-dependent discrete knapsack uncertainty set, from
// Lefebvre, Schmidt, Stevens, Thürauf, "A Computational Study for Solving Decision-Dependent Robust Problems as
// Bilevel Optimization Problems" (arXiv:2503.01559), Sections 4.1.2 and 5.5.2.
//
// The raw data are the instances shortest_path_<n>_<k> (n in {2, 4, ..., 20} nodes, k in 1..10) of
// https://github.com/simstevens/ddro-via-bilevel (instances/shortest_path_discrete_knapsack):
//   - <name>.graphml: directed graph, arc costs dbar_a, source and target nodes;
//   - <name>.kp: seed, budget b, decision-dependence weights w_a, knapsack weights f_a (arcs in graphml order).
// The 2-node graphs are skipped: their only s-t path is the arc s -> t, so there is no decision to make.
// The models are built from these files (the authors' .mps file of shortest_path_18_8 is missing from their
// repository); for the other 99 instances, they coincide with the authors' .mps files.
//
//   min_y  sum_a dbar_a y_a + max_{u in U(y)} sum_a dhat_a u_a y_a,   y in {0,1}^A satisfying flow conservation,
//   U(y) = { u in {0,1}^A : sum_a f_a u_a <= b + sum_a w_a y_a },     dhat_a = 0.5 dbar_a.
//
// Two models: uncertain_obj (the deviations enter the objective) and uncertain_matrix (epigraph reformulation,
// the deviations enter the constraint matrix). The uncertainty set discrete_knapsack.lp contains the variables y,
// i.e., it is decision-dependent.
//
#include <fstream>
#include <map>
#include <iostream>
#include <regex>
#include <sstream>

#include "../to_files.h"

using namespace idol;

struct Arc { unsigned int from, to; double cost; };

struct Instance {
    std::string name;
    unsigned int n_nodes = 0, source = 0, target = 0;
    std::vector<Arc> arcs;
    double budget = 0;
    std::vector<double> w, f;
};

std::vector<double> read_list(const std::string& t_line) {
    std::vector<double> result;
    std::istringstream ss(std::regex_replace(t_line, std::regex(R"([\[\],])"), " "));
    double value;
    while (ss >> value) { result.push_back(value); }
    return result;
}

Instance read_instance(const std::filesystem::path& t_graphml, const std::filesystem::path& t_kp) {
    Instance result;
    result.name = t_graphml.stem().string();

    std::ifstream graph(t_graphml);
    if (!graph) { throw std::runtime_error("Could not open " + t_graphml.string()); }
    std::stringstream buffer;
    buffer << graph.rdbuf();
    const std::string text = buffer.str();
    // keys of the source/target/weight attributes
    std::map<std::string, std::string> key_of;
    const std::regex key(R"re(<key id="(\w+)" for="\w+" attr.name="(\w+)")re");
    for (auto it = std::sregex_iterator(text.begin(), text.end(), key) ; it != std::sregex_iterator() ; ++it) {
        key_of[(*it)[2]] = (*it)[1];
    }
    const std::regex node(R"re(<node id="(\d+)"\s*(/>|>([\s\S]*?)</node>))re");
    for (auto it = std::sregex_iterator(text.begin(), text.end(), node) ; it != std::sregex_iterator() ; ++it) {
        const unsigned int id = std::stoul((*it)[1]);
        const std::string body = (*it)[3];
        result.n_nodes = std::max(result.n_nodes, id + 1);
        if (body.find("\"" + key_of.at("source") + "\">True") != std::string::npos) { result.source = id; }
        if (body.find("\"" + key_of.at("target") + "\">True") != std::string::npos) { result.target = id; }
    }
    const std::regex edge(R"re(<edge source="(\d+)" target="(\d+)">\s*<data key="(\w+)">([-+0-9.eE]+)</data>)re");
    for (auto it = std::sregex_iterator(text.begin(), text.end(), edge) ; it != std::sregex_iterator() ; ++it) {
        if ((*it)[3] != key_of.at("weight")) { throw std::runtime_error("Unexpected edge data in " + t_graphml.string()); }
        result.arcs.push_back({ (unsigned int) std::stoul((*it)[1]), (unsigned int) std::stoul((*it)[2]), std::stod((*it)[4]) });
    }

    std::ifstream kp(t_kp);
    if (!kp) { throw std::runtime_error("Could not open " + t_kp.string()); }
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(kp, line)) { if (!line.empty()) { lines.push_back(line); } }
    if (lines.size() != 4) { throw std::runtime_error("Could not parse " + t_kp.string()); }
    result.budget = std::stod(lines[1]);
    result.w = read_list(lines[2]);
    result.f = read_list(lines[3]);
    if (result.w.size() != result.arcs.size() || result.f.size() != result.arcs.size()) {
        throw std::runtime_error("Inconsistent number of arcs in " + t_kp.string());
    }
    return result;
}

std::string arc_name(const Arc& t_arc) { return std::to_string(t_arc.from) + "_" + std::to_string(t_arc.to); }

// Flow-conservation constraints and arc variables y_<i>_<j>
std::vector<Var> add_paths(Model& t_model, const Instance& t_instance) {
    std::vector<Var> y;
    for (const auto& arc : t_instance.arcs) {
        y.push_back(t_model.add_var(0, 1, Binary, arc.cost, "y_" + arc_name(arc)));
    }
    for (unsigned int v = 0 ; v < t_instance.n_nodes ; ++v) {
        AffExpr<Var> balance; // inflow - outflow
        for (unsigned int a = 0 ; a < t_instance.arcs.size() ; ++a) {
            if (t_instance.arcs[a].to == v) { balance += y[a]; }
            if (t_instance.arcs[a].from == v) { balance -= y[a]; }
        }
        if (v == t_instance.source) {
            t_model.add_ctr(-1 * std::move(balance) == 1, "flow_cons_source");
        } else if (v == t_instance.target) {
            t_model.add_ctr(std::move(balance) == 1, "flow_cons_target");
        } else {
            t_model.add_ctr(std::move(balance) == 0, "flow_cons_inner_nodes_" + std::to_string(v));
        }
    }
    return y;
}

// U(y) = { u in {0,1}^A : sum_a f_a u_a - sum_a w_a y_a <= b }, sharing the variables y with the model
std::pair<Model, std::vector<Var>> build_uncertainty_set(Env& t_env, const Instance& t_instance, const std::vector<Var>& t_y) {
    Model result(t_env);
    for (const auto& var : t_y) { result.add(var); result.set_var_obj(var, 0.); }  // the set has no objective
    std::vector<Var> u;
    for (const auto& arc : t_instance.arcs) {
        u.push_back(result.add_var(0, 1, Binary, 0, "u_" + arc_name(arc)));
    }
    AffExpr<Var> lhs;
    for (unsigned int a = 0 ; a < t_instance.arcs.size() ; ++a) {
        lhs += t_instance.f[a] * u[a] - t_instance.w[a] * t_y[a];
    }
    result.add_ctr(std::move(lhs) <= t_instance.budget, "primal_lower");
    return { std::move(result), std::move(u) };
}

void generate(Env& t_env, const Instance& t_instance, const std::filesystem::path& t_folder) {
    const unsigned int A = t_instance.arcs.size();

    // uncertain_obj
    {
        Model model(t_env);
        const auto y = add_paths(model, t_instance);
        auto [uncertainty_set, u] = build_uncertainty_set(t_env, t_instance, y);
        Robust::Description description(uncertainty_set);
        for (unsigned int a = 0 ; a < A ; ++a) {
            description.set_uncertain_obj(y[a], .5 * t_instance.arcs[a].cost * u[a]);
        }
        idol_instances::write_model(model, description, t_folder / "models" / "uncertain_obj");
        idol_instances::write_lp(uncertainty_set, t_folder / "uncertainty_sets" / "discrete_knapsack.lp");
    }

    // uncertain_matrix: min z s.t. z >= sum_a (dbar_a + dhat_a u_a) y_a
    {
        Model model(t_env);
        const auto y = add_paths(model, t_instance);
        auto [uncertainty_set, u] = build_uncertainty_set(t_env, t_instance, y);
        double upper_bound = 0;
        for (const auto& arc : t_instance.arcs) { upper_bound += 1.5 * arc.cost; }
        const auto z = model.add_var(0, upper_bound, Continuous, 0, "z");
        AffExpr<Var> nominal;
        for (unsigned int a = 0 ; a < A ; ++a) { nominal += t_instance.arcs[a].cost * y[a]; }
        const auto c = model.add_ctr(z - std::move(nominal) >= 0, "epigraph");
        model.set_obj_expr(z);
        Robust::Description description(uncertainty_set);
        for (unsigned int a = 0 ; a < A ; ++a) {
            description.set_uncertain_mat_coeff(c, y[a], -.5 * t_instance.arcs[a].cost * u[a]);
        }
        idol_instances::write_model(model, description, t_folder / "models" / "uncertain_matrix");
    }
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
        if (entry.path().extension() != ".graphml") { continue; }
        if (entry.path().stem().string().rfind("shortest_path_2_", 0) == 0) { continue; }  // a single s-t path
        files.insert(entry.path());
    }

    Env env;
    for (const auto& graphml : files) {
        auto kp = graphml;
        kp.replace_extension(".kp");
        const auto instance = read_instance(graphml, kp);
        generate(env, instance, destination_folder / instance.name);
    }

    return 0;
}
