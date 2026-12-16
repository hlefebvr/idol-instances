Two-stage robust network design with arc disruptions and uncertain demands, as studied by
[Flambard, Arslan and Detienne (2026)](https://doi.org/10.1287/ijoc.2025.1491). The problem was introduced by
[Ayoub and Poss (2016)](https://doi.org/10.1007/s10287-016-0249-2). The networks come from
[SNDlib](https://doi.org/10.1002/net.20371), as provided in the [authors' repository](https://github.com/INFORMSJoC/2025.1491).

## Model

Each link of the SNDlib file is a directed arc $a = (o_a, t_a)$. Its unit capacity cost $c_a$ is the cost of its first
module divided by the module's capacity, rounded to 5 digits. Instance `<network>_K<K>` keeps the $K$ demands of
largest value. Commodity $k$ routes $\bar d_k + \hat d_k \delta_k$ units from $s_k$ to $t_k$, with $\hat d_k = 0.4 \bar d_k$.

```math
\begin{align}
\min_{x\ge 0} \ & \sum_{a\in A} c_a x_a \quad \text{s.t. for all } (\gamma,\delta)\in U, \text{ there exists } y\ge 0 \text{ such that} \\
& \sum_{a : t_a = v} y_{ka} - \sum_{a : o_a = v} y_{ka} = \begin{cases} \bar d_k + \hat d_k\delta_k & \text{if } v = t_k \\ -\bar d_k - \hat d_k\delta_k & \text{if } v = s_k \\ 0 & \text{otherwise} \end{cases} \quad k\in K, v\in V, \\
& \sum_{k\in K} y_{ka} \le x_a (1 - \gamma_a), \quad a\in A,
\end{align}
```

with

```math
U = \left\{ (\gamma,\delta)\in[0,1]^{|A|}\times[0,1]^{|K|} : \sum_{a\in A}\gamma_a \le \Gamma, \ \sum_{k\in K}\delta_k \le \Delta \right\}.
```

The second stage is a feasibility problem, so complete recourse does not hold.

## Transformations of the SNDlib data

These follow `src/network_data.jl` and `src/network_framework.jl` of the authors' repository (commit `a2fba17`):
- each SNDlib link `( i j )` becomes one directed arc $i \to j$, without the reverse arc, even though SNDlib links are
  usually undirected;
- only the first module of each link is used, and pre-installed capacities and routing costs are ignored;
- $c_a$ = (module cost / module capacity), rounded to 5 decimals;
- the $K$ demands with the largest values are kept, with $\hat d_k = 0.4\,\bar d_k$;
- $\Gamma$ and $\Delta$ are capped at the number of arcs and commodities.

The first-stage decisions are the capacities $x$; the flows $y$ are second-stage.
