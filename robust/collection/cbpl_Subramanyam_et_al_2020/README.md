Two-stage robust capital budgeting with loans, from
[Subramanyam, Gounaris and Wiesemann (2020)](https://doi.org/10.1007/s12532-019-00174-2) (Section 4.3). It
generalizes the capital budgeting problem of
[Hanasusanto, Kuhn and Wiesemann (2015)](https://doi.org/10.1287/opre.2015.1392) (collection
`cbp_Hanasusanto_et_al_2015`), with the same instances.

## Problem definition

The data are those of `cbp_Hanasusanto_et_al_2015`: projects $i \in \{1, \dots, N\}$ with costs
$c_i(u) = (1 + \frac{1}{2}\Phi_i^\top u) c^0_i$ and profits $r_i(u) = (1 + \frac{1}{2}\Psi_i^\top u) r^0_i$,
$u \in [-1, 1]^4$, a budget $B$ and a profit fraction $\theta = 0.8$ for late investments. In addition, the company
may borrow $x_0 \ge 0$ before and $y_0 \ge 0$ after observing $u$, at unit costs $\lambda = 0.12$ and $\lambda\mu$
with $\mu = 1.2$:

```math
\max_{x_0 \ge 0,\, x \in \{0,1\}^N} \ \min_{u \in [-1,1]^4} \ \max_{y_0 \ge 0,\, y \in \{0,1\}^N}
\Big\{ r(u)^\top (x + \theta y) - \lambda (x_0 + \mu y_0) \ : \
c(u)^\top x \le B + x_0, \ c(u)^\top (x + y) \le B + x_0 + y_0, \ x + y \le e \Big\}.
```

## Models

### `uncertain_obj_and_matrix_loans`

The problem above, written as a minimization (the objective is negated). The uncertainty enters the objective
($r(u)$) and the coefficients of $x$ and $y$ in both budget constraints ($c(u)$).

## Instances

The 120 instances of `cbp_Hanasusanto_et_al_2015` (20 per $N \in \{5, 10, \dots, 30\}$, `cbp_N<N>_<k>`), as in the
paper, which uses the same instances for both problems.

Uncertainty set: the box $[-1, 1]^4$ (`box-l-1-u1.mps`), parameters `u_0`, ..., `u_3`.
