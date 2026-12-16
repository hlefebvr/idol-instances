Capacitated facility location with facility disruptions, as studied in Section 5.2 of
[Subramanyam (2022)](https://doi.org/10.1007/s11081-022-09710-x). The instances are those of
[Cheng, Adulyasak and Rousseau (2021)](https://doi.org/10.1016/j.omega.2021.102429), without demand uncertainty.
The data are processed as in the [author's code](https://github.com/Subramanyam-Lab/RobustOptLagrangianDual.jl)
(`src/facility.jl`):
- the demand $h_i$ is column 4 divided by $10^5$;
- $c_j$ and $C_j$ are columns 5 and 6;
- $d_{ij}$ is the haversine distance in miles between customer $i$ and facility $j$;
- $p_i = \max_{ij} d_{ij}$.

These instances share their raw data with [`cflp_Cheng_et_al_2021`](../cflp_Cheng_et_al_2021), which processes it differently.

## Model

```math
\begin{align}
\min_{x\in\{0,1\}^{|J|}} \ & \sum_{j\in J} c_j x_j + \max_{\xi\in U} \ \min_{(y,u)\ge 0} \ \sum_{i\in I}\sum_{j\in J} d_{ij} y_{ij} + \sum_{i\in I} p_i u_i \\
\text{s.t.} \ & \sum_{j\in J} y_{ij} + u_i \ge h_i, \quad i\in I, \\
& \sum_{i\in I} y_{ij} \le C_j x_j, \quad j\in J, \\
& \xi_j = 1 \implies \sum_{i\in I} y_{ij} = 0, \quad j\in J,
\end{align}
```

with $U = \{\xi\in\{0,1\}^{|J|} : \sum_j \xi_j \le k\}$ and $k\in\{1,2,3,4\}$ (`budgeted-<k>.mps`).
The indicator constraint is modeled in two ways:
- `uncertain_rhs`: $\sum_{i} y_{ij} \le C_j (1 - \xi_j)$;
- `uncertain_technology_matrix`: the capacity constraint becomes $\sum_{i} y_{ij} \le C_j x_j (1 - \xi_j)$.
