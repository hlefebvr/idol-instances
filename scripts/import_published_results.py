#!/usr/bin/env python3
"""Imports the optimal values published with the source papers into robust/results/best_known.csv.

    python3 scripts/import_published_results.py \
        --flambard <clone of https://github.com/INFORMSJoC/2025.1491> \
        --bold-goerigk <clone of https://github.com/boldm1/two-stage-robust-RCPSP>

A value is imported only when at least one method reports a proven optimum and the optimal values of all methods
agree up to a relative gap of 1e-4 (Gurobi's default MIP gap): the best objective is the smallest reported optimal
objective, the bound the largest reported bound. Methods reporting "OPTIMAL SUBJECT TO NUMERICAL INSTABILITIES" or a
time limit are ignored. Rows of best_known.csv for other collections are kept.
"""
from __future__ import annotations

import argparse
import csv
from collections import defaultdict
from pathlib import Path

FIELDS = ["collection", "instance", "model", "uncertainty_set", "objective", "bound", "status", "source"]
REL_TOL = 1e-4


def fmt(x: float) -> str:
    return f"{x:g}"


def merge(groups: dict[tuple, list[tuple[float, float]]], source: str) -> tuple[list[dict], int]:
    """groups: key -> list of (objective, bound) of the methods reporting a proven optimum."""
    rows, conflicts = [], 0
    for (collection, instance, model, uset), values in sorted(groups.items()):
        objective = min(o for o, _ in values)
        bound = max(b for _, b in values)
        if objective - bound > REL_TOL * max(1.0, abs(objective)):
            conflicts += 1
            continue
        rows.append({"collection": collection, "instance": instance, "model": model, "uncertainty_set": uset,
                     "objective": repr(objective), "bound": repr(min(bound, objective)), "status": "optimal",
                     "source": source})
    return rows, conflicts


def flambard(repo: Path) -> list[dict]:
    rows = []
    for file, collection, source in [
        ("Facility_results.csv", "fltp_Flambard_et_al_2026", "Flambard et al. (2026), results/Facility_results.csv"),
        ("Network_results.csv", "ndp_Flambard_et_al_2026", "Flambard et al. (2026), results/Network_results.csv"),
    ]:
        groups = defaultdict(list)
        with open(repo / "results" / file) as f:
            reader = csv.reader(f)
            header = [h.strip() for h in next(reader)]
            for raw in reader:
                r = dict(zip(header, (x.strip() for x in raw)))
                if r["status"] != "OPTIMAL":
                    continue
                gamma, delta = float(r["Gamma"]), float(r["Delta"])
                if collection.startswith("fltp"):
                    instance = f"RCLP_{r['instance name']}"
                else:
                    instance = f"{r['instance name']}_K{r['K or |I| + |J|']}"
                key = (collection, instance, "uncertain_rhs_and_technology_matrix",
                       f"disruption_demand-G{fmt(gamma)}-D{fmt(delta)}")
                groups[key].append((float(r["primal value"]), float(r["dual value"])))
        imported, conflicts = merge(groups, source)
        print(f"{collection}: {len(imported)} optimal values imported, {conflicts} skipped (methods disagree)")
        rows += imported
    return rows


def bold_goerigk(repo: Path) -> list[dict]:
    groups = defaultdict(list)
    for file in sorted((repo / "results").glob("*_results_full.txt")):
        with open(file) as f:
            next(f)
            for line in f:
                t = line.split()
                if len(t) < 5 or t[2] != "2":  # Gurobi status 2 = OPTIMAL
                    continue
                key = ("rcpsp_Bold_Goerigk_2021", t[0], "uncertain_rhs", f"budgeted-{t[1]}")
                groups[key].append((float(t[4]), float(t[3])))
    imported, conflicts = merge(groups, "Bold and Goerigk (2021), results/*_results_full.txt")
    print(f"rcpsp_Bold_Goerigk_2021: {len(imported)} optimal values imported, {conflicts} skipped (methods disagree)")
    return imported


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent.parent)
    parser.add_argument("--flambard", type=Path)
    parser.add_argument("--bold-goerigk", type=Path)
    args = parser.parse_args()

    path = args.root / "robust" / "results" / "best_known.csv"
    with open(path) as f:
        existing = list(csv.DictReader(f))

    new_rows, replaced = [], set()
    if args.flambard:
        new_rows += flambard(args.flambard)
        replaced |= {"fltp_Flambard_et_al_2026", "ndp_Flambard_et_al_2026"}
    if args.bold_goerigk:
        new_rows += bold_goerigk(args.bold_goerigk)
        replaced.add("rcpsp_Bold_Goerigk_2021")

    # check that every imported row points to existing files
    collection_dir = args.root / "robust" / "collection"
    for r in new_rows:
        inst = collection_dir / r["collection"] / r["instance"]
        if not (inst / "models" / r["model"]).is_dir() or not list((inst / "uncertainty_sets").glob(r["uncertainty_set"] + ".*")):
            raise SystemExit(f"no such instance/model/set: {r}")

    rows = [r for r in existing if r["collection"] not in replaced] + new_rows
    with open(path, "w", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=FIELDS)
        writer.writeheader()
        writer.writerows(rows)
    print(f"{path}: {len(rows)} rows")


if __name__ == "__main__":
    main()
