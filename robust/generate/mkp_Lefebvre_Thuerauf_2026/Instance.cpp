//
// Created by henri on 06.10.25.
//

#include "Instance.h"

#include <fstream>
#include <random>

Instance::Instance(unsigned int t_n_items, unsigned int t_n_knapsacks)
    : m_nominal_weights(t_n_items),
      m_weight_max_deviations(t_n_items),
      m_knapsack_capacities(t_n_knapsacks),
      m_profits{std::vector<double>(t_n_items), std::vector<double>(t_n_items)} {

}

Instance Instance::generate_instance_Lefebvre_et_al_2025(unsigned int t_n_items, unsigned int t_n_knapsacks, double t_alpha, double t_H) {

    Instance result(t_n_items, t_n_knapsacks);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> profit_dist(1, 1000);
    std::uniform_int_distribution<int> nominal_weight_dist(1, 1000);
    std::uniform_real_distribution<double> weight_max_deviation_dist(0, t_H);

    double sum_weights = .0;
    for (unsigned int j = 0 ; j < t_n_items ; ++j) {
        result.m_nominal_weights[j] = nominal_weight_dist(gen);
        result.m_weight_max_deviations[j] = std::round(result.m_nominal_weights[j] * weight_max_deviation_dist(gen));
        result.m_profits[0][j] = profit_dist(gen);
        result.m_profits[1][j] = profit_dist(gen);

        sum_weights += result.m_nominal_weights[j];
    }

    for (unsigned int k = 0 ; k < t_n_knapsacks ; ++k) {
        result.m_knapsack_capacities[k] = std::round((sum_weights / t_n_knapsacks) * t_alpha);
    }

    return result;

}

std::ostream& operator<<(std::ostream& t_os, const Instance& t_instance) {

    const unsigned int n_items = t_instance.n_items();
    const unsigned int n_knapsacks = t_instance.n_knapsacks();

    t_os << n_items << '\t' << n_knapsacks << "\n";

    for (unsigned int j = 0 ; j < n_items ; ++j) {
        t_os << t_instance.nominal_weight(j) << '\t';
        t_os << t_instance.weight_max_deviation(j) << '\t';
        t_os << t_instance.upper_level_profit(j) << '\t';
        t_os << t_instance.lower_level_profit(j) << "\n";
    }

    for (unsigned int k = 0 ; k < n_knapsacks ; ++k) {
        t_os << t_instance.capacity(k) << '\t';
    }
    t_os << "\n";

    return t_os;

}

Instance Instance::read_instance_Lefebvre_et_al_2025(const std::string& t_path_to_instance) {

    std::ifstream file(t_path_to_instance);

    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + t_path_to_instance);
    }

    unsigned int n_items, n_knapsacks;
    file >> n_items >> n_knapsacks;

    Instance result(n_items, n_knapsacks);

    for (unsigned int j = 0 ; j < n_items ; ++j) {
        double nominal_weight, weight_max_deviation, upper_level_profit, lower_level_profit;
        file >> nominal_weight >> weight_max_deviation >> upper_level_profit >> lower_level_profit;
        result.m_nominal_weights[j] = nominal_weight;
        result.m_weight_max_deviations[j] = weight_max_deviation;
        result.m_profits[0][j] = upper_level_profit;
        result.m_profits[1][j] = lower_level_profit;
    }

    for (unsigned int k = 0 ; k < n_knapsacks ; ++k) {
        double knapsack_capacity;
        file >> knapsack_capacity;
        result.m_knapsack_capacities[k] = knapsack_capacity;
    }

    file.close();

    return result;

}
