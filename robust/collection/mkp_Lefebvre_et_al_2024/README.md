Adjustable robust multiple knapsack problem with uncertain weights, from
[Lefebvre, Malaguti and Monaci (2024)](https://doi.org/10.1287/ijoc.2022.0086) (Section 5.3 of the
[thesis of H. Lefebvre](https://amsdottorato.unibo.it/10676/1/LEFEBVRE_HENRI_2023.pdf)).

## Problem definition

There are $n$ items with profits $p_j$, nominal weights $w_j$ and worst-case weights $\bar w_j \ge w_j$, and $K$
identical knapsacks of capacity $C$. In the first stage, each item is assigned to exactly one knapsack. Then, at most
$\Gamma$ items deviate, and a deviating item weighs $\bar w_j$ instead of $w_j$. In the second stage, a subset of the
items assigned to each knapsack is packed so as to maximize the profit:

```math
\max_{x \in X} \ \min_{u \in U} \ \max_{y \in \{0,1\}^{n \times K}} \Big\{ \sum_{j,k} p_j y_{jk} \ : \
\sum_j \big( w_j + (\bar w_j - w_j) u_j \big) y_{jk} \le C \ (k = 1, \dots, K), \ y \le x \Big\},
```

where $X = \{ x \in \{0,1\}^{n \times K} : \sum_k x_{jk} = 1, \ j = 1, \dots, n \}$ and
$U = \{ u \in \{0,1\}^n : \sum_j u_j \le \Gamma \}$.

## Models

### `uncertain_rhs`

The product $u_j y_{jk}$ is linearized by a binary second-stage variable $z_{jk}$, which moves the uncertainty to
the right-hand side:

```math
\min_{x \in X} \ \max_{u \in U} \ \min_{y, z \in \{0,1\}^{n \times K}} \Big\{ -\sum_{j,k} p_j y_{jk} \ : \
\sum_j \big( w_j y_{jk} + (\bar w_j - w_j) z_{jk} \big) \le C, \ z_{jk} \ge y_{jk} + u_j - 1, \ y \le x \Big\}.
```

Only the lower McCormick inequality is needed: $z$ has no cost and nonnegative coefficients in the capacity
constraints, so $z_{jk} = y_{jk} u_j$ at an optimum.

## Instances

There are 210 instances, `instance_mkp_N<n>_K<K>_H<100 H>_A<100 alpha>__<k>`, generated as in Section 5.6.2 of the
thesis: $p_j$ and $w_j$ uniform on $\{1, \dots, 1000\}$, $\bar w_j = w_j (1 + \delta_j)$ rounded with $\delta_j$
uniform on $[0, H]$, $H \in \{0.1, 1\}$, and $C = \alpha \sum_j w_j$ with $\alpha \in \{0.25, 0.5, 0.75\}$. Each raw
file gives $p_j$, $w_j$ and $\bar w_j$.

| $n$ | $K$ | Instances | Source |
|---|---|---|---|
| 10, 15 | 2, 3, 4 | 180 | the [public repository](https://github.com/hlefebvr/AC_AdjustableRobustOptimizationWithDiscreteUncertainty), commit `807c096` |
| 5 | 2 | 30 | the authors' experiment repository (not reported in the paper) |

Uncertainty sets `budgeted-<Gamma>`: $\Gamma \in \{1, 2, 3, 4\}$ as in the paper, plus $\operatorname{round}(n/2)$
and $\operatorname{round}(\sqrt n)$; equal budgets share a single file.
