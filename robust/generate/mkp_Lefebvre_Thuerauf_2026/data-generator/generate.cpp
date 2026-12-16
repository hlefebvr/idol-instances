//
// Created by henri on 06.10.25.
//
#include <fstream>
#include <iostream>
#include "../Instance.h"

int main(int t_argc, char** t_argv) {

    if (t_argc != 2) {
        throw std::runtime_error("Expected arguments: destination folder.");
    }

    const std::string destination_folder = t_argv[1];

    for (unsigned int n_items : { 6, 8, 10, 12, 14 }) {

        for (unsigned int n_knapsacks : { 2, 3, 4 }) {

            for (double alpha : { .25, .5, .75 }) {

                for (double H : { .2, .5 }) {

                    for (unsigned int k = 0 ; k < 5 ; ++k) {

                        const auto instance = Instance::generate_instance_Lefebvre_et_al_2025(n_items, n_knapsacks, alpha, H);
                        const auto filename = "instance_" + std::to_string(n_items) + "_" + std::to_string(n_knapsacks) + "_" + std::to_string(static_cast<int>(alpha * 100)) + "_" + std::to_string(static_cast<int>(H * 100)) + "__" + std::to_string(k) + ".txt";

                        std::ofstream file(destination_folder + '/' + filename);
                        if (!file) {
                            throw std::runtime_error("Could not open file for writing.");
                        }
                        file << instance;
                        file.close();

                    }

                }

            }

        }

    }

    return 0;
}
