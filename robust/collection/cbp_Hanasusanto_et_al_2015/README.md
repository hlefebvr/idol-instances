Two-stage robust capital budgeting with uncertain costs and profits, introduced by
[Hanasusanto, Kuhn and Wiesemann (2015)](https://doi.org/10.1287/opre.2015.1392) (Section 4.3) and also used by
[Subramanyam, Gounaris and Wiesemann (2020)](https://doi.org/10.1007/s12532-019-00174-2) (Section 4.2). The variant
with loans is the collection `cbpl_Subramanyam_et_al_2020`, with the same instances.

## Problem definition

A company invests in project $i \in \{1, \dots, N\}$ either now ($x_i = 1$) or after observing the risk factors
$u$ ($y_i = 1$), in which case it earns only a fraction $\theta = 0.8$ of the profit. Costs and profits follow the
factor models

```math
c_i(u) = \Big(1 + \tfrac{1}{2}\Phi_i^\top u\Big) c^0_i, \qquad r_i(u) = \Big(1 + \tfrac{1}{2}\Psi_i^\top u\Big) r^0_i,
\qquad u \in [-1, 1]^4,
```

and the investments must fit the budget $B$:

```math
\max_{x \in \{0,1\}^N} \ \min_{u \in [-1,1]^4} \ \max_{y \in \{0,1\}^N}
\Big\{ r(u)^\top (x + \theta y) \ : \ c(u)^\top (x + y) \le B, \ x + y \le e \Big\}.
```

## Models

### `uncertain_obj_and_matrix`

The problem above, written as a minimization (the objective is negated). The uncertainty enters the objective
($r(u)$) and the coefficients of $x$ and $y$ in the budget constraint ($c(u)$).

## Instances

20 instances per $N \in \{5, 10, \dots, 30\}$, `cbp_N<N>_<k>`, generated as in Hanasusanto et al. (2015): $c^0$
uniform on $[0, 10]^N$, $r^0 = c^0 / 5$, $B = e^\top c^0 / 2$, and the rows $\Phi_i$, $\Psi_i$ of the factor
loading matrices uniform on the unit simplex of $\mathbb{R}^4$. The papers publish neither instances nor seeds; the
library's instances are drawn with `std::mt19937` (seed 0), the simplex rows by normalizing four independent
$\mathrm{Exp}(1)$ draws.

Uncertainty set: the box $[-1, 1]^4$ (`box-l-1-u1.mps`), parameters `u_0`, ..., `u_3`.
