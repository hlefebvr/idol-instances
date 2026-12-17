#!/usr/bin/env python3
"""Random data of the ND-II (Dis) group of Álvarez-Miranda, Fernández and Ljubić (2015), Section 4.1, regenerated
with documented seeds (the original instances are not available). Writes, in the folder given as argument:

  network.txt         n, alpha, seed; node coordinates and populations; links {u, v} with d(u,v) <= alpha / sqrt(n)
  scenarios_t<t>.txt  R0 (t% of the nodes) and, for k = 1..75, R^k (|R0| * rand[0.4, 0.6] nodes of R0) and
                      J^k ((n - |R^k|) * rand[0.08, 0.12] nodes of 1..n)
  interdiction.txt    for k = 1..75: a factor rho_k = rand[0.8, 1.2] and a random order of the links; the links
                      interdicted in scenario k for fraction f are the first round(f |A| rho_k) links of that order

Counts are rounded to the nearest integer (at least 1). The points are redrawn (next seed) until the network is
connected. Python's random.Random (Mersenne Twister) gives the same draws on every platform.

Usage: generate_data.py <destination_folder>
"""
import math
import random
import sys
from pathlib import Path

N, ALPHA, SEED, K_MAX = 100, 1.6, 2015, 75
T_VALUES = [25, 50, 75]


def connected(n, links):
    adjacency = {v: [] for v in range(n)}
    for u, v in links:
        adjacency[u].append(v)
        adjacency[v].append(u)
    seen, stack = {0}, [0]
    while stack:
        for w in adjacency[stack.pop()]:
            if w not in seen:
                seen.add(w)
                stack.append(w)
    return len(seen) == n


def main(destination: Path):
    destination.mkdir(parents=True, exist_ok=True)
    seed = SEED
    while True:
        rng = random.Random(seed)
        points = [(rng.random(), rng.random()) for _ in range(N)]
        population = [rng.randint(10_000, 2_500_000) for _ in range(N)]
        radius = ALPHA / math.sqrt(N)
        links = [(u, v) for u in range(N) for v in range(u + 1, N) if math.dist(points[u], points[v]) <= radius]
        if connected(N, links):
            break
        seed += 1

    with (destination / "network.txt").open("w") as f:
        f.write(f"# ND-II network: n = {N} nodes in the unit square, links if distance <= {ALPHA} / sqrt(n)\n")
        f.write(f"# random.Random({seed}) (first seed >= {SEED} giving a connected network)\n")
        f.write(f"nodes {N}\n")
        for v, ((x, y), p) in enumerate(zip(points, population)):
            f.write(f"{v} {x!r} {y!r} {p}\n")
        f.write(f"links {len(links)}\n")
        for u, v in links:
            f.write(f"{u} {v}\n")

    for t in T_VALUES:
        rng = random.Random(seed * 1000 + t)
        r0 = sorted(rng.sample(range(N), max(1, round(N * t / 100))))
        with (destination / f"scenarios_t{t}.txt").open("w") as f:
            f.write(f"# R0 and scenarios for t = {t}%, random.Random({seed * 1000 + t})\n")
            f.write("R0 " + " ".join(map(str, r0)) + "\n")
            for k in range(K_MAX):
                rk = sorted(rng.sample(r0, max(1, round(len(r0) * rng.uniform(0.4, 0.6)))))
                jk = sorted(rng.sample(range(N), max(1, round((N - len(rk)) * rng.uniform(0.08, 0.12)))))
                f.write(f"R {k} " + " ".join(map(str, rk)) + "\n")
                f.write(f"J {k} " + " ".join(map(str, jk)) + "\n")

    rng = random.Random(seed * 1000 + 999)
    with (destination / "interdiction.txt").open("w") as f:
        f.write(f"# rho_k and order of the links (indices in network.txt) per scenario, random.Random({seed * 1000 + 999})\n")
        for k in range(K_MAX):
            order = list(range(len(links)))
            rng.shuffle(order)
            f.write(f"{k} {rng.uniform(0.8, 1.2)!r} " + " ".join(map(str, order)) + "\n")


if __name__ == "__main__":
    main(Path(sys.argv[1]))
