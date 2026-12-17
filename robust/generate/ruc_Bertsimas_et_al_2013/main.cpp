//
// Two-stage adaptive robust unit commitment, after
//   D. Bertsimas, E. Litvinov, X. A. Sun, J. Zhao, T. Zheng (2013). Adaptive robust optimization for the security
//   constrained unit commitment problem. IEEE Transactions on Power Systems 28(1), 52-63.
//
// The ISO-NE data of the paper are not public. The instances are built from the 12 PGLib-UC rts_gmlc days
// (48 hourly periods, 73 thermal and 81 renewable units) with the unit commitment model of PGLib-UC (MODEL.pdf,
// uc_model.py), split as in the paper:
//   first stage:  commitment u, start-up v, shut-down w, start-up categories delta, with the constraints and costs
//                 involving only them (no-load cost CP^1 u, start-up costs);
//   second stage: dispatch p, reserves r, piecewise cost c and lambda, renewable output, and
//                 - network (default): DC power flow on the RTS-GMLC network (bus angles, branch flows with their
//                   continuous rating, the DC line), one energy balance per bus and period;
//                 - copper plate (COPPER_PLATE): one energy balance per period, no network.
// Uncertain nodal loads (paper, eq. (5)): d_bt = dbar_bt + dhat_bt (up_bt - um_bt), with dbar_bt = D(t) * share_b
// (RTS-GMLC bus load shares), dhat = 0.1 dbar, and per period sum_b (up_bt + um_bt) <= Delta, up, um in [0, 1].
// Slacks (paper, Section III: slack in the energy balance; Section V: penalty kappa = 5000 $/MWh on energy,
// reserve and transmission violations): load shedding and over-generation in every energy balance, reserve
// shortfall, and branch overload, all at 5000 $/MWh.
//
#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>

#include "../to_files.h"

using namespace idol;

constexpr double PENALTY = 5000.;
constexpr double BASE_MVA = 100.;

struct Thermal {
    std::string name, bus;
    int must_run = 0, up_min = 0, down_min = 0, on_t0 = 0, up_t0 = 0, down_t0 = 0;
    double p_min = 0, p_max = 0, ramp_up = 0, ramp_down = 0, ramp_startup = 0, ramp_shutdown = 0, p_t0 = 0;
    std::vector<std::pair<double, double>> pieces;   // (mw, cost)
    std::vector<std::pair<int, double>> startup;     // (lag, cost)
};

struct Renewable {
    std::string name, bus;
    std::vector<double> p_min, p_max;
};

struct Day {
    std::string name;
    unsigned int T = 0;
    std::vector<double> demand, reserves;
    std::vector<Thermal> thermal;
    std::vector<Renewable> renewable;
};

struct Branch { std::string name, from, to; double x = 0, rating = 0; };

struct Network {
    std::vector<std::string> buses;
    std::map<std::string, double> share;
    std::string reference;
    std::vector<Branch> branches, dc_lines;   // dc_lines: rating = transfer limit
};

std::ifstream open(const std::filesystem::path& t_path) {
    std::ifstream file(t_path);
    if (!file) { throw std::runtime_error("Could not open " + t_path.string()); }
    return file;
}

std::string next_line(std::ifstream& t_file) {
    std::string line;
    while (std::getline(t_file, line)) { if (!line.empty() && line[0] != '#') { return line; } }
    throw std::runtime_error("Unexpected end of file");
}

Network read_network(const std::filesystem::path& t_path) {
    auto file = open(t_path);
    Network result;
    std::string keyword; unsigned int count;
    std::istringstream(next_line(file)) >> keyword >> count;
    for (unsigned int i = 0 ; i < count ; ++i) {
        std::istringstream ss(next_line(file));
        std::string id, type; double share;
        ss >> id >> share >> type;
        result.buses.push_back(id);
        result.share[id] = share;
        if (type == "Ref") { result.reference = id; }
    }
    std::istringstream(next_line(file)) >> keyword >> count;
    for (unsigned int i = 0 ; i < count ; ++i) {
        Branch b;
        std::istringstream(next_line(file)) >> b.name >> b.from >> b.to >> b.x >> b.rating;
        result.branches.push_back(b);
    }
    std::istringstream(next_line(file)) >> keyword >> count;
    for (unsigned int i = 0 ; i < count ; ++i) {
        Branch b;
        std::istringstream(next_line(file)) >> b.name >> b.from >> b.to >> b.rating;
        result.dc_lines.push_back(b);
    }
    return result;
}

std::vector<double> read_values(std::istringstream& t_stream, unsigned int t_n) {
    std::vector<double> result(t_n);
    for (auto& x : result) { t_stream >> x; }
    return result;
}

Day read_day(const std::filesystem::path& t_path) {
    auto file = open(t_path);
    Day result;
    result.name = t_path.stem().string();
    std::string keyword; unsigned int count;
    std::istringstream(next_line(file)) >> keyword >> result.T;
    { std::istringstream ss(next_line(file)); ss >> keyword; result.demand = read_values(ss, result.T); }
    { std::istringstream ss(next_line(file)); ss >> keyword; result.reserves = read_values(ss, result.T); }
    std::istringstream(next_line(file)) >> keyword >> count;
    for (unsigned int i = 0 ; i < count ; ++i) {
        std::istringstream ss(next_line(file));
        Thermal g;
        unsigned int L, S;
        ss >> g.name >> g.bus >> g.must_run >> g.p_min >> g.p_max >> g.ramp_up >> g.ramp_down >> g.ramp_startup
           >> g.ramp_shutdown >> g.up_min >> g.down_min >> g.on_t0 >> g.p_t0 >> g.up_t0 >> g.down_t0 >> L;
        for (unsigned int l = 0 ; l < L ; ++l) { double mw, cost; ss >> mw >> cost; g.pieces.emplace_back(mw, cost); }
        ss >> S;
        for (unsigned int s = 0 ; s < S ; ++s) { int lag; double cost; ss >> lag >> cost; g.startup.emplace_back(lag, cost); }
        result.thermal.push_back(g);
    }
    std::istringstream(next_line(file)) >> keyword >> count;
    for (unsigned int i = 0 ; i < count ; ++i) {
        std::istringstream ss(next_line(file));
        Renewable w;
        ss >> w.name >> w.bus;
        w.p_min = read_values(ss, result.T);
        w.p_max = read_values(ss, result.T);
        result.renewable.push_back(w);
    }
    return result;
}

std::string id(const std::string& t_name, unsigned int t) { return t_name + "_" + std::to_string(t); }

std::tuple<Model, Robust::Description, Bilevel::Description>
build_model(Env& t_env, const Day& t_day, const Network& t_network, bool t_copper_plate) {

    const unsigned int T = t_day.T;
    Model model(t_env);
    Model uncertainty_set(t_env);
    Robust::Description robust_description(uncertainty_set);
    Bilevel::Description bilevel_description(t_env);

    const auto lower = [&](const auto& t_x) { bilevel_description.make_lower_level(t_x); return t_x; };

    // uncertain parameters: load buses only
    std::map<std::pair<std::string, unsigned int>, std::pair<Var, Var>> deviation;
    for (const auto& b : t_network.buses) {
        if (t_network.share.at(b) <= 0) { continue; }
        for (unsigned int t = 1 ; t <= T ; ++t) {
            deviation.emplace(std::make_pair(b, t), std::make_pair(
                    uncertainty_set.add_var(0, 1, Continuous, 0, "up_" + id(b, t)),
                    uncertainty_set.add_var(0, 1, Continuous, 0, "um_" + id(b, t))));
        }
    }

    // ---------- first stage: commitment ----------
    std::map<std::string, std::vector<Var>> u, v, w;
    std::map<std::string, std::vector<std::vector<Var>>> delta;   // [s][t]
    for (const auto& g : t_day.thermal) {
        auto& u_g = u[g.name]; auto& v_g = v[g.name]; auto& w_g = w[g.name]; auto& d_g = delta[g.name];
        for (unsigned int t = 1 ; t <= T ; ++t) {
            u_g.push_back(model.add_var(0, 1, Binary, g.pieces.front().second, "u_" + id(g.name, t)));
            v_g.push_back(model.add_var(0, 1, Binary, 0, "v_" + id(g.name, t)));
            w_g.push_back(model.add_var(0, 1, Binary, 0, "w_" + id(g.name, t)));
        }
        for (unsigned int s = 0 ; s < g.startup.size() ; ++s) {
            d_g.emplace_back();
            for (unsigned int t = 1 ; t <= T ; ++t) {
                d_g.back().push_back(model.add_var(0, 1, Binary, g.startup[s].second, "delta_" + g.name + "_" + std::to_string(s) + "_" + std::to_string(t)));
            }
        }
        const auto U = [&](unsigned int t) { return u_g[t - 1]; };
        const auto V = [&](unsigned int t) { return v_g[t - 1]; };
        const auto W = [&](unsigned int t) { return w_g[t - 1]; };

        if (g.on_t0 == 1 && g.up_min - g.up_t0 >= 1) {   // (4)
            LinExpr<Var> expr;
            const int n = std::min<int>(g.up_min - g.up_t0, (int) T);
            for (int t = 1 ; t <= n ; ++t) { expr += U(t); }
            model.add_ctr(expr == n, "uptime_t0_" + g.name);
        }
        if (g.on_t0 == 0 && g.down_min - g.down_t0 >= 1) {   // (5)
            LinExpr<Var> expr;
            const int n = std::min<int>(g.down_min - g.down_t0, (int) T);
            for (int t = 1 ; t <= n ; ++t) { expr += U(t); }
            model.add_ctr(expr == 0, "downtime_t0_" + g.name);
        }
        model.add_ctr(U(1) - V(1) + W(1) == g.on_t0, "logical_t0_" + g.name);   // (6)
        {   // (7)
            LinExpr<Var> expr;
            for (unsigned int s = 0 ; s + 1 < g.startup.size() ; ++s) {
                const int first = std::max(1, g.startup[s + 1].first - g.down_t0 + 1);
                const int last = std::min(g.startup[s + 1].first - 1, (int) T);
                for (int t = first ; t <= last ; ++t) { expr += d_g[s][t - 1]; }
            }
            if (!expr.empty()) { model.add_ctr(expr == 0, "startup_t0_" + g.name); }
        }
        {   // (10): on_t0 (P0 - Pmin) <= on_t0 (Pmax - Pmin) - max(Pmax - SD, 0) w(1)
            const double a = std::max(g.p_max - g.ramp_shutdown, 0.);
            const double constant = g.on_t0 * (g.p_max - g.p_min) - g.on_t0 * (g.p_t0 - g.p_min);
            if (a != 0) {
                model.add_ctr(a * W(1) <= constant, "shutdown_t0_" + g.name);
            } else if (constant < 0) {
                throw std::runtime_error("Infeasible initial condition for " + g.name);
            }
        }
        const int UT = std::min<int>(g.up_min, (int) T), DT = std::min<int>(g.down_min, (int) T);
        for (unsigned int t = 1 ; t <= T ; ++t) {
            if (g.must_run) { model.add_ctr(U(t) >= 1, "must_run_" + id(g.name, t)); }   // (11)
            if (t > 1) { model.add_ctr(U(t) - U(t - 1) - V(t) + W(t) == 0, "logical_" + id(g.name, t)); }   // (12)
            if ((int) t >= UT) {   // (13)
                LinExpr<Var> expr;
                for (int i = (int) t - UT + 1 ; i <= (int) t ; ++i) { expr += V(i); }
                model.add_ctr(expr - U(t) <= 0, "uptime_" + id(g.name, t));
            }
            if ((int) t >= DT) {   // (14)
                LinExpr<Var> expr;
                for (int i = (int) t - DT + 1 ; i <= (int) t ; ++i) { expr += W(i); }
                model.add_ctr(expr + U(t) <= 1, "downtime_" + id(g.name, t));
            }
            LinExpr<Var> categories;   // (16)
            for (unsigned int s = 0 ; s < g.startup.size() ; ++s) { categories += d_g[s][t - 1]; }
            model.add_ctr(V(t) - categories == 0, "startup_select_" + id(g.name, t));
        }
        for (unsigned int s = 0 ; s + 1 < g.startup.size() ; ++s) {   // (15)
            for (unsigned int t = 1 ; t <= T ; ++t) {
                if ((int) t < g.startup[s + 1].first) { continue; }
                LinExpr<Var> expr;
                for (int i = g.startup[s].first ; i < g.startup[s + 1].first ; ++i) { expr += W((int) t - i); }
                model.add_ctr(d_g[s][t - 1] - expr <= 0, "startup_allowed_" + g.name + "_" + std::to_string(s) + "_" + std::to_string(t));
            }
        }
    }

    // ---------- second stage: dispatch ----------
    std::map<std::string, LinExpr<Var>> injection_by_bus_t;   // key: bus_t
    std::vector<LinExpr<Var>> injection_t(T + 1), reserve_t(T + 1);
    const auto key = [](const std::string& b, unsigned int t) { return b + "#" + std::to_string(t); };

    for (const auto& g : t_day.thermal) {
        const auto& u_g = u[g.name]; const auto& v_g = v[g.name]; const auto& w_g = w[g.name];
        std::vector<Var> p, r;
        for (unsigned int t = 1 ; t <= T ; ++t) {
            p.push_back(lower(model.add_var(0, Inf, Continuous, 0, "p_" + id(g.name, t))));
            r.push_back(lower(model.add_var(0, Inf, Continuous, 0, "r_" + id(g.name, t))));
            const auto c = lower(model.add_var(-Inf, Inf, Continuous, 1, "c_" + id(g.name, t)));
            LinExpr<Var> power, cost, on;
            for (unsigned int l = 0 ; l < g.pieces.size() ; ++l) {
                const auto lambda = lower(model.add_var(0, 1, Continuous, 0, "lambda_" + g.name + "_" + std::to_string(l) + "_" + std::to_string(t)));
                power += (g.pieces[l].first - g.pieces[0].first) * lambda;
                cost += (g.pieces[l].second - g.pieces[0].second) * lambda;
                on += lambda;
            }
            lower(model.add_ctr(p.back() - power == 0, "power_select_" + id(g.name, t)));   // (21)
            lower(model.add_ctr(c - cost == 0, "cost_select_" + id(g.name, t)));          // (22)
            lower(model.add_ctr(on - u_g[t - 1] == 0, "on_select_" + id(g.name, t)));     // (23)
            // (17)
            lower(model.add_ctr(p.back() + r.back() - (g.p_max - g.p_min) * u_g[t - 1] + std::max(g.p_max - g.ramp_startup, 0.) * v_g[t - 1] <= 0,
                                "gen_limit1_" + id(g.name, t)));
            if (t < T) {   // (18)
                lower(model.add_ctr(p.back() + r.back() - (g.p_max - g.p_min) * u_g[t - 1] + std::max(g.p_max - g.ramp_shutdown, 0.) * w_g[t] <= 0,
                                    "gen_limit2_" + id(g.name, t)));
            }
            if (t > 1) {   // (19), (20)
                lower(model.add_ctr(p[t - 1] + r[t - 1] - p[t - 2] <= g.ramp_up, "ramp_up_" + id(g.name, t)));
                lower(model.add_ctr(p[t - 2] - p[t - 1] <= g.ramp_down, "ramp_down_" + id(g.name, t)));
            }
            const LinExpr<Var> output = p.back() + g.p_min * u_g[t - 1];
            injection_by_bus_t[key(g.bus, t)] += output;
            injection_t[t] += output;
            reserve_t[t] += r.back();
        }
        const double initial = g.on_t0 * (g.p_t0 - g.p_min);
        lower(model.add_ctr(p[0] + r[0] <= g.ramp_up + initial, "ramp_up_t0_" + g.name));   // (8)
        lower(model.add_ctr(-1. * p[0] <= g.ramp_down - initial, "ramp_down_t0_" + g.name));   // (9)
    }
    for (const auto& ren : t_day.renewable) {   // (24)
        for (unsigned int t = 1 ; t <= T ; ++t) {
            const auto pw = lower(model.add_var(ren.p_min[t - 1], ren.p_max[t - 1], Continuous, 0, "pw_" + id(ren.name, t)));
            injection_by_bus_t[key(ren.bus, t)] += pw;
            injection_t[t] += pw;
        }
    }
    for (unsigned int t = 1 ; t <= T ; ++t) {   // (3) with shortfall
        const auto shortfall = lower(model.add_var(0, Inf, Continuous, PENALTY, "reserve_shortfall_" + std::to_string(t)));
        lower(model.add_ctr(reserve_t[t] + shortfall >= t_day.reserves[t - 1], "reserves_" + std::to_string(t)));
    }

    const auto load_deviation = [&](const std::string& b, unsigned int t) {
        LinExpr<Var> result;
        const auto it = deviation.find({ b, t });
        if (it == deviation.end()) { return result; }
        const double dhat = .1 * t_day.demand[t - 1] * t_network.share.at(b);
        result += dhat * it->second.first;
        result += -dhat * it->second.second;
        return result;
    };

    if (t_copper_plate) {
        for (unsigned int t = 1 ; t <= T ; ++t) {   // (2) with shedding and over-generation
            const auto shed = lower(model.add_var(0, Inf, Continuous, PENALTY, "shed_" + std::to_string(t)));
            const auto over = lower(model.add_var(0, Inf, Continuous, PENALTY, "over_" + std::to_string(t)));
            const auto balance = lower(model.add_ctr(injection_t[t] + shed - over == t_day.demand[t - 1], "balance_" + std::to_string(t)));
            LinExpr<Var> total;
            for (const auto& b : t_network.buses) { total += load_deviation(b, t); }
            robust_description.set_uncertain_rhs(balance, total);
        }
    } else {
        for (unsigned int t = 1 ; t <= T ; ++t) {
            std::map<std::string, LinExpr<Var>> net = {};
            for (const auto& b : t_network.buses) { net[b] = injection_by_bus_t[key(b, t)]; }
            std::map<std::string, Var> theta;
            for (const auto& b : t_network.buses) {
                const double bound = b == t_network.reference ? 0. : Inf;
                theta.emplace(b, lower(model.add_var(-bound, bound, Continuous, 0, "theta_" + id(b, t))));
            }
            for (const auto& br : t_network.branches) {
                const auto flow = lower(model.add_var(-Inf, Inf, Continuous, 0, "flow_" + id(br.name, t)));
                const auto overload = lower(model.add_var(0, Inf, Continuous, PENALTY, "overload_" + id(br.name, t)));
                // flow = BASE_MVA (theta_from - theta_to) / x
                lower(model.add_ctr(br.x * flow - BASE_MVA * theta.at(br.from) + BASE_MVA * theta.at(br.to) == 0, "dc_flow_" + id(br.name, t)));
                lower(model.add_ctr(flow - overload <= br.rating, "limit_up_" + id(br.name, t)));
                lower(model.add_ctr(flow + overload >= -br.rating, "limit_down_" + id(br.name, t)));
                net[br.from] += -1. * flow;
                net[br.to] += flow;
            }
            for (const auto& dc : t_network.dc_lines) {
                const auto flow = lower(model.add_var(-dc.rating, dc.rating, Continuous, 0, "dc_line_" + id(dc.name, t)));
                net[dc.from] += -1. * flow;
                net[dc.to] += flow;
            }
            for (const auto& b : t_network.buses) {
                const auto shed = lower(model.add_var(0, Inf, Continuous, PENALTY, "shed_" + id(b, t)));
                const auto over = lower(model.add_var(0, Inf, Continuous, PENALTY, "over_" + id(b, t)));
                const double dbar = t_day.demand[t - 1] * t_network.share.at(b);
                const auto balance = lower(model.add_ctr(net[b] + shed - over == dbar, "balance_" + id(b, t)));
                const auto dev = load_deviation(b, t);
                if (!dev.empty()) { robust_description.set_uncertain_rhs(balance, dev); }
            }
        }
    }

    return { std::move(model), std::move(robust_description), std::move(bilevel_description) };
}

// Per period t: sum_b (up_bt + um_bt) <= budget, up, um in [0, 1]
Model build_uncertainty_set(Env& t_env, const Network& t_network, unsigned int T, double t_budget) {
    Model result(t_env);
    for (unsigned int t = 1 ; t <= T ; ++t) {
        LinExpr<Var> total;
        for (const auto& b : t_network.buses) {
            if (t_network.share.at(b) <= 0) { continue; }
            total += result.add_var(0, 1, Continuous, 0, "up_" + id(b, t));
            total += result.add_var(0, 1, Continuous, 0, "um_" + id(b, t));
        }
        result.add_ctr(total <= t_budget, "budget_" + std::to_string(t));
    }
    return result;
}

int main(int t_argc, const char** t_argv) {

    if (t_argc != 3) {
        std::cerr << "Usage: " << t_argv[0] << " <src_folder> <destination_folder>\n";
        return 1;
    }

#ifdef COPPER_PLATE
    constexpr bool copper_plate = true;
#else
    constexpr bool copper_plate = false;
#endif

    const std::filesystem::path src_folder = t_argv[1];
    const std::filesystem::path destination_folder = t_argv[2];
    const auto network = read_network(src_folder / "network.txt");

    unsigned int n_loads = 0;
    for (const auto& b : network.buses) { n_loads += network.share.at(b) > 0; }

    std::set<std::filesystem::path> files;
    for (const auto& entry : std::filesystem::directory_iterator(src_folder)) {
        const auto name = entry.path().filename().string();
        if (entry.path().extension() == ".txt" && name != "network.txt") { files.insert(entry.path()); }
    }

    for (const auto& file : files) {
        Env env;
        const auto day = read_day(file);
        const auto folder = destination_folder / ("rts_gmlc_" + day.name);
        to_files(build_model(env, day, network, copper_plate), folder / "models" / (copper_plate ? "copper_plate" : "dc_network"));
        // Delta = k sqrt(N_d), k in {0.5, 1, ..., 3} (Table II of the paper), rounded to 4 decimals
        for (const double k : { .5, 1., 1.5, 2., 2.5, 3. }) {
            const double budget = std::round(1e4 * k * std::sqrt((double) n_loads)) / 1e4;
            idol_instances::write_mps(build_uncertainty_set(env, network, day.T, budget), folder / "uncertainty_sets",
                                      "nodal_budgeted-" + idol_instances::format_number(budget));
        }
        std::cout << day.name << std::endl;
    }

    return 0;
}
