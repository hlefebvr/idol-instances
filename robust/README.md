# Robust Instances

This folder contains robust problem instances — static, two-stage, and robust bilevel problems with a wait-and-see
follower — in the file format read by [idol](https://henrilefebvre.com/idol).
They can be browsed on the [website](https://henrilefebvre.com/idol-instances/).

```
robust/
├── collection/<collection>/            one folder per paper and problem, named <problem>_<authors>_<year>
│   ├── README.md                       description of the models
│   ├── collection.toml                 metadata: references, provenance, complete recourse, ...
│   └── <instance>/
│       ├── models/<model>/             e.g. uncertain_rhs, uncertain_technology_matrix, uncertain_obj
│       │   ├── model.mps               deterministic model
│       │   ├── stages.aux              second-stage variables and constraints, follower objective (not for static problems)
│       │   ├── uncertainty.par         where the uncertain parameters enter the model (@RHS, @OBJ, @MAT)
│       │   └── [dual_bounds.txt]       valid big-M values for the KKT reformulation of the second stage (when available)
│       └── uncertainty_sets/
│           ├── budgeted-<Gamma>.mps    generic budgeted sets
│           ├── box-l<lb>-u<ub>.mps     generic box sets
│           └── <name>.lp               instance-specific sets
├── generate/<collection>/              generators (C++, built against idol main) and their raw data in src/
└── results/best_known.csv              best known objective values and statuses
```

Any model of an instance can be combined with any of its uncertainty sets. The class of a model is
- **static** if there is no `stages.aux` file,
- **two-stage** if the follower objective in `stages.aux` is zero,
- **wait-and-see** otherwise.

## Naming conventions

- Collections: `<problem>_<authors>_<year>`, where `<problem>` is a short name of the problem, e.g.
  `uflp_Cheng_et_al_2021`, `mkp_Lefebvre_Thuerauf_2026`. Each collection belongs to a problem family (`family` and
  `family_name` in its `collection.toml`, e.g. `facility_location`, `knapsack`).
- Instances keep their name from the paper when they are exactly the instances of the paper. Otherwise, they are named
  `<problem>_<KEY><value>_..._<index>`, e.g. `cbp_N10_0`.
- Uncertainty sets: `<family>-<parameter>` (e.g. `budgeted-<Gamma>`, `knapsack-<Gamma>`), `box-l<lb>-u<ub>`,
  `<family>-G<Gamma>-D<Delta>` for sets with two budgets (e.g. `disruption_demand-G2-D3`), or a descriptive name.
  Sets that only depend on the dimensions of the instance are `.mps` files; sets that depend on the instance's data
  (e.g. knapsack sets weighted by the deviations) are `.lp` files.

The provenance of each collection (`exact`: the instances of the paper, `reproduced`: generated with the generator of the
paper, `adapted`: generated with an adapted generator) is given in its `collection.toml`.

## Regenerating the collections

```shell
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
robust/generate/generate_all.sh build                       # all collections
robust/generate/generate_all.sh build robust/collection kp_Arslan_et_al_2021  # one collection
```

## Indexing and website

```shell
python3 scripts/indexer.py --strict        # checks the collections and computes the statistics (Python >= 3.11)
python3 scripts/build_site.py --out _site  # builds the website and the archives
```

The website is deployed to GitHub Pages by `.github/workflows/pages.yml` on every push to `main`.
