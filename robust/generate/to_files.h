//
// Created by Henri on 22/05/2026.
//
// Helpers shared by all generators to write a robust instance in idol's file format.
//
// A model folder contains:
//   - model.mps        the deterministic model (free MPS, full precision)
//   - stages.aux       the second-stage (or follower) variables and constraints, with the
//                      follower objective (two-stage: all zeros; wait-and-see: non-zero)
//                      — omitted for static robust problems
//   - uncertainty.par  where the uncertain parameters enter the model (@RHS, @OBJ, @MAT)
//
// An uncertainty_sets folder contains one file per uncertainty set:
//   - budgeted-<Gamma>.mps        generic budgeted sets   { u : sum u <= Gamma, u in [0,1] }
//   - box-l<lb>-u<ub>.mps         generic box sets        { u : lb <= u <= ub }
//   - <descriptive_name>.lp       instance-specific sets (human-readable LP format)
//
// Everything written here is deterministic (same input, same bytes) and uses relative paths.
//

#ifndef IDOL_INSTANCES_TO_FILES_H
#define IDOL_INSTANCES_TO_FILES_H

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <set>
#include <sstream>
#include <vector>

#include "idol/modeling.h"
#include "idol/bilevel/modeling/Description.h"
#include "idol/bilevel/modeling/write_to_file.h"
#include "idol/robust/modeling/Description.h"
#include "idol/robust/modeling/read_from_file.h"

namespace idol_instances {

    // Number of significant digits used for every number we write ourselves.
    constexpr int precision = 15;

    inline std::string format_number(double t_value) {
        std::ostringstream ss;
        ss << std::setprecision(precision) << t_value;
        return ss.str();
    }

    // Free MPS writer. It follows idol's MpsWriter (same layout, same order of rows and columns) but
    //   - writes every number with `precision` significant digits (idol uses the stream default, 6),
    //   - writes FR / MI bounds for free variables and variables without lower bound (idol omits
    //     them, which makes readers fall back to the MPS default lower bound 0).
    // The NAME field is the plain stem (e.g. "model").
    inline void write_mps(const idol::Model& t_model, const std::filesystem::path& t_folder, const std::string& t_stem) {
        std::filesystem::create_directories(t_folder);
        std::ofstream file(t_folder / (t_stem + ".mps"));
        if (!file) {
            throw std::runtime_error("Could not create " + (t_folder / (t_stem + ".mps")).string());
        }
        const auto num = [](double t_value) { return format_number(t_value); };

        file << std::left;
        file << "NAME " << t_stem << "\n";
        file << "ROWS\n";
        file << " N  OBJ\n";
        for (const auto& ctr : t_model.ctrs()) {
            switch (t_model.get_ctr_type(ctr)) {
                case idol::LessOrEqual: file << " L  "; break;
                case idol::GreaterOrEqual: file << " G  "; break;
                case idol::Equal: file << " E  "; break;
                default: throw std::runtime_error("Unexpected constraint type.");
            }
            file << ctr.name() << '\n';
        }

        file << "COLUMNS\n";
        const auto add_entry = [&](const std::string& t_var_name, const std::string& t_ctr_name, double t_value) {
            file << "    " << std::setw(10) << t_var_name << ' ' << std::setw(10) << t_ctr_name << ' ' << num(t_value) << '\n';
        };
        const auto add_column = [&](const idol::Var& t_var) {
            add_entry(t_var.name(), "OBJ", t_model.get_var_obj(t_var));
            for (const auto& [ctr, constant] : t_model.get_var_column(t_var)) {
                add_entry(t_var.name(), ctr.name(), constant);
            }
        };
        const double obj_constant = t_model.get_obj_expr().affine().constant();
        const bool has_obj_constant = !idol::is_zero(obj_constant, idol::Tolerance::Sparsity);
        if (has_obj_constant) {
            add_entry("__constant", "OBJ", 1);
        }
        for (const auto& var : t_model.vars()) {
            if (t_model.get_var_type(var) == idol::Continuous) { add_column(var); }
        }
        bool has_integers = false;
        for (const auto& var : t_model.vars()) {
            if (t_model.get_var_type(var) == idol::Continuous) { continue; }
            if (!has_integers) { file << "    MARKER    'MARKER'                 'INTORG'\n"; has_integers = true; }
            add_column(var);
        }
        if (has_integers) {
            file << "    MARKER    'MARKER'                 'INTEND'\n";
        }

        file << "RHS\n";
        for (const auto& ctr : t_model.ctrs()) {
            file << "    RHS       " << std::setw(10) << ctr.name() << ' ' << num(t_model.get_ctr_rhs(ctr)) << '\n';
        }

        file << "BOUNDS\n";
        if (has_obj_constant) {
            file << " FX BND       " << std::setw(10) << "__constant" << ' ' << num(obj_constant) << '\n';
        }
        for (const auto& var : t_model.vars()) {
            const double lb = t_model.get_var_lb(var);
            const double ub = t_model.get_var_ub(var);
            const bool is_continuous = t_model.get_var_type(var) == idol::Continuous;
            if (idol::is_neg_inf(lb) && idol::is_pos_inf(ub)) {
                file << " FR BND       " << std::setw(10) << var.name() << '\n';
                continue;
            }
            if (idol::is_neg_inf(lb)) {
                file << " MI BND       " << std::setw(10) << var.name() << '\n';
            } else {
                file << " L" << (is_continuous ? 'O' : 'I') << " BND       " << std::setw(10) << var.name() << ' ' << num(lb) << '\n';
            }
            if (!idol::is_pos_inf(ub)) {
                file << " U" << (is_continuous ? 'P' : 'I') << " BND       " << std::setw(10) << var.name() << ' ' << num(ub) << '\n';
            }
        }
        file << "ENDATA\n";
    }

    inline void write_par(const idol::Robust::Description& t_description, const std::filesystem::path& t_file) {

        std::vector<std::string> rhs, obj, mat;

        for (const auto& [ctr, expr] : t_description.uncertain_rhs()) {
            for (const auto& [unc, val] : expr) {
                rhs.emplace_back(ctr.name() + '\t' + unc.name() + '\t' + format_number(val));
            }
        }

        for (const auto& [var, expr] : t_description.uncertain_obj()) {
            for (const auto& [unc, val] : expr) {
                obj.emplace_back(var.name() + '\t' + unc.name() + '\t' + format_number(val));
            }
        }

        for (const auto& [ctr, row] : t_description.uncertain_mat_coeffs()) {
            for (const auto& [var, expr] : row) {
                for (const auto& [unc, val] : expr) {
                    mat.emplace_back(ctr.name() + '\t' + var.name() + '\t' + unc.name() + '\t' + format_number(val));
                }
            }
        }

        std::sort(rhs.begin(), rhs.end());
        std::sort(obj.begin(), obj.end());
        std::sort(mat.begin(), mat.end());

        std::ofstream out(t_file);
        if (!out.is_open()) {
            throw idol::Exception("Could not open " + t_file.string());
        }
        out << "@RHS\n";
        for (const auto& line : rhs) { out << line << '\n'; }
        out << "@OBJ\n";
        for (const auto& line : obj) { out << line << '\n'; }
        out << "@MAT\n";
        for (const auto& line : mat) { out << line << '\n'; }
    }

    // Same format as idol::Bilevel::write_to_file (MibS/BOBILib .aux), with relative
    // @NAME/@MPS fields and full-precision follower objective coefficients.
    inline void write_aux(const idol::Model& t_model,
                          const idol::Bilevel::Description& t_description,
                          const std::filesystem::path& t_file,
                          const std::string& t_mps_stem) {

        std::vector<idol::Var> vars;
        for (const auto& var : t_model.vars()) {
            if (t_description.is_lower(var)) { vars.emplace_back(var); }
        }

        std::vector<idol::Ctr> ctrs;
        for (const auto& ctr : t_model.ctrs()) {
            if (t_description.is_lower(ctr)) { ctrs.emplace_back(ctr); }
        }

        const auto& follower_obj = t_description.lower_level_obj().affine().linear();

        std::ofstream out(t_file);
        if (!out.is_open()) {
            throw idol::Exception("Could not open " + t_file.string());
        }
        out << "@NUMVARS\n" << vars.size() << '\n';
        out << "@NUMCONSTRS\n" << ctrs.size() << '\n';
        out << "@VARSBEGIN\n";
        for (const auto& var : vars) {
            out << var.name() << '\t' << format_number(follower_obj.get(var)) << '\n';
        }
        out << "@VARSEND\n";
        out << "@CONSTRSBEGIN\n";
        for (const auto& ctr : ctrs) {
            out << ctr.name() << '\n';
        }
        out << "@CONSTRSEND\n";
        out << "@NAME\n" << t_mps_stem << '\n';
        out << "@MPS\n" << t_mps_stem << ".mps\n";
    }

    // Writes a linear model in CPLEX LP format (readable by GLPK, hence by idol).
    // Used for instance-specific uncertainty sets so that they can be read by humans.
    inline void write_lp(const idol::Model& t_model, const std::filesystem::path& t_file) {

        std::filesystem::create_directories(std::filesystem::absolute(t_file).parent_path());

        std::ofstream out(t_file);
        if (!out.is_open()) {
            throw idol::Exception("Could not open " + t_file.string());
        }

        const auto write_terms = [&](const auto& t_expr) {
            unsigned int n_terms = 0;
            for (const auto& [var, coeff] : t_expr) {
                if (n_terms > 0 && n_terms % 8 == 0) { out << "\n   "; }
                out << (coeff < 0 ? " - " : " + ") << format_number(std::abs(coeff)) << ' ' << var.name();
                ++n_terms;
            }
            return n_terms;
        };

        out << "Minimize\n"; // idol models are always minimization problems
        out << " obj:";
        if (write_terms(t_model.get_obj_expr().affine().linear()) == 0 && t_model.vars().size() > 0) {
            out << " 0 " << (*t_model.vars().begin()).name();
        }
        out << '\n';

        out << "Subject To\n";
        for (const auto& ctr : t_model.ctrs()) {
            out << ' ' << ctr.name() << ':';
            write_terms(t_model.get_ctr_row(ctr));
            switch (t_model.get_ctr_type(ctr)) {
                case idol::LessOrEqual: out << " <= "; break;
                case idol::GreaterOrEqual: out << " >= "; break;
                case idol::Equal: out << " = "; break;
                default: throw idol::Exception("Unexpected constraint type.");
            }
            out << format_number(t_model.get_ctr_rhs(ctr)) << '\n';
        }

        out << "Bounds\n";
        for (const auto& var : t_model.vars()) {
            const double lb = t_model.get_var_lb(var);
            const double ub = t_model.get_var_ub(var);
            const bool has_lb = !idol::is_neg_inf(lb), has_ub = !idol::is_pos_inf(ub);
            if (!has_lb && !has_ub) {
                out << ' ' << var.name() << " free\n";
            } else if (has_lb && has_ub) {
                out << ' ' << format_number(lb) << " <= " << var.name() << " <= " << format_number(ub) << '\n';
            } else if (has_lb) {
                out << ' ' << var.name() << " >= " << format_number(lb) << '\n';
            } else {
                out << " -inf <= " << var.name() << " <= " << format_number(ub) << '\n';
            }
        }

        bool has_integers = false;
        for (const auto& var : t_model.vars()) {
            if (t_model.get_var_type(var) != idol::Continuous) {
                if (!has_integers) { out << "Generals\n"; has_integers = true; }
                out << ' ' << var.name() << '\n';
            }
        }

        out << "End\n";
    }

    // Two-stage robust or robust bilevel (wait-and-see) model.
    inline void write_model(const idol::Model& t_model,
                            const idol::Robust::Description& t_robust_description,
                            const idol::Bilevel::Description& t_bilevel_description,
                            const std::filesystem::path& t_folder) {
        write_mps(t_model, t_folder, "model");
        write_aux(t_model, t_bilevel_description, t_folder / "stages.aux", "model");
        write_par(t_robust_description, t_folder / "uncertainty.par");
    }

    // Static robust model (no second stage, hence no .aux file).
    inline void write_model(const idol::Model& t_model,
                            const idol::Robust::Description& t_robust_description,
                            const std::filesystem::path& t_folder) {
        write_mps(t_model, t_folder, "model");
        write_par(t_robust_description, t_folder / "uncertainty.par");
    }

}

inline void to_files(const std::tuple<idol::Model, idol::Robust::Description, idol::Bilevel::Description>& t_model, const std::filesystem::path& t_folder) {
    const auto& [model, robust_description, bilevel_description] = t_model;
    idol_instances::write_model(model, robust_description, bilevel_description, t_folder);
}

template<unsigned int Size>
inline idol::Model
build_budgeted_uncertainty_set(idol::Env& t_env, const idol::Dim<Size>& t_dims, double t_budget, idol::VarType t_type) {

    idol::Model model(t_env);

    const auto& u = model.add_vars(t_dims, 0, 1, t_type, 0, "u");
    const auto& all_us = idol::flatten<idol::Var, Size>(u);
    model.add_ctr(idol_Sum(u_i, all_us, u_i) <= t_budget, "budget");

    return std::move(model);
}

template<unsigned int Size>
inline idol::Model
build_box_uncertainty_set(idol::Env& t_env, const idol::Dim<Size>& t_dims, double t_lb, double t_ub, idol::VarType t_type) {

    idol::Model model(t_env);

    const auto& u = model.add_vars(t_dims, t_lb, t_ub, t_type, 0, "u");

    return std::move(model);
}

// Writes budgeted-<Gamma>.mps for every distinct Gamma.
template<unsigned int DIM>
inline void
generate_budgeted_uncertainty_set_files(const idol::Dim<DIM>& t_dims, const std::list<double>& t_budgets, idol::VarType t_type, const std::filesystem::path& t_folder) {
    idol::Env env;
    const std::set<double> budgets(t_budgets.begin(), t_budgets.end());
    for (const auto& budget : budgets) {
        idol_instances::write_mps(
            build_budgeted_uncertainty_set(env, t_dims, budget, t_type),
            t_folder,
            "budgeted-" + idol_instances::format_number(budget)
        );
    }
}

// Writes box-l<lb>-u<ub>.mps for every pair of bounds.
template<unsigned int DIM>
inline void
generate_box_uncertainty_set_files(const idol::Dim<DIM>& t_dims, const std::list<std::pair<double, double>>& t_bounds, idol::VarType t_type, const std::filesystem::path& t_folder) {
    idol::Env env;
    for (const auto& [lb, ub] : t_bounds) {
        idol_instances::write_mps(
            build_box_uncertainty_set(env, t_dims, lb, ub, t_type),
            t_folder,
            "box-l" + idol_instances::format_number(lb) + "-u" + idol_instances::format_number(ub)
        );
    }
}

#endif //IDOL_INSTANCES_TO_FILES_H
