//
// Created by henri on 30.04.25.
//
#include <iostream>
#include <sstream>
#include <random>
#include <cassert>
#include <fstream>
#include "idol/mixed-integer/problems/facility-location-problem/FLP_Instance.h"
#include "idol/mixed-integer/modeling/expressions/operations/operators_utils.h"
#include "idol/general/utils/exceptions/Exception.h"

using namespace idol;

std::vector<double> get_objective_vector(const Problems::FLP::Instance& instance) {

    const auto n_facilities = instance.n_facilities();
    const auto n_customers = instance.n_customers();

    std::vector<double> result;
    result.reserve(n_facilities * n_customers + n_customers);

    for (unsigned int i : Range(n_facilities)) {
        for (unsigned int j : Range(n_customers)) {
            result.emplace_back(instance.per_unit_transportation_cost(i, j));
        }
    }

    for (unsigned int j : Range(n_customers)) {
        result.emplace_back(instance.per_unit_penalty(j));
    }

    return result;
}

double get_norm(const std::vector<double>& t_vector) {

    double norm = 0.;
    for (double x_i : t_vector) {
        norm += x_i * x_i;
    }

    return std::sqrt(norm);
}

void normalize(std::vector<double>& t_vector) {

    double norm = get_norm(t_vector);
    for (double& x_i : t_vector) {
        x_i /= norm;
    }
}

std::vector<double> get_random_vector(unsigned int t_size, double t_min = 0., double t_max = 1.) {

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<double> dis(t_min, t_max);

    std::vector<double> random_vector;
    random_vector.reserve(t_size);
    for (unsigned int i = 0; i < t_size; ++i) {
        random_vector.emplace_back(dis(gen));
    }

    return random_vector;
}

double get_dot_product(const std::vector<double>& t_vector1, const std::vector<double>& t_vector2) {

    assert(t_vector1.size() == t_vector2.size());

    double result = 0.;
    for (unsigned int i = 0, n = t_vector1.size() ; i < n ; ++i) {
        result += t_vector1[i] * t_vector2[i];
    }

    return result;
}

std::vector<double> get_projection(const std::vector<double>& t_vector_to_project, const std::vector<double>& t_direction) {

    // Project r onto v1
    double dot_product = get_dot_product(t_vector_to_project, t_direction);

    const unsigned int n = t_vector_to_project.size();
    assert(n == t_direction.size());

    // Subtract projection: result = r - (dot_product * v1)
    std::vector<double> result;
    result.reserve(n);
    for (unsigned int i = 0 ; i < n ; ++i) {
        result.emplace_back(t_vector_to_project[i] - dot_product * t_direction[i]);
    }

    return result;
}

std::vector<double> generate_vector_with_angle(const std::vector<double>& t_vector, double t_angle_in_degree) {

    const unsigned int n = t_vector.size();

    const double angle_in_radian = t_angle_in_degree * M_PI / 180.;

    auto copy = t_vector;
    normalize(copy);

    auto random_vector = get_random_vector(copy.size());
    auto projection = get_projection(random_vector, copy);
    normalize(projection);

    std::vector<double> result;
    result.reserve(n);
    for (unsigned int i = 0 ; i < n ; ++i) {
        result.emplace_back(std::cos(angle_in_radian) * copy[i] + std::sin(angle_in_radian) * projection[i]);
    }

    normalize(result);

    const double norm = get_norm(t_vector);
    for (auto& x_i : result) {
        x_i *= norm;
    }

    return result;
}

double get_angle_in_degree(const std::vector<double>& t_vector1, const std::vector<double>& t_vector2) {
    assert(t_vector1.size() == t_vector2.size());

    const double dot_product = get_dot_product(t_vector1, t_vector2);
    const double norm1 = std::sqrt(get_dot_product(t_vector1, t_vector1));
    const double norm2 = std::sqrt(get_dot_product(t_vector2, t_vector2));

    const double angle_in_radian = std::acos(dot_product / (norm1 * norm2));
    const double angle_in_degree = angle_in_radian * 180. / M_PI;

    return angle_in_degree;
}

std::vector<double> generate_vector(const std::vector<double>& t_src_vector) {
    auto result = get_random_vector(t_src_vector.size());
    normalize(result);
    const double norm = get_norm(t_src_vector);
    for (auto& x_i : result) {
        x_i *= norm;
    }
    return result;
}
std::vector<double> generate_vector_by_noise(const std::vector<double>& t_vector, double t_sigma) {
    std::random_device rd;
    std::mt19937 gen(rd());

    std::normal_distribution<double> dist(1.0, t_sigma);

    std::vector<double> result;
    result.reserve(t_vector.size());

    for (double x : t_vector) {
        double noise = dist(gen);
        double noisy_value = std::abs(x * noise);
        result.push_back(noisy_value);
    }

    return result;
}
void write_to_file(const Problems::FLP::Instance& t_instance,
                   const std::string& t_filename,
                   const std::vector<double>& t_vector) {


    std::ofstream file(t_filename);

    if (!file.is_open()) {
        throw Exception("Could not open destination file " + t_filename);
    }

    file << t_instance.n_facilities() << "\t" << t_instance.n_customers() << std::endl;
    for (double x : t_vector) {
        file << std::round(x * 1e3) / 1e3 << std::endl;
    }

    file.close();

}

int main(int t_argc, const char** t_argv) {

    if (t_argc != 4) {
        std::stringstream help;
        help << "Usage: " << t_argv[0] << "<destination-folder> <filename> <d>\n";
        throw std::runtime_error(help.str());
    }

    const std::string destination_folder = t_argv[1];
    const std::string filename = t_argv[2];
    const auto basename = filename.substr(filename.find_last_of('/') + 1);
    const double d = std::stod(t_argv[3]);
    const unsigned int n_instances = 4;

    const auto instance = Problems::FLP::read_instance_2021_Cheng_et_al(filename, d, false, false);

    const auto objective_vector = get_objective_vector(instance);

    for (double alpha : { .3, .5 }) {

        for (unsigned int k = 1; k < n_instances + 1; ++k) {

            auto new_vector = k == 0 ? objective_vector : generate_vector_by_noise(objective_vector, alpha);

            const auto dest_file = std::string(destination_folder)
                    .append("/")
                    .append(basename)
                    .append("_")
                    .append(std::to_string((int) std::round(d * 100)))
                    .append("_")
                    .append(std::to_string((int) std::round(alpha * 100)))
                    .append("_")
                    .append(std::to_string(k))
                    .append(".txt");

            const double actual_angle = std::round(get_angle_in_degree(objective_vector, new_vector));

            const unsigned int n_facilities = instance.n_facilities(), n_customers = instance.n_customers();
            unsigned int g = 0;

            std::vector<std::vector<double>> distances(n_facilities, std::vector<double>(n_customers));
            std::vector<double> penalties(n_customers);

            for (unsigned int i = 0; i < n_facilities; ++i) {
                for (unsigned int j = 0; j < n_customers; ++j) {
                    distances[i][j] = new_vector[g];
                    ++g;
                }
            }

            for (unsigned int j = 0; j < n_customers; ++j) {
                penalties[j] = new_vector[g];
                ++g;
            }

            bool skip = false;

            for (double val : new_vector) {
                if (val <= 1e-3) {
                    std::cout << "Non-negativity" << std::endl;
                    skip = true;
                }
            }

            for (unsigned int i = 0; i < n_facilities; ++i) {
                for (unsigned int i_tilde = 0; i_tilde < n_facilities; ++i_tilde) {
                    if (i == i_tilde) {
                        continue;
                    }
                    for (unsigned int j = 0; j < n_customers; ++j) {
                        if (std::abs(distances[i][j] - distances[i_tilde][j]) < 1e-3) {
                            std::cout << "Distances" << std::endl;
                            skip = true;
                        }
                    }
                }
            }

            for (unsigned int i = 0; i < n_facilities; ++i) {
                for (unsigned int j = 0; j < n_customers; ++j) {
                    if (std::abs(distances[i][j] - penalties[j]) < 1e-3) {
                        skip = true;
                        std::cout << "Penalties" << std::endl;
                    }
                }
            }

            if (skip) {
                std::cout << "Regenerating " << dest_file << std::endl;
                --k;
                continue;
            }

            write_to_file(instance, dest_file, new_vector);

        }

    }

    return 0;
}
