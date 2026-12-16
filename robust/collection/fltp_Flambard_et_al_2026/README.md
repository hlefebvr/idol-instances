Robust location-transportation problem with warehouse disruptions and uncertain demands, as studied by
[Flambard, Arslan and Detienne (2026)](https://doi.org/10.1287/ijoc.2025.1491). The problem was introduced by
[Zeng and Zhao (2013)](https://doi.org/10.1016/j.orl.2013.05.003). The instances were generated following
[Gabrel et al. (2014)](https://doi.org/10.1016/j.dam.2011.09.015). The raw data files are those of the
[authors' repository](https://github.com/INFORMSJoC/2025.1491) (`data/RCLP_<I>_<J>_<seed>.txt`).

## Model

```math
\begin{align}
\min_{x, z} \ & \sum_{i\in I} (f_i x_i + a_i z_i) + \max_{(\gamma,\delta)\in U} \ \min_{(y,h)\ge 0} \ \sum_{i\in I}\sum_{j\in J} c_{ij} y_{ij} + \bar c \sum_{j\in J} h_j \\
\text{s.t.} \ & z_i \le C_i x_i, \ x_i\in\{0,1\}, \ z_i \ge 0, \quad i\in I, \\
& \sum_{j\in J} y_{ij} \le z_i (1 - \gamma_i), \quad i\in I, \\
& \sum_{i\in I} y_{ij} + h_j \ge \bar d_j + \hat d_j \delta_j, \quad j\in J,
\end{align}
```

where $\bar c = \max_{ij} c_{ij}$ penalizes unmet demand, and

```math
U = \left\{ (\gamma,\delta)\in[0,1]^{|I|}\times[0,1]^{|J|} : \sum_{i\in I}\gamma_i \le \Gamma, \ \sum_{j\in J}\delta_j \le \Delta \right\}.
```

The set `disruption_demand-G<Gamma>-D<Delta>.mps` encodes $U$, with $\gamma$ named `gamma_<i>` and $\delta$ named `delta_<j>`.
