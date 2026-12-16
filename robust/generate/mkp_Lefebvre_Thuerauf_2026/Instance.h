//
// Created by henri on 06.10.25.
//

#ifndef IDOL_ROBUST_INSTANCE_H
#define IDOL_ROBUST_INSTANCE_H

#include <vector>
#include <array>
#include <ostream>

class Instance {
    std::vector<double> m_nominal_weights;
    std::vector<double> m_weight_max_deviations;
    std::vector<double> m_knapsack_capacities;
    std::array<std::vector<double>, 2> m_profits;
public:
    Instance(unsigned int t_n_items,unsigned int t_n_knapsacks);

    [[nodiscard]] unsigned int n_items() const { return m_nominal_weights.size(); }

    [[nodiscard]] unsigned int n_knapsacks() const { return m_knapsack_capacities.size(); }

    [[nodiscard]] double nominal_weight(unsigned int t_item) const { return m_nominal_weights[t_item]; }

    [[nodiscard]] double weight_max_deviation(unsigned int t_item) const { return m_weight_max_deviations[t_item]; }

    [[nodiscard]] double capacity(unsigned int t_knapsack) const { return m_knapsack_capacities[t_knapsack]; }

    [[nodiscard]] double upper_level_profit(unsigned int t_item) const { return m_profits[0][t_item]; }

    [[nodiscard]] double lower_level_profit(unsigned int t_item) const { return m_profits[1][t_item]; }

    static Instance generate_instance_Lefebvre_et_al_2025(unsigned int t_n_items, unsigned int t_n_knapsacks, double t_alpha, double t_H);

    static Instance read_instance_Lefebvre_et_al_2025(const std::string& t_path_to_instance);
};

std::ostream& operator<<(std::ostream& t_os, const Instance& t_instance);

#endif //IDOL_ROBUST_INSTANCE_H