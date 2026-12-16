Adjustable robust multiple knapsack problem with uncertain weights, from
[Lefebvre, Malaguti and Monaci (2024)](https://doi.org/10.1287/ijoc.2022.0086) (Section 5.3 of the
[thesis of H. Lefebvre](https://amsdottorato.unibo.it/10676/1/LEFEBVRE_HENRI_2023.pdf)).

## Problem

There are $n$ items with profits $p_j$ and nominal weights $w_j$, and $K$ identical knapsacks of capacity $C$.
- **First stage.** Each item is assigned to exactly one knapsack: $x_{jk} \in \{0, 1\}$.
- **Uncertainty.** At most $\Gamma$ items deviate: $u \in \{0,1\}^n$, $\sum_j u_j \le \Gamma$ (`budgeted-<Gamma>.mps`).
- **Second stage.** In each knapsack, a subset of the items assigned to it is packed: $y_{jk} \le x_{jk}$, with $y$
  binary. A packed deviating item is accounted for by $z_{jk} \in \{0,1\}$.

The objective maximizes the profit of the packed items, written as the minimization of $-\sum_{j,k} p_j y_{jk}$:

```math
\sum_j \big( w_j y_{jk} + \omega_j z_{jk} \big) \le C \ (k = 1, \dots, K), \qquad z_{jk} \ge y_{jk} + u_j - 1 .
```

Only the lower McCormick inequality is written; the others ($z \le y$, $z \le u$) are not needed. $z$ has no cost
and only appears with nonnegative coefficients in the capacity constraints, so at an optimum $z_{jk} = y_{jk} u_j$.

## Weight convention and models

Each raw file gives, for every item, $w_j$ and $\bar w_j = \lfloor w_j (1 + \delta_j) \rfloor$. The uncertainty
increases the weight of a deviating item, but there are two readings of $\bar w_j$, hence two models.

| Model | Coefficient $\omega_j$ of $z_{jk}$ | Weight of a deviating item | Source |
|---|---|---|---|
| `uncertain_rhs` | $\bar w_j$ | $w_j + \bar w_j$ | the authors' experiment code |
| `uncertain_rhs_paper_weights` | $\bar w_j - w_j \ (\ge 0)$ | $\bar w_j$ | the paper's model ($\tilde w_j = \bar w_j - w_j$) |

The results of the paper's experiments were obtained with the first convention.

## Instances

There are 210 instances, `instance_mkp_N<n>_K<K>_H<100 H>_A<100 alpha>__<k>`. The parameters $H \in \{0.1, 1\}$ and
$\alpha \in \{0.25, 0.5, 0.75\}$ drive the deviations and the capacity, as in the paper.

| $n$ | $K$ | Instances | Source |
|---|---|---|---|
| 10, 15 | 2, 3, 4 | 180 | the [public repository](https://github.com/hlefebvr/AC_AdjustableRobustOptimizationWithDiscreteUncertainty), commit `807c096` |
| 5 | 2 | 30 | the authors' private experiment repository |

The data of the 180 public instances are identical to the library's. The library's files add a third header field
(the number of weight values, 2).

The paper (and the thesis) reports $n \in \{10, 15\}$ and $\Gamma \in \{1, 2, 3, 4\}$. The budgets
$\operatorname{round}(n/2)$ and $\operatorname{round}(\sqrt n)$ are additions of the library; equal budgets share a
single file.
