Two-stage robust network design with arc disruptions and uncertain demands, as studied by
[Flambard, Arslan and Detienne (2026)](https://doi.org/10.1287/ijoc.2025.1491). The problem was introduced by
[Ayoub and Poss (2016)](https://doi.org/10.1007/s10287-016-0249-2). The networks come from
[SNDlib](https://doi.org/10.1002/net.20371), as provided in the [authors' repository](https://github.com/INFORMSJoC/2025.1491).

## Problem definition

Capacities $x_a$ are installed on the directed arcs $a = (o_a, t_a) \in A$ at unit cost $c_a$ in the first stage. Then up to $\Gamma$
arcs lose (part of) their capacity ($\gamma_a$) and up to $\Delta$ demands deviate ($\delta_k$). In the second
stage, every commodity $k$ must route $\bar d_k + \hat d_k \delta_k$ units from $s_k$ to $t_k$:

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

The second stage is a feasibility problem, so complete recourse does not hold. The first-stage decisions are the
capacities $x$; the flows $y$ are second-stage.

## Models

### `uncertain_rhs_and_technology_matrix`

The problem above: the disruptions $\gamma$ enter the coefficients of $x$ in the capacity constraints (technology
matrix), and the demand deviations $\delta$ enter the right-hand sides of the flow-conservation constraints.

## Instances

The networks come from SNDlib, as provided in the authors' repository (`data/`); `giul39_5` is the subgraph of
`giul39` induced by 5 nodes. Instance `<network>_K<K>` keeps the $K$ demands of largest value. The transformations
follow `src/network_data.jl` and `src/network_framework.jl` of the authors' repository (commit `a2fba17`):
- each SNDlib link `( i j )` becomes one directed arc $i \to j$, without the reverse arc, even though SNDlib links are
  usually undirected;
- only the first module of each link is used, and pre-installed capacities and routing costs are ignored;
- $c_a$ = (module cost / module capacity), rounded to 5 decimals;
- the $K$ demands with the largest values are kept, with $\hat d_k = 0.4\,\bar d_k$;
- $\Gamma$ and $\Delta$ are capped at the number of arcs and commodities.

Uncertainty sets `disruption_demand-G<Gamma>-D<Delta>`: $\Gamma \in \{0, 1, 1.5\}$ and
$\Delta \in \{1, 1.5, \dots, 4.5\}$ ($\Delta = 1$ for `giul39_5`). The sets with $\Gamma = 0$ of `janos-us_K20` to
`janos-us_K50` correspond to the instances of Ayoub and Poss (2016) for their integer budgets; their `sun` and
`giul39` instances differ, and their data are not available.
