Two-stage robust capacitated facility location with facility disruptions, as studied in Section 5.2 of
[Subramanyam (2022)](https://doi.org/10.1007/s11081-022-09710-x), on the instances of
[Cheng, Adulyasak and Rousseau (2021)](https://doi.org/10.1016/j.omega.2021.102429) without demand uncertainty.

## Problem definition

Facilities $j \in J$ (fixed cost $c_j$, capacity $C_j$) are opened in the first stage, $x_j \in \{0, 1\}$. Then at
most $k$ facilities are disrupted ($\xi_j = 1$), and the demands $h_i$ of the customers $i \in I$ are served from
the open, non-disrupted facilities at unit cost $d_{ij}$, or left unmet at unit penalty $p_i$:

```math
\begin{align}
\min_{x\in\{0,1\}^{J}} \ & \sum_{j\in J} c_j x_j + \max_{\xi\in U} \ \min_{(y,u)\ge 0} \ \sum_{i\in I}\sum_{j\in J} d_{ij} y_{ij} + \sum_{i\in I} p_i u_i \\
\text{s.t.} \ & \sum_{j\in J} y_{ij} + u_i \ge h_i, \quad i\in I, \\
& \sum_{i\in I} y_{ij} \le C_j x_j, \quad j\in J, \\
& \xi_j = 1 \implies \sum_{i\in I} y_{ij} = 0, \quad j\in J,
\end{align}
```

with $U = \{\xi\in\{0,1\}^{J} : \sum_j \xi_j \le k\}$. Unmet demand makes the recourse complete.

## Models

The indicator constraint is written in two ways, which describe the same second-stage feasible sets for binary $x$
and $\xi$.

### `uncertain_rhs`

The disruptions enter the right-hand side, in addition to the capacity constraints $\sum_i y_{ij} \le C_j x_j$:

```math
\sum_{i\in I} y_{ij} \le C_j (1 - \xi_j), \quad j \in J.
```

### `uncertain_technology_matrix`

The disruptions enter the coefficients of $x$ in the capacity constraints:

```math
\sum_{i\in I} y_{ij} \le C_j x_j (1 - \xi_j), \quad j \in J.
```

## Instances

The raw files `Cap_F<F>_C<C>.txt` of Cheng, Adulyasak and Rousseau, processed as in the
[author's code](https://github.com/Subramanyam-Lab/RobustOptLagrangianDual.jl) (`src/facility.jl`,
`omega_paper = true`):
- the demand $h_i$ is column 4 divided by $10^5$;
- $c_j$ and $C_j$ are columns 5 and 6;
- $d_{ij}$ is the haversine distance in miles between customer $i$ and facility $j$;
- $p_i = \max_{ij} d_{ij}$.

These raw files are shared with [`cflp_Cheng_et_al_2021`](../cflp_Cheng_et_al_2021), which processes them
differently.

Uncertainty sets `budgeted-<k>`: $k \in \{1, 2, 3, 4\}$.
