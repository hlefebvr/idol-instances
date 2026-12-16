Resource allocation problem (RAP) with uncertain demands, from
[Lefebvre, Malaguti and Monaci (2025)](https://doi.org/10.1007/s10107-025-02311-3). The deterministic problem is due to
[Luedtke (2010)](https://doi.org/10.1007/978-3-642-13036-6_21). The raw data files are those of the
[authors' repository](https://github.com/hlefebvr/AD-convex-adjustable-robust-optimization) (`RAP/data`).

## Model

The paper considers a convex variant with congestion, $\sum_j y_{ij} + b_i(\sum_j y_{ij})^2 \le x_i$.
This collection uses its linear version ($b_i = 0$):

```math
\begin{align}
\min_{x\ge 0} \ & \sum_{i\in I} c_i x_i \quad \text{s.t. for all } \xi\in U, \text{ there exists } y\ge 0 \text{ such that} \\
& \sum_{j\in J} y_{ij} \le x_i, \quad i\in I, \\
& \sum_{i\in I} \mu_{ij} y_{ij} \ge \bar d_j + \tilde d_j \xi_j, \quad j\in J.
\end{align}
```

Instances `rap_S<|I|>_C<|J|>_<k>_r25` and `_r50` use $\tilde d_j = 0.25\,\bar d_j$ and $\tilde d_j = 0.5\,\bar d_j$, respectively.
Uncertainty sets, with $\Gamma = \lfloor p|J| \rfloor$, $p\in\{0.1, 0.2, 0.3\}$:
- `budgeted-<Gamma>.mps`: $\{\xi\in[0,1]^{|J|} : \sum_j \xi_j \le \Gamma\}$;
- `knapsack-<Gamma>.lp`: $\{\xi\in[0,1]^{|J|} : \sum_j \tilde d_j \xi_j \le \lceil \Gamma \sum_j \tilde d_j / |J| \rceil\}$.

## Provenance

The model is the second stage of the paper's RAP without congestion. In the paper, congestion makes the resource
constraints convex. The first stage buys the capacities $x$; the second stage allocates $y$ and has no cost.
Feasibility is not guaranteed for every $x$, so the problem does not have complete recourse.

The setup follows the authors' code, [`RAP/experiments/run_all.sh`](https://github.com/hlefebvr/AD-convex-adjustable-robust-optimization),
commit `d249897`:
- $\tilde d_j \in \{0.25, 0.50\}\,\bar d_j$;
- $\Gamma = \lfloor p |J| \rfloor$ with $p \in \{0.10, 0.20, 0.30\}$;
- the budgeted set $\{\xi \in [0,1]^{|J|} : \sum_j \xi_j \le \Gamma\}$.

Differences:
- The **knapsack sets are additions of this library**; the authors' code uses only the budgeted set.
- The repository has 10 instances for each of $|I| \in \{10, 15, 20\}$ and $|J| \in \{20, 30, 40\}$. The library
  includes only $|J| \in \{20, 30\}$.
- The thesis version of this study (Lefebvre, 2023, Section 7.3.2) used $\tilde d_j \in \{0.05, 0.10\}\,\bar d_j$,
  $p \in \{0.05, 0.10, 0.20\}$, and sizes $(10,20)$, $(10,30)$, $(15,30)$, $(15,40)$, $(20,40)$, $(20,50)$.

These choices were not checked against the published article, which could not be retrieved during the 2026 audit.
