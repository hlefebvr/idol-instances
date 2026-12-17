Two-stage robust resource-constrained project scheduling problem with uncertain activity durations, from
[Bold and Goerigk (2021)](https://doi.org/10.1016/j.cor.2021.105232). The problem was introduced by
[Bruni et al. (2017)](https://doi.org/10.1016/j.omega.2016.09.009), and both papers use the same instances.

## Problem definition

The activities $1, \dots, n$ have nominal durations $\theta_i$, deviations $\hat\theta_i$ and resource consumptions
$r_{ik}$ for the resources $k \in K$ of capacities $R_k$; activities $0$ and $n+1$ are the dummy source and sink. In
the first stage, an order $y$ of the activities and resource flows $f$ are chosen; once the durations are known, the
start times $S$ are computed and the makespan $S_{n+1}$ is minimized:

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
- $U = \{u\in[0,1]^n : \sum_i u_i \le \Gamma\}$.

The indices range over $V = \{0, \dots, n+1\}$: $y_{ij}$ and $f_{ijk}$ for $i \ne n+1$, $j \ne 0$, $i \ne j$, and the
start times $S_i$ for $i \in V$. The first-stage decisions are the order $y$ and the resource flows $f$; the second
stage computes the start times $S$. Start times exist if and only if the arcs with $y_{ij} = 1$ form no cycle
(through activities of positive duration). The first-stage constraints do not exclude such cycles, so the second
stage is not feasible for every first-stage decision: there is no (relatively) complete recourse.

## Models

### `uncertain_rhs`

The problem above: the durations $\theta_i + \hat\theta_i u_i$ enter the right-hand sides of the big-M precedence
constraints. The uncertain parameter of activity $i$ ($1\le i\le n$) is `u_<i-1>`.

The model follows `code/basic_model.py` of the [authors' repository](https://github.com/boldm1/two-stage-robust-RCPSP),
commit `94e7bc2`, with three differences that do not change the optimal value:
- the code enumerates the integral scenarios layer by layer ($g = 0, \dots, \Gamma$), whereas the library uses the
  polyhedral set $U$, whose worst case is attained at an integral vertex because $\Gamma$ is an integer;
- the code also defines self-arcs $y_{ii}$, which are forced to 0 for activities of positive duration;
- the code bounds the flows by $R_k + 10^{-4}$, a numerical tolerance.

## Instances

The 480 single-mode j30 instances of [PSPLIB](https://doi.org/10.1016/S0377-2217(96)00170-1), as in both papers.
Uncertainty sets `budgeted-<Gamma>`: $\Gamma \in \{3, 5, 7\}$.
