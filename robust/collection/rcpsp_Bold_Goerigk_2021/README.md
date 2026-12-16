Two-stage robust resource-constrained project scheduling problem with uncertain activity durations, from
[Bold and Goerigk (2021)](https://doi.org/10.1016/j.cor.2021.105232). The problem was introduced by
[Bruni et al. (2017)](https://doi.org/10.1016/j.omega.2016.09.009), and both papers use the same instances.
These are the 480 single-mode j30 instances of [PSPLIB](https://doi.org/10.1016/S0377-2217(96)00170-1).
Activities $0$ and $n+1$ are the dummy source and sink.

## Model

```math
\begin{align}
\min_{y, f} \ & \max_{u\in U} \ \min_{S\ge 0} \ S_{n+1} \\
\text{s.t.} \ & y_{ij} = 1, \quad (i,j)\in E, \\
& f_{ijk} \le R_k y_{ij}, \quad i\ne j,\ k\in K, \\
& \sum_{i} f_{ijk} = r_{jk}, \quad j \ne 0, \qquad \sum_{j} f_{ijk} = r_{ik}, \quad i\ne n+1, \\
& S_j - S_i \ge \theta_i + \hat\theta_i u_i - M(1 - y_{ij}), \quad i\ne j, \\
& y_{ij}\in\{0,1\}, \ f_{ijk}\ge 0,
\end{align}
```

where:
- $E$ are the precedences of the project;
- $r_{0k} = r_{n+1,k} = R_k$;
- $\hat\theta_i = \lceil \theta_i/2 \rceil$;
- $M = \sum_i (\theta_i + \hat\theta_i)$;
- $U = \{u\in[0,1]^n : \sum_i u_i \le \Gamma\}$ with $\Gamma\in\{3,5,7\}$ (`budgeted-<Gamma>.mps`).

The uncertain parameter of activity $i$ ($1\le i\le n$) is `u_<i-1>`.
