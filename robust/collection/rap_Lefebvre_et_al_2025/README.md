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
