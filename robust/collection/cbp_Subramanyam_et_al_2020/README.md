This set of instances is taken from the paper by [Subramanyam et al. (2020)](https://doi.org/10.1007/s12532-019-00174-2) on
K-adaptability for two-stage robust mixed-integer problems (Sections 4.2 and 4.3). The capital budgeting problem was
introduced by [Hanasusanto et al. (2015)](https://doi.org/10.1287/opre.2015.1392).

## Models

A company invests in project $i$ either now ($x_i = 1$) or after observing the risk factors $u$ ($y_i = 1$), in which
case it only earns a fraction $\kappa = 0.8$ of the profit. Costs and profits follow the factor models

```math
c_i(u) = \left(1 + \tfrac{1}{2}\Phi_i^\top u\right)c^0_i, \qquad r_i(u) = \left(1 + \tfrac{1}{2}\Psi_i^\top u\right)r^0_i,
\qquad u \in [-1,1]^4,
```

with $c^0$ uniform in $[0,10]^n$, $r^0 = c^0/5$, $B = e^\top c^0/2$, and rows $\Phi_i$, $\Psi_i$ of the factor
loading matrices uniform on the unit simplex of $\mathbb{R}^4$.

## Instances

The library has 20 instances per $n \in \{5, 10, \dots, 30\}$, while the paper uses 100. They are generated with
`std::mt19937` (seed 0), not with the authors' generator, whose seeds are not reported. The simplex rows are sampled
by normalizing four independent $\mathrm{Exp}(1)$ draws, which gives the same uniform distribution as the authors'
sorted-uniform-spacings method.

**Correction (2026).** Before commit `46adb61f`, the budget constraint used the profits $r^0$ and the objective
used the costs $c^0$. Since $e^\top r^0 = e^\top c^0/5 < B$, the budget constraint never bound. Instances
generated before that commit should not be used. The test `tests/test_cbp.py` guards against this error.

### Without loans (`uncertain_obj_and_matrix`)

```math
\max_{x\in\{0,1\}^n} \ \min_{u\in [-1,1]^4} \ \max_{y\in\{0,1\}^n} \left\{ r(u)^\top (x + \kappa y) \ :\ c(u)^\top (x + y) \le B, \ x + y \le e \right\}.
```

### With loans (`uncertain_obj_and_matrix_loans`)

The company may borrow $x_0 \ge 0$ before and $y_0 \ge 0$ after observing $u$, at unit costs $\lambda = 0.12$ and
$\lambda\mu$ with $\mu = 1.2$:

```math
\max_{x_0 \ge 0, x\in\{0,1\}^n} \ \min_{u\in [-1,1]^4} \ \max_{y_0\ge 0, y\in\{0,1\}^n} \left\{ r(u)^\top (x + \kappa y) - \lambda(x_0 + \mu y_0) \ :\
c(u)^\top x \le B + x_0, \ c(u)^\top (x + y) \le B + x_0 + y_0, \ x + y \le e \right\}.
```

Both problems are written as minimization problems in the files (the objective is negated).
