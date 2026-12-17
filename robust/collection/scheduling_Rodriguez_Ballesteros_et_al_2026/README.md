Two-stage robust single-machine scheduling with uncertain start-time dependent costs, from
[Rodríguez-Ballesteros et al. (2026)](https://arxiv.org/abs/2604.15161) (Computers & Operations Research 196, 107637).
The 160 instances are those of the
[authors' repository](https://github.com/soofiarodriguez/Robust-Scheduling-Uncertainty) (`Instances.zip`,
commit `71f2d9f`): 20 instances for each number of activities $n \in \{5, 10, \dots, 40\}$.

## Model

Activities $j \in J = \{0, \dots, n-1\}$ have durations $d_j$, and starting $j$ at period $t \in \{0, \dots, T-1\}$
costs $c_{jt} = \bar c_{jt} + \hat c_{jt} u_{jt}$. The order of the activities is decided in the first stage; the start
times are decided once the costs are known:

```math
\begin{align}
\min_{y \in Y} \ \max_{u \in U} \ \min_{x \in X(y)} \ \sum_{j \in J} \sum_{t=0}^{T-1} (\bar c_{jt} + \hat c_{jt} u_{jt})\, x_{jt},
\end{align}
```

where
```math
\begin{align}
Y &= \{ y \in \{0,1\}^{J \times J,\ i \ne j} : y_{ij} + y_{ji} = 1,\ y_{ij} + y_{jk} \le 1 + y_{ik} \}, \\
X(y) &= \Big\{ x \in \{0,1\}^{J \times T} : \sum_{t} x_{jt} = 1 \ \forall j,\
  \sum_{s \ge t} x_{is} + \sum_{s \le t + d_i - 1} x_{js} \le 2 - y_{ij} \ \forall i \ne j,\ t \Big\}.
\end{align}
```

The precedence rows are those of the paper, written for all pairs with the right-hand side $2 - y_{ij}$ (redundant
when $y_{ij} = 0$). As in the paper, an activity may end after $T - 1$ (no completion constraint).

The data files give $d_j$, $\bar c_{jt}$ (`Nominal cost`) and $\hat c_{jt}$ (`Max. deviation cost`); $T$ is the number
of columns, $\lfloor 1.2 \sum_j d_j \rfloor$. Since $T \ge \sum_j d_j$, every order admits a schedule: the recourse is
relatively complete.

## Models

- `time_indexed` (the paper's formulation): the precedence rows use cumulative variables
  $X_{jt} = \sum_{s \le t} x_{js}$, i.e. $X_{j,\min(t+d_i-1,\,T-1)} - X_{i,t-1} + y_{ij} \le 1$ (with $X_{i,-1} = 0$),
  which is the same polytope in $x$ with three nonzeros per row. The second-stage variables $x$ and $X$ are
  **continuous**: for a fixed order, the recourse polytope is integral (Lemma 3 of the paper), so the optimal value is
  unchanged. This model has $n(n-1)T$ precedence rows (about 254,000 for $n = 40$).
- `start_time_big_m` (equivalent): start times $S_j = \sum_t t\, x_{jt}$ and
  $S_j - S_i \ge d_i - (T - 1 + d_i)(1 - y_{ij})$, with **binary** $x$. It has $n(n-1)$ precedence rows, but a much
  weaker linear relaxation, and is exact only with binary $x$.

The variables are `y_<i>_<j>` (first stage), `x_<j>_<t>`, `X_<j>_<t>`, `S_<j>` (second stage); the uncertain
parameter of $\hat c_{jt}$ is `u_<j>_<t>`.

## Uncertainty sets

```math
U_C(\Gamma) = \Big\{ u \in [0,1]^{J \times T} : \sum_{j,t} u_{jt} \le \Gamma \Big\}, \qquad
U_D(\Gamma) = U_C(\Gamma) \cap \{0,1\}^{J \times T},
```

in `continuous_budgeted-<Gamma>.mps` and `discrete_budgeted-<Gamma>.mps`. In a two-stage problem the two sets are not
equivalent: the adversary may spread fractional deviations over the cells used by several schedules. The budget is
$\Gamma = \lceil u\, n \rceil$ for the uncertainty levels $u$ of the paper, and only these settings are included:

| $n$ | continuous (compact formulation) | discrete (iterative discrete method) |
|---|---|---|
| 5 | | $u \in \{20, 30\}\%$: $\Gamma \in \{1, 2\}$ |
| 10 | | $u \in \{20, 30\}\%$: $\Gamma \in \{2, 3\}$ |
| 15 | $u \in \{30, 50, 70\}\%$: $\Gamma \in \{5, 8, 11\}$ | $u \in \{20, 30\}\%$: $\Gamma \in \{3, 5\}$ |
| 20 | $u \in \{30, 50, 70\}\%$: $\Gamma \in \{6, 10, 14\}$ | |
| 25 | $u \in \{10, 20, 30, 50\}\%$: $\Gamma \in \{3, 5, 8, 13\}$ | |
| 30 | $u \in \{10, 20, 30\}\%$: $\Gamma \in \{3, 6, 9\}$ | |
| 35 | $u \in \{10, 20\}\%$: $\Gamma \in \{4, 7\}$ | |
| 40 | $u \in \{10, 20\}\%$: $\Gamma \in \{4, 8\}$ | |

## Validation and reference values

- For the 20 instances with $n = 5$ and the discrete sets, the exact robust value was computed by enumeration: all
  120 orders and, for each, all scenarios of $U_D(\Gamma)$ supported on cells used by one of its schedules. The
  averages, 47.75 ($\Gamma = 1$) and 49.80 ($\Gamma = 2$), coincide with Table 5 of the paper, where all 20 instances
  are solved to optimality. These values are in `robust/results/best_known.csv` (origin `computed`, both models).
- Solving `model.mps` of both models as a single-level MIP (the nominal problem, $\Gamma = 0$) gives the enumerated
  nominal optimum for all 20 instances with $n = 5$.
- For 69 fixed orders (all $n = 5$ instances and three $n = 10$ instances) and random fractional costs, the linear
  relaxation of `time_indexed` with $y$ fixed is integral and equals the enumerated best schedule (Lemma 3).
- The paper reports only averages over the 20 instances of each configuration (Tables 2, 3, 5, 6, 8, 9); they are
  not per-instance values and are not recorded as reference values.

## License

The authors' repository has no license file, so the terms of redistribution are not stated. The data are converted
to the library's format without changing their content, with attribution to the source above.
