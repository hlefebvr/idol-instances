//
// Created by henri on 29.08.25.
//
#include <assert.h>
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <cmath>
#include <random>
#include "idol/mixed-integer/problems/helpers/distances.h"
#include "idol/general/utils/Vector.h"
#include "idol/general/numericals.h"

void generate_instance(const std::string& t_path_to_data_set,
                       const std::string& t_destination_folder,
                       unsigned int t_n_facilities,
                       unsigned int t_n_customers) {

    std::ifstream file(t_path_to_data_set);
    if (!file) {
        throw std::runtime_error("Could not open source file: " + t_path_to_data_set);
    }

    assert(t_n_facilities + t_n_customers <= 49);

    // READ INSTANCE FILE WITH 49 SITES
    std::vector<double> src_longitude(49),
                        src_latitude(49),
                        src_population(49),
                        src_demand(49),
                        src_fixed_cost(49);
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::istringstream iss(line);
        int id;
        iss >> id;
        id--;
        iss >> src_longitude[id] >> src_latitude[id] >> src_population[id] >> src_demand[id] >> src_fixed_cost[id];
    }
    file.close();

    // WRITE INSTANCE FILE
    const auto filename = std::string("Cap_F") + std::to_string(t_n_facilities) + "_C" + std::to_string(t_n_customers) + ".txt";

    std::ofstream dest_file(t_destination_folder + '/' + filename);
    if (!dest_file) {
        throw std::runtime_error("Could not open destination file: " + t_destination_folder + '/' + filename);
    }

    dest_file << "FacNum\t" << t_n_facilities << "\tCustNum\t" << t_n_customers << '\n';
    for (unsigned int k = 0, n = t_n_facilities + t_n_customers ; k < n ; ++k) {
        dest_file << k << '\t'
                  << src_longitude[k] << '\t'
                  << src_latitude[k] << '\t'
                  << (int) src_population[k] << '\t'
                  << src_fixed_cost[k] << '\t'
                  << 1e10 << '\n'
                  ;
    }
    file.close();

}

int main(int t_argc, const char** t_argv) {

    if (t_argc != 3) {
        throw std::invalid_argument(
                "Usage: " + std::string(t_argv[0]) + " "
                    + "<path to data set> "
                    + "<path to destination folder>"
                    + "."
            );
    }

    const std::string path_to_data_set = t_argv[1];
    const std::string destination_folder = t_argv[2];

    for (unsigned int n_facilities = 10 ; n_facilities <= 15 ; n_facilities += 2 ) {
        for (unsigned int n_customers = n_facilities ; n_customers <= 30 ; n_customers += 2) {
            generate_instance(path_to_data_set, destination_folder, n_facilities, n_customers);
        }
    }

    return 0;
}
