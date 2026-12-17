#!/usr/bin/env python3
"""Index the robust instance collections.

Walks robust/collection/<collection>/<instance>/{models/<model>/, uncertainty_sets/} and computes,
for every (instance, model, uncertainty-set family), the statistics shown on the website:

  - class: static (no .aux), two-stage (.aux with zero follower objective), wait-and-see (non-zero)
  - first stage:  n_x (continuous / binary / integer), m_x
  - second stage: n_y (continuous / binary / integer), m_y, m_y_eq (equality constraints), n_link
  - uncertainty:  n_u (continuous / binary / integer), m_u, family and parameters (e.g. Gamma),
                  where it enters the model (objective, right-hand side, technology matrix,
                  recourse matrix), decision dependence
  - big_m: whether valid big-M values for the KKT reformulation of a continuous second stage are
           available (a dual_bounds.txt file in the model folder); None if the second stage is not continuous
  - metadata from collection.toml: application, references, provenance (data, uncertainty sets, formulation
    of each model), complete recourse
  - best-known objective and status from robust/results/best_known.csv

Usage: python3 scripts/indexer.py [--root .] [--out index.json]

Requires Python >= 3.11 (tomllib). No third-party packages.
"""

from __future__ import annotations

import argparse
import csv
import json
import math
import re
import sys
import tomllib
from dataclasses import dataclass, field
from pathlib import Path

INF = math.inf
CONSTANT_VAR = "__constant"  # column written by idol to store the objective constant
BIG_M_FILE = "dual_bounds.txt"  # optional, in a model folder: valid bounds on the second-stage dual variables


# --------------------------------------------------------------------------------------------- #
# Linear model readers                                                                          #
# --------------------------------------------------------------------------------------------- #

@dataclass
class LinearModel:
    """Only what we need for statistics: variables, their type/bounds, constraints and their rows."""
    var_order: list[str] = field(default_factory=list)
    var_integer: dict[str, bool] = field(default_factory=dict)
    var_lb: dict[str, float] = field(default_factory=dict)
    var_ub: dict[str, float] = field(default_factory=dict)
    ctr_order: list[str] = field(default_factory=list)
    ctr_type: dict[str, str] = field(default_factory=dict)       # 'L', 'G', 'E'
    ctr_rhs: dict[str, float] = field(default_factory=dict)
    ctr_vars: dict[str, set[str]] = field(default_factory=dict)  # variables with a non-zero coefficient
    obj: dict[str, float] = field(default_factory=dict)
    nnz: int = 0

    def add_var(self, name: str) -> None:
        if name not in self.var_integer:
            self.var_order.append(name)
            self.var_integer[name] = False
            self.var_lb[name] = 0.
            self.var_ub[name] = INF

    def var_kind(self, name: str) -> str:
        if not self.var_integer[name]:
            return "C"
        if self.var_lb[name] >= 0 and self.var_ub[name] <= 1:
            return "B"
        return "I"


def _float(token: str) -> float:
    t = token.lower()
    if t in ("inf", "+inf", "infinity", "+infinity", "1e+30", "1e30"):
        return INF
    if t in ("-inf", "-infinity", "-1e+30", "-1e30"):
        return -INF
    return float(token)


def read_mps(path: Path) -> LinearModel:
    """Free-format MPS reader (fixed-format files without spaces in names are read correctly too)."""
    m = LinearModel()
    obj_row = None
    section = None
    integer_block = False
    pending_objsense = False
    with path.open() as f:
        for raw in f:
            line = raw.rstrip("\n\r")
            if not line.strip() or line.startswith("*"):
                continue
            if not line[0].isspace():
                tokens = line.split()
                section = tokens[0].upper()
                if section == "OBJSENSE":
                    pending_objsense = len(tokens) == 1
                continue
            tokens = line.split()
            if pending_objsense:
                pending_objsense = False
                continue
            if section == "ROWS":
                kind, name = tokens[0].upper(), tokens[1]
                if kind == "N":
                    if obj_row is None:
                        obj_row = name
                    continue
                m.ctr_order.append(name)
                m.ctr_type[name] = kind
                m.ctr_rhs[name] = 0.
                m.ctr_vars[name] = set()
            elif section == "COLUMNS":
                if len(tokens) >= 3 and tokens[1].strip("'\"").upper() == "MARKER":
                    marker = tokens[2].strip("'\"").upper()
                    integer_block = marker == "INTORG"
                    continue
                var = tokens[0]
                m.add_var(var)
                if integer_block:
                    m.var_integer[var] = True
                for row, val in zip(tokens[1::2], tokens[2::2]):
                    v = _float(val)
                    if v == 0.:
                        continue
                    if row == obj_row:
                        m.obj[var] = v
                    elif row in m.ctr_vars:
                        m.ctr_vars[row].add(var)
                        m.nnz += 1
            elif section == "RHS":
                pairs = tokens[1:] if len(tokens) % 2 == 1 else tokens
                for row, val in zip(pairs[0::2], pairs[1::2]):
                    if row in m.ctr_rhs:
                        m.ctr_rhs[row] = _float(val)
            elif section == "BOUNDS":
                kind = tokens[0].upper()
                if len(tokens) >= 3 and tokens[2] in m.var_integer:
                    var, val = tokens[2], (tokens[3] if len(tokens) > 3 else None)
                else:
                    var, val = tokens[1], (tokens[2] if len(tokens) > 2 else None)
                m.add_var(var)
                if kind in ("UP", "UI"):
                    m.var_ub[var] = _float(val)
                    if kind == "UI":
                        m.var_integer[var] = True
                elif kind in ("LO", "LI"):
                    m.var_lb[var] = _float(val)
                    if kind == "LI":
                        m.var_integer[var] = True
                elif kind == "FX":
                    m.var_lb[var] = m.var_ub[var] = _float(val)
                elif kind == "FR":
                    m.var_lb[var], m.var_ub[var] = -INF, INF
                elif kind == "MI":
                    m.var_lb[var] = -INF
                elif kind == "PL":
                    m.var_ub[var] = INF
                elif kind == "BV":
                    m.var_integer[var] = True
                    m.var_lb[var], m.var_ub[var] = 0., 1.
    _drop_constant(m)
    return m


_LP_SECTION = re.compile(
    r"^\s*(minimi[sz]e|maximi[sz]e|minimum|maximum|min|max|subject\s+to|such\s+that|s\.t\.|st|bounds?|"
    r"generals?|gen|integers?|int|binar(?:y|ies)|bin|end)\s*$",
    re.IGNORECASE)
_LP_NAME = r"[A-Za-z_!\"#$%&()/,.;?@`'{}|~][A-Za-z0-9_!\"#$%&()/,.;?@`'{}|~\[\]]*"
_LP_TERM = re.compile(r"([+-]?)\s*([0-9.]+(?:[eE][+-]?[0-9]+)?)?\s*(" + _LP_NAME + r")")
_LP_CTR = re.compile(r"(?:(" + _LP_NAME + r")\s*:)?(.*?)(<=|>=|=<|=>|=|<|>)\s*([+-]?\s*(?:[0-9.]+(?:[eE][+-]?[0-9]+)?|inf(?:inity)?))\s*$",
                     re.IGNORECASE | re.DOTALL)


def _lp_terms(text: str):
    for sign, coeff, name in _LP_TERM.findall(text):
        value = float(coeff) if coeff else 1.
        yield name, (-value if sign == "-" else value)


def read_lp(path: Path) -> LinearModel:
    """Reader for the CPLEX LP format (as written by robust/generate/to_files.h and GLPK)."""
    m = LinearModel()
    sections: dict[str, list[str]] = {}
    current = None
    with path.open() as f:
        for raw in f:
            line = raw.split("\\", 1)[0].rstrip()
            if not line.strip():
                continue
            match = _LP_SECTION.match(line)
            if match:
                key = match.group(1).lower()
                if key.startswith(("min", "max")):
                    current = "obj"
                elif key.startswith(("subject", "such", "s.t", "st")):
                    current = "ctrs"
                elif key.startswith("bound"):
                    current = "bounds"
                elif key.startswith(("gen", "int")):
                    current = "generals"
                elif key.startswith("bin"):
                    current = "binaries"
                else:
                    current = None
                sections.setdefault(current, [])
                continue
            if current is not None:
                sections[current].append(line)

    obj_text = " ".join(sections.get("obj", []))
    obj_text = obj_text.split(":", 1)[1] if ":" in obj_text else obj_text
    for name, value in _lp_terms(obj_text):
        m.add_var(name)
        if value != 0.:
            m.obj[name] = value

    # A constraint starts on a line that does not start with an operator (+, -) after indentation
    statements: list[str] = []
    for line in sections.get("ctrs", []):
        stripped = line.strip()
        if statements and (stripped[0] in "+-<>=" or not re.search(r"(<=|>=|=<|=>|=|<|>)", statements[-1])):
            statements[-1] += " " + stripped
        else:
            statements.append(stripped)
    for i, statement in enumerate(statements):
        match = _LP_CTR.match(statement)
        if not match:
            raise ValueError(f"{path}: cannot parse constraint '{statement}'")
        name = match.group(1) or f"R{i}"
        relation = match.group(3)
        m.ctr_order.append(name)
        m.ctr_type[name] = "E" if relation == "=" else ("L" if "<" in relation else "G")
        m.ctr_rhs[name] = _float(match.group(4).replace(" ", ""))
        m.ctr_vars[name] = set()
        for var, value in _lp_terms(match.group(2)):
            m.add_var(var)
            if value != 0.:
                m.ctr_vars[name].add(var)
                m.nnz += 1

    for line in sections.get("bounds", []):
        text = line.strip()
        if text.lower().endswith(" free"):
            var = text[:-5].strip()
            m.add_var(var)
            m.var_lb[var], m.var_ub[var] = -INF, INF
            continue
        parts = re.split(r"\s*(<=|>=|=<|=>|=)\s*", text)
        if len(parts) == 5:  # lb <= x <= ub
            m.add_var(parts[2])
            m.var_lb[parts[2]], m.var_ub[parts[2]] = _float(parts[0]), _float(parts[4])
        elif len(parts) == 3:
            left, op, right = parts
            if left in m.var_integer or not re.match(r"^[-+]?[0-9.]|^[-+]?inf", left, re.IGNORECASE):
                var, val, op_on_var = left, right, op
            else:
                var, val, op_on_var = right, left, {"<=": ">=", ">=": "<=", "=<": ">=", "=>": "<=", "=": "="}[op]
            m.add_var(var)
            if op_on_var in ("<=", "=<"):
                m.var_ub[var] = _float(val)
            elif op_on_var in (">=", "=>"):
                m.var_lb[var] = _float(val)
            else:
                m.var_lb[var] = m.var_ub[var] = _float(val)

    for key in ("generals", "binaries"):
        for line in sections.get(key, []):
            for var in line.split():
                m.add_var(var)
                m.var_integer[var] = True
                if key == "binaries":
                    m.var_lb[var], m.var_ub[var] = 0., 1.

    _drop_constant(m)
    return m


def _drop_constant(m: LinearModel) -> None:
    if CONSTANT_VAR in m.var_integer:
        m.var_order.remove(CONSTANT_VAR)
        for d in (m.var_integer, m.var_lb, m.var_ub, m.obj):
            d.pop(CONSTANT_VAR, None)
        for row in m.ctr_vars.values():
            row.discard(CONSTANT_VAR)


def read_model(path: Path) -> LinearModel:
    if path.suffix == ".lp":
        return read_lp(path)
    return read_mps(path)


# --------------------------------------------------------------------------------------------- #
# .aux and .par readers                                                                         #
# --------------------------------------------------------------------------------------------- #

@dataclass
class Aux:
    vars: dict[str, float]  # second-stage (follower) variable -> follower objective coefficient
    ctrs: set[str]


def read_aux(path: Path) -> Aux:
    vars_: dict[str, float] = {}
    ctrs: set[str] = set()
    section = None
    with path.open() as f:
        for raw in f:
            line = raw.strip()
            if not line:
                continue
            if line.startswith("@"):
                section = line.upper()
                continue
            if section == "@VARSBEGIN":
                tokens = line.split()
                vars_[tokens[0]] = float(tokens[1]) if len(tokens) > 1 else 0.
            elif section == "@CONSTRSBEGIN":
                ctrs.add(line.split()[0])
    return Aux(vars_, ctrs)


@dataclass
class Par:
    rhs: list[tuple[str, str, float]]
    obj: list[tuple[str, str, float]]
    mat: list[tuple[str, str, str, float]]


def read_par(path: Path) -> Par:
    par = Par([], [], [])
    section = None
    with path.open() as f:
        for raw in f:
            line = raw.strip()
            if not line:
                continue
            if line.startswith("@"):
                section = line[1:].upper()
                continue
            tokens = line.split()
            if section == "RHS":
                par.rhs.append((tokens[0], tokens[1], float(tokens[2])))
            elif section == "OBJ":
                par.obj.append((tokens[0], tokens[1], float(tokens[2])))
            elif section == "MAT":
                par.mat.append((tokens[0], tokens[1], tokens[2], float(tokens[3])))
    return par


# --------------------------------------------------------------------------------------------- #
# Statistics                                                                                    #
# --------------------------------------------------------------------------------------------- #

def count_kinds(model: LinearModel, names) -> dict[str, int]:
    result = {"C": 0, "B": 0, "I": 0}
    for name in names:
        result[model.var_kind(name)] += 1
    return result


def model_stats(folder: Path) -> dict:
    model = read_mps(folder / "model.mps")
    aux_path = folder / "stages.aux"
    aux = read_aux(aux_path) if aux_path.exists() else None
    par = read_par(folder / "uncertainty.par")

    second_vars = [v for v in model.var_order if aux and v in aux.vars]
    first_vars = [v for v in model.var_order if not (aux and v in aux.vars)]
    second_ctrs = [c for c in model.ctr_order if aux and c in aux.ctrs]
    first_ctrs = [c for c in model.ctr_order if not (aux and c in aux.ctrs)]
    first_set = set(first_vars)

    if aux is None:
        problem_class = "static"
    elif any(abs(v) > 0 for v in aux.vars.values()):
        problem_class = "wait-and-see"
    else:
        problem_class = "two-stage"

    linking = {v for c in second_ctrs for v in model.ctr_vars[c] if v in first_set}

    mat_first = any(var in first_set for _, var, _, _ in par.mat)
    mat_second = any(var not in first_set for _, var, _, _ in par.mat)

    kinds_x = count_kinds(model, first_vars)
    kinds_y = count_kinds(model, second_vars)

    # Valid big-M values for the KKT reformulation of a continuous second stage (dual bounds), see BIG_M_FILE.
    if problem_class == "static" or kinds_y["B"] + kinds_y["I"] > 0:
        big_m = None
    else:
        big_m = (folder / BIG_M_FILE).exists()

    # Names referenced by the .aux and .par files must exist in the model
    dangling = []
    if aux:
        dangling += [f"aux variable {v}" for v in aux.vars if v not in model.var_integer]
        dangling += [f"aux constraint {c}" for c in aux.ctrs if c not in model.ctr_type]
    dangling += [f"par constraint {c}" for c, _, _ in par.rhs if c not in model.ctr_type]
    dangling += [f"par variable {v}" for v, _, _ in par.obj if v not in model.var_integer]
    dangling += [f"par coefficient ({c}, {v})" for c, v, _, _ in par.mat if c not in model.ctr_type or v not in model.var_integer]

    return {
        "_dangling": dangling,
        "class": problem_class,
        "n_x": len(first_vars), "n_x_c": kinds_x["C"], "n_x_b": kinds_x["B"], "n_x_i": kinds_x["I"],
        "n_y": len(second_vars), "n_y_c": kinds_y["C"], "n_y_b": kinds_y["B"], "n_y_i": kinds_y["I"],
        "m_x": len(first_ctrs), "m_x_eq": sum(model.ctr_type[c] == "E" for c in first_ctrs),
        "m_y": len(second_ctrs), "m_y_eq": sum(model.ctr_type[c] == "E" for c in second_ctrs),
        "n_link": len(linking),
        "nnz": model.nnz,
        "big_m": big_m,
        # where the uncertain parameters enter the model
        "unc_obj": bool(par.obj),
        "unc_rhs": bool(par.rhs),
        "unc_mat_x": mat_first,   # technology matrix (coefficients of first-stage variables)
        "unc_mat_y": mat_second,  # recourse matrix (coefficients of second-stage variables)
        "_vars": set(model.var_order),
        "_unc_params": {u for _, u, _ in par.rhs} | {u for _, u, _ in par.obj} | {u for _, _, u, _ in par.mat},
    }


_NUM = r"([-+0-9.eE]+)"
_BOX = re.compile(r"^box-l([-+0-9.eE]+|-?inf)-u([-+0-9.eE]+|-?inf)$")
_TWO_BUDGETS = re.compile(rf"^([a-z][a-z0-9_]*)-G{_NUM}-D{_NUM}$")
_ONE_PARAMETER = re.compile(rf"^([a-z][a-z0-9_]*)-{_NUM}$")


def uncertainty_set_family(stem: str) -> tuple[str, float | list | None]:
    """Splits the file stem of an uncertainty set into its family and parameter(s):
    budgeted-2 -> ('budgeted', 2.0); knapsack-3 -> ('knapsack', 3.0); box-l-1-u1 -> ('box', [-1, 1]);
    disruption_demand-G2-D3.5 -> ('disruption_demand', [2, 3.5]) (two budgets); anything else -> (stem, None)."""
    match = _BOX.match(stem)
    if match:
        return "box", [_float(match.group(1)), _float(match.group(2))]
    match = _TWO_BUDGETS.match(stem)
    if match:
        return match.group(1), [_float(match.group(2)), _float(match.group(3))]
    match = _ONE_PARAMETER.match(stem)
    if match:
        return match.group(1), _float(match.group(2))
    return stem, None


def uncertainty_set_stats(path: Path) -> dict:
    model = read_model(path)
    kinds = count_kinds(model, model.var_order)
    return {
        "n_u": len(model.var_order), "n_u_c": kinds["C"], "n_u_b": kinds["B"], "n_u_i": kinds["I"],
        "m_u": len(model.ctr_order),
        "_vars": set(model.var_order),
        "_kinds": {v: model.var_kind(v) for v in model.var_order},
    }


def _sort_key(param):
    if param is None:
        return ()
    if isinstance(param, list):
        return tuple(param)
    return (param,)


# --------------------------------------------------------------------------------------------- #
# Metadata                                                                                      #
# --------------------------------------------------------------------------------------------- #

# Provenance metadata: where the nominal data, the uncertainty sets and each model's formulation come from.
DATA_PROVENANCE = {
    "original": "Nominal data of the source (the source's files or data)",
    "regenerated": "Nominal data produced with the source's own generator",
    "new": "Nominal data newly generated following the source's description",
}
UNCERTAINTY_PROVENANCE = {
    "original": "Exactly the uncertainty sets of the source's experiments",
    "extended": "The source's uncertainty sets, plus sets added by the library",
    "adapted": "Uncertainty sets that differ from the source's",
}
FORMULATION = {
    "original": "The formulation of the source",
    "equivalent": "An exact reformulation of the source's formulation (possibly identical)",
    "adapted": "A modified problem derived from the source",
}
ORIGIN = {
    "imported": "Reported in the source publication",
    "imported, verified": "Reported in the source publication and recomputed independently",
    "computed": "Computed by this project with an exact method",
}


def read_best_known(path: Path) -> dict[tuple[str, str, str, str], dict]:
    result = {}
    if not path.exists():
        return result
    with path.open(newline="") as f:
        for row in csv.DictReader(f):
            key = (row["collection"], row["instance"], row["model"], row["uncertainty_set"])
            result[key] = {
                "objective": float(row["objective"]) if row.get("objective") else None,
                "bound": float(row["bound"]) if row.get("bound") else None,
                "status": row.get("status") or "unknown",
                "source": row.get("source") or "",
                "origin": row.get("origin") or "",
            }
    return result


def clean_number(x):
    if isinstance(x, float):
        if math.isinf(x):
            return "inf" if x > 0 else "-inf"
        if x.is_integer():
            return int(x)
    return x


# --------------------------------------------------------------------------------------------- #
# Index                                                                                         #
# --------------------------------------------------------------------------------------------- #

COLUMNS = [
    "id", "collection", "application", "instance", "model", "class",
    "n_x", "n_x_c", "n_x_b", "n_x_i", "m_x", "m_x_eq",
    "n_y", "n_y_c", "n_y_b", "n_y_i", "m_y", "m_y_eq", "n_link", "nnz",
    "unc_obj", "unc_rhs", "unc_mat_x", "unc_mat_y",
    "unc_family", "unc_params", "n_u", "n_u_c", "n_u_b", "n_u_i", "m_u", "decision_dependent",
    "complete_recourse", "big_m", "data_provenance", "uncertainty_provenance", "formulation", "status", "best_objective",
    "sets",
]


def build_index(root: Path) -> dict:
    collection_root = root / "robust" / "collection"
    best_known = read_best_known(root / "robust" / "results" / "best_known.csv")

    collections = []
    rows = []
    instances = {}
    errors = []
    used_best_known = set()

    for coll_dir in sorted(p for p in collection_root.iterdir() if p.is_dir()):
        meta_path = coll_dir / "collection.toml"
        if not meta_path.exists():
            errors.append(f"{coll_dir.name}: missing collection.toml")
            meta = {}
        else:
            with meta_path.open("rb") as f:
                meta = tomllib.load(f)
        models_meta = meta.get("models", {})
        data_provenance = meta.get("data_provenance", "")
        uncertainty_provenance = meta.get("uncertainty_provenance", "")
        if data_provenance not in DATA_PROVENANCE:
            errors.append(f"{coll_dir.name}: data_provenance must be one of {sorted(DATA_PROVENANCE)}")
        if uncertainty_provenance not in UNCERTAINTY_PROVENANCE:
            errors.append(f"{coll_dir.name}: uncertainty_provenance must be one of {sorted(UNCERTAINTY_PROVENANCE)}")
        for name, m in models_meta.items():
            if m.get("formulation") not in FORMULATION:
                errors.append(f"{coll_dir.name}/{name}: formulation must be one of {sorted(FORMULATION)}")

        instance_dirs = sorted(p for p in coll_dir.iterdir() if p.is_dir())
        coll_rows = 0
        coll_models = set()
        coll_families = set()
        coll_classes = set()

        for inst_dir in instance_dirs:
            inst_id = f"{coll_dir.name}/{inst_dir.name}"
            set_files = sorted(
                (p for p in (inst_dir / "uncertainty_sets").iterdir() if p.suffix in (".mps", ".lp")),
                key=lambda p: (uncertainty_set_family(p.stem)[0], _sort_key(uncertainty_set_family(p.stem)[1]), p.name),
            )
            sets = []
            for path in set_files:
                family, param = uncertainty_set_family(path.stem)
                stats = uncertainty_set_stats(path)
                sets.append((path, family, param, stats))

            inst_models = []
            inst_results = []
            for model_dir in sorted(p for p in (inst_dir / "models").iterdir() if p.is_dir()):
                stats = model_stats(model_dir)
                model_name = model_dir.name
                coll_models.add(model_name)
                coll_classes.add(stats["class"])
                model_meta = models_meta.get(model_name, {})
                complete_recourse = model_meta.get("complete_recourse") if stats["class"] != "static" else None

                if stats["_dangling"]:
                    errors.append(f"{inst_id}/{model_name}: names not in model.mps: {stats['_dangling'][:5]}")
                missing = stats["_unc_params"] - set().union(*(s[3]["_vars"] for s in sets)) if sets else set()
                if missing:
                    errors.append(f"{inst_id}/{model_name}: uncertain parameters not in any uncertainty set: {sorted(missing)[:5]}")

                families: dict[str, list] = {}
                for path, family, param, set_stats in sets:
                    families.setdefault(family, []).append((path, param, set_stats))

                for family, members in families.items():
                    coll_families.add(family)
                    # Variables of the uncertainty set that are also decision variables of the model make the
                    # set decision-dependent; they are not counted as uncertain parameters.
                    first_set = members[0][2]
                    decision_dependent = any(bool(s["_vars"] & stats["_vars"]) for _, _, s in members)
                    u_vars = [v for v in first_set["_kinds"] if v not in stats["_vars"]]
                    u_kinds = {k: sum(first_set["_kinds"][v] == k for v in u_vars) for k in "CBI"}
                    first = {"n_u": len(u_vars), "n_u_c": u_kinds["C"], "n_u_b": u_kinds["B"], "n_u_i": u_kinds["I"],
                             "m_u": first_set["m_u"]}
                    set_entries = []
                    statuses = []
                    best = []
                    for path, param, set_stats in members:
                        used_best_known.add((coll_dir.name, inst_dir.name, model_name, path.stem))
                        bk = best_known.get((coll_dir.name, inst_dir.name, model_name, path.stem),
                                            {"objective": None, "bound": None, "status": "unknown", "source": "", "origin": ""})
                        statuses.append(bk["status"])
                        best.append(bk["objective"])
                        set_entries.append({
                            "file": path.name,
                            "param": clean_number(param) if not isinstance(param, list) else [clean_number(p) for p in param],
                            **{k: v for k, v in set_stats.items() if not k.startswith("_")},
                            **bk,
                        })
                    for entry in set_entries:
                        inst_results.append({"model": model_name, "set": entry["file"],
                                             "objective": entry["objective"], "bound": entry["bound"],
                                             "status": entry["status"], "origin": entry["origin"],
                                             "source": entry["source"]})
                    if all(s == "optimal" for s in statuses):
                        status = "optimal"
                    elif all(s == "unknown" for s in statuses):
                        status = "unknown"
                    else:
                        status = "partial"
                    params = [[clean_number(b) for b in p] if isinstance(p, list) else clean_number(p)
                              for _, p, _ in members if p is not None]
                    row = {
                        "id": f"{inst_id}/{model_name}/{family}",
                        "collection": coll_dir.name,
                        "application": meta.get("application", ""),
                        "instance": inst_dir.name,
                        "model": model_name,
                        **{k: v for k, v in stats.items() if not k.startswith("_")},
                        "unc_family": family,
                        "unc_params": params,
                        "n_u": first["n_u"], "n_u_c": first["n_u_c"], "n_u_b": first["n_u_b"], "n_u_i": first["n_u_i"],
                        "m_u": first["m_u"],
                        "decision_dependent": decision_dependent,
                        "complete_recourse": complete_recourse,
                        "data_provenance": data_provenance,
                        "uncertainty_provenance": uncertainty_provenance,
                        "formulation": model_meta.get("formulation", ""),
                        "status": status,
                        "best_objective": best if any(b is not None for b in best) else None,
                        # one entry per uncertainty set of the family: [parameter, status, objective, origin]
                        "sets": [[e["param"], e["status"], e["objective"], e["origin"]] for e in set_entries],
                    }
                    rows.append([row[c] for c in COLUMNS])
                    coll_rows += 1
                inst_models.append(model_name)

            instances[inst_id] = {
                "models": inst_models,
                "uncertainty_sets": [
                    {"file": p.name, "family": fam,
                     "param": clean_number(par) if not isinstance(par, list) else [clean_number(x) for x in par],
                     **{k: v for k, v in s.items() if not k.startswith("_")}}
                    for p, fam, par, s in sets
                ],
                "results": inst_results,
                "files": sorted(str(p.relative_to(inst_dir)) for p in inst_dir.rglob("*") if p.is_file()),
            }

        readme = coll_dir / "README.md"
        collections.append({
            "name": coll_dir.name,
            "title": meta.get("title", coll_dir.name),
            "application": meta.get("application", ""),
            "application_name": meta.get("application_name", ""),
            "summary": meta.get("summary", ""),
            "data_provenance": data_provenance,
            "data_provenance_label": DATA_PROVENANCE.get(data_provenance, data_provenance),
            "uncertainty_provenance": uncertainty_provenance,
            "uncertainty_provenance_label": UNCERTAINTY_PROVENANCE.get(uncertainty_provenance, uncertainty_provenance),
            "provenance_note": meta.get("provenance_note", ""),
            "references": meta.get("references", []),
            "models": {name: models_meta.get(name, {}) for name in sorted(coll_models)},
            "classes": sorted(coll_classes),
            "uncertainty_families": sorted(coll_families),
            "n_instances": len(instance_dirs),
            "n_rows": coll_rows,
            "readme": readme.read_text() if readme.exists() else "",
        })

    for key, value in sorted(best_known.items()):
        if value["origin"] not in ORIGIN:
            errors.append(f"best_known.csv: {'/'.join(key)}: origin must be one of {sorted(ORIGIN)}")
    for key in sorted(set(best_known) - used_best_known):
        errors.append(f"best_known.csv: no such instance, model and uncertainty set: {'/'.join(key)}")

    return {"columns": COLUMNS, "rows": rows, "collections": collections, "instances": instances, "errors": errors}


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent.parent)
    parser.add_argument("--out", type=Path, default=None, help="write the index to this JSON file")
    parser.add_argument("--strict", action="store_true", help="fail on indexing errors")
    args = parser.parse_args(argv)

    index = build_index(args.root)

    for error in index["errors"]:
        print(f"warning: {error}", file=sys.stderr)
    print(f"{len(index['collections'])} collections, {len(index['instances'])} instances, {len(index['rows'])} rows",
          file=sys.stderr)

    if args.out:
        args.out.parent.mkdir(parents=True, exist_ok=True)
        with args.out.open("w") as f:
            json.dump(index, f, separators=(",", ":"))

    return 1 if (args.strict and index["errors"]) else 0


if __name__ == "__main__":
    sys.exit(main())
