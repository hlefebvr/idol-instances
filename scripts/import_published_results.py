#!/usr/bin/env python3
"""Imports the optimal values published with the source papers into robust/results/best_known.csv.

    python3 scripts/import_published_results.py \
        --flambard <clone of https://github.com/INFORMSJoC/2025.1491> \
        --bold-goerigk <clone of https://github.com/boldm1/two-stage-robust-RCPSP> \
        --cheng "<Final Result.xlsx of https://drive.google.com/drive/folders/1Gy_guJIuLv52ruY89m4Tgrz49FiMspzn>"

The Cheng et al. (2021) workbook is read with openpyxl (pip install openpyxl).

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

# origin: "imported" (value reported in the source publication), "imported, verified" (also recomputed
# independently by this project) or "computed" (computed by this project with an exact method)
FIELDS = ["collection", "instance", "model", "uncertainty_set", "objective", "bound", "status", "origin", "source"]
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


def cheng(workbook: Path) -> list[dict]:
    """Sheets UFLP and CFLP of 'Final Result.xlsx' (Cheng et al., 2021): one block per (k, p), k in {1, 2, 3, 4},
    p in {0.8, max}. In the first table of each block, every row gives # facility (only on the first row of a group),
    # customers, then, for every method (CCG-E, and CCG-D for k >= 2), CPU, MP_time, SP_time, Upper, Lower, gap,
    # Iter. Further tables of a block (another layout) are ignored. p = 0.8 is the collection's _d80 (0.8-quantile of
    the transportation costs), p = max its _d100 (maximum transportation cost)."""
    import openpyxl

    wb = openpyxl.load_workbook(workbook, data_only=True)
    rows = []
    for sheet, collection in (("UFLP", "uflp_Cheng_et_al_2021"), ("CFLP", "cflp_Cheng_et_al_2021")):
        ws = wb[sheet]
        groups = defaultdict(list)
        for title_row in range(1, ws.max_row + 1):
            for column in range(1, ws.max_column + 1):
                title = ws.cell(title_row, column).value
                if not (isinstance(title, str) and title.startswith("k=")):
                    continue
                k, p = (part.split("=")[1].strip() for part in title.split(","))
                suffix = {"0.8": "_d80", "max": "_d100"}[p]
                assert ws.cell(title_row + 2, column).value == "# facility"
                upper_columns = [c for c in range(column, column + 19) if ws.cell(title_row + 2, c).value == "Upper"]
                n_facilities = None
                for r in range(title_row + 3, ws.max_row + 1):
                    first = ws.cell(r, column).value
                    if first == "Average" or ws.cell(r, column + 1).value is None:
                        break
                    if first is not None:
                        n_facilities = int(first)
                    n_customers = int(ws.cell(r, column + 1).value)
                    for c in upper_columns:
                        upper, lower = ws.cell(r, c).value, ws.cell(r, c + 1).value
                        if isinstance(upper, (int, float)) and isinstance(lower, (int, float)) \
                                and upper - lower <= REL_TOL * max(1.0, abs(upper)):
                            for model in ("uncertain_rhs", "uncertain_technology_matrix"):
                                key = (collection, f"Cap_F{n_facilities}_C{n_customers}{suffix}", model, f"budgeted-{k}")
                                groups[key].append((float(upper), float(lower)))
        imported, conflicts = merge(groups, "Cheng et al. (2021), Final Result.xlsx (sheet " + sheet + ")")
        print(f"{collection}: {len(imported)} optimal values imported, {conflicts} skipped (methods disagree)")
        rows += imported
    return rows


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--root", type=Path, default=Path(__file__).resolve().parent.parent)
    parser.add_argument("--flambard", type=Path)
    parser.add_argument("--bold-goerigk", type=Path)
    parser.add_argument("--cheng", type=Path)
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
    if args.cheng:
        new_rows += cheng(args.cheng)
        replaced |= {"uflp_Cheng_et_al_2021", "cflp_Cheng_et_al_2021"}

    # check that every imported row points to existing files
    collection_dir = args.root / "robust" / "collection"
    for r in new_rows:
        inst = collection_dir / r["collection"] / r["instance"]
        if not (inst / "models" / r["model"]).is_dir() or not list((inst / "uncertainty_sets").glob(r["uncertainty_set"] + ".*")):
            raise SystemExit(f"no such instance/model/set: {r}")

    # imported rows are "imported", unless an earlier independent verification is recorded
    key = lambda r: (r["collection"], r["instance"], r["model"], r["uncertainty_set"])
    verified = {key(r) for r in existing if r.get("origin") == "imported, verified"}
    for r in new_rows:
        r["origin"] = "imported, verified" if key(r) in verified else "imported"

    rows = [r for r in existing if r["collection"] not in replaced] + new_rows
    with open(path, "w", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=FIELDS)
        writer.writeheader()
        writer.writerows(rows)
    print(f"{path}: {len(rows)} rows")


if __name__ == "__main__":
    main()
