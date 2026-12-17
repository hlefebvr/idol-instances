#!/usr/bin/env python3
"""Flattens the raw data of src/raw into the text files read by the generator.

  src/raw/pglib-uc/<day>.json   PGLib-UC rts_gmlc cases (https://github.com/power-grid-lib/pglib-uc, commit 39a7f38,
                                CC BY 4.0, see src/raw/pglib-uc/LICENSE)
  src/raw/rts-gmlc/*.csv        RTS-GMLC source data (https://github.com/GridMod/RTS-GMLC, commit 3ece0d3,
                                RTS_Data/SourceData): buses, branches, DC line, generator buses

Writes src/network.txt (buses with load share, branches, DC line) and src/<day>.txt (demand, reserves,
thermal and renewable generators with their bus).

Usage: prepare_data.py <src_folder>
"""
import csv
import json
import sys
from pathlib import Path


def main(src: Path):
    rts = src / "raw" / "rts-gmlc"
    buses = list(csv.DictReader((rts / "bus.csv").open()))
    total = sum(float(b["MW Load"]) for b in buses)
    gen_bus = {r["GEN UID"]: r["Bus ID"] for r in csv.DictReader((rts / "gen.csv").open())}
    with (src / "network.txt").open("w") as f:
        f.write("# RTS-GMLC network (bus.csv, branch.csv, dc_branch.csv): load share = MW Load / total MW Load\n")
        f.write(f"buses {len(buses)}\n")
        for b in buses:
            f.write(f"{b['Bus ID']} {float(b['MW Load']) / total!r} {b['Bus Type']}\n")
        branches = list(csv.DictReader((rts / "branch.csv").open()))
        f.write(f"branches {len(branches)}\n")
        for r in branches:
            f.write(f"{r['UID']} {r['From Bus']} {r['To Bus']} {r['X']} {r['Cont Rating']}\n")
        dc = list(csv.DictReader((rts / "dc_branch.csv").open()))
        f.write(f"dc_lines {len(dc)}\n")
        for r in dc:
            f.write(f"{r['UID']} {r['From Bus']} {r['To Bus']} {r['MW Load']}\n")

    for path in sorted((src / "raw" / "pglib-uc").glob("*.json")):
        data = json.loads(path.read_text())
        T = data["time_periods"]
        with (src / f"{path.stem}.txt").open("w") as f:
            f.write(f"# {path.name} of PGLib-UC rts_gmlc, flattened; bus from RTS-GMLC gen.csv\n")
            f.write(f"periods {T}\n")
            f.write("demand " + " ".join(repr(float(x)) for x in data["demand"]) + "\n")
            f.write("reserves " + " ".join(repr(float(x)) for x in data["reserves"]) + "\n")
            f.write(f"thermal {len(data['thermal_generators'])}\n")
            for name, g in sorted(data["thermal_generators"].items()):
                fields = [name, gen_bus[name], g["must_run"], g["power_output_minimum"], g["power_output_maximum"],
                          g["ramp_up_limit"], g["ramp_down_limit"], g["ramp_startup_limit"], g["ramp_shutdown_limit"],
                          g["time_up_minimum"], g["time_down_minimum"], g["unit_on_t0"], g["power_output_t0"],
                          g["time_up_t0"], g["time_down_t0"], len(g["piecewise_production"])]
                for piece in g["piecewise_production"]:
                    fields += [piece["mw"], piece["cost"]]
                fields.append(len(g["startup"]))
                for s in g["startup"]:
                    fields += [s["lag"], s["cost"]]
                f.write(" ".join(repr(x) if isinstance(x, float) else str(x) for x in fields) + "\n")
            f.write(f"renewable {len(data['renewable_generators'])}\n")
            for name, g in sorted(data["renewable_generators"].items()):
                f.write(" ".join([name, gen_bus[name]] + [repr(float(x)) for x in g["power_output_minimum"]]
                                 + [repr(float(x)) for x in g["power_output_maximum"]]) + "\n")


if __name__ == "__main__":
    main(Path(sys.argv[1]))
