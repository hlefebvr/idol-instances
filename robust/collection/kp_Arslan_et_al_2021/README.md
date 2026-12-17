Two-stage robust knapsack problem with repair and outsourcing, from
[Arslan and Detienne (2022)](https://doi.org/10.1287/ijoc.2021.1061), *Decomposition-based approaches for a class of
two-stage robust binary optimization problems*, INFORMS Journal on Computing 34(2):857-871, Section 4.1
([preprint](https://optimization-online.org/wp-content/uploads/2019/07/7301.pdf)).

## Problem definition

Each item $i \in I$ has a weight $c_i$, a nominal profit $\bar p_i$, a maximum profit degradation $\hat p_i$, a repair
weight $t_i$ and an outsourcing cost $f_i$; $C$ is the capacity. In the first stage, $x_i \in \{0,1\}$ decides to
produce item $i$. Once the degradations $\xi$ are revealed, every selected item is, in the second stage, either

1. produced as is ($y_i = 1$, $r_i = 0$), using $c_i$ units of capacity, with the degraded profit $\bar p_i - \hat p_i\xi_i$;
2. repaired ($y_i = r_i = 1$), using $c_i + t_i$ units of capacity, with the nominal profit $\bar p_i$;
3. outsourced ($y_i = r_i = 0$), using no capacity, with the profit $\bar p_i - f_i$.

Selected items cannot be dropped. The problem is equation (43) of the paper:

```math
\min_{x\in\{0,1\}^{I}} \ \sum_{i\in I} (f_i - \bar p_i) x_i
+ \max_{\xi\in\Xi} \ \min_{(y, r)\in Y(x)} \ \sum_{i\in I} (\hat p_i \xi_i - f_i) y_i - \hat p_i \xi_i r_i,
```

```math
Y(x) = \left\{ (y, r) \in \{0,1\}^{I} \times \{0,1\}^{I} : \textstyle\sum_{i\in I} c_i y_i + t_i r_i \le C, \
y_i \le x_i, \ r_i \le y_i \ (i \in I) \right\},
\qquad
\Xi = \left\{ \xi \in [0,1]^{I} : \textstyle\sum_{i\in I} \xi_i \le \Gamma \right\}.
```

The objective is the negated profit, so the optimal value is minus the worst-case profit. The second stage always
has a feasible solution ($y = r = 0$).

## Models

### `uncertain_obj`

The problem above, equation (43) of the paper. The degradations enter the objective, as coefficients of $y$ and $r$.

## Instances

These are the 504 instances of the authors: $I \in \{20, 30, \dots, 80\}$; categories UN, WC, ASC and SC;
$h \in \{40, 80\}$; $\delta \in \{0.1, 0.5, 1\}$; and three budgets $\Gamma \in \{0.1 I, 0.15 I, 0.2 I\}$. The file
names `RKP_<category>_n<I>_R1000_H100_h<h>_dev<Γ/I>_d<δ>` are the authors'. Each file has its own item data.

The raw files store `I C Γ` on the first line, then one line `p̄ p̂ t c f` per item.

Uncertainty sets: the paper's budget of an instance is the $\Gamma$ of its file: `budgeted-<0.1 I>`, `budgeted-<0.15 I>` or
`budgeted-<0.2 I>`, possibly fractional, e.g. `budgeted-4.5`. The library adds the budgets
$\Gamma \in \{1, 2, 3, 4, \operatorname{round}(I/2), \operatorname{round}(\sqrt{I})\}$ to every instance; when two
budgets coincide, there is a single file.
