Two-stage robust capacitated facility location with facility disruptions, from
[Cheng, Adulyasak and Rousseau (2021)](https://doi.org/10.1287/ijoo.2021.0054), *Robust facility location under
disruptions*, INFORMS Journal on Optimization 3(3):298-314. It should not be confused with the related paper of the
same authors with demand uncertainty (Omega 103, 2021).

## Problem definition

Facilities $i \in I$ (fixed cost $f_i$, capacity $q_i$) are opened in the first stage: $x_i \in \{0,1\}$. Then at most
$\Gamma$ facilities are disrupted, $u_i = 1$ if facility $i$ is disrupted:

```math
U_\Gamma = \left\{ u \in \{0,1\}^{I} : \textstyle\sum_{i \in I} u_i \le \Gamma \right\}.
```

In the second stage, $y_{ij} \in [0,1]$ is the fraction of the demand $d_j$ of customer $j \in J$ served by
facility $i$ (open and not disrupted, and $\sum_{j \in J} d_j y_{ij} \le q_i$ for every open facility), at unit cost $t_{ij}$, and $z_j \in [0,1]$ is the fraction of
the demand of $j$ that is not met, penalized at $p$ per unit:

```math
\min_{x \in \{0,1\}^{I}} \ \sum_{i \in I} f_i x_i + \max_{u \in U_\Gamma} \ \min_{(y, z) \in Y(x, u)} \
\sum_{i \in I} \sum_{j \in J} d_j t_{ij} y_{ij} + \sum_{j \in J} p\, d_j z_j .
```

Every second-stage feasible set $Y(x, u)$ contains the demand constraints

```math
\sum_{i \in I} y_{ij} + z_j \ge 1 \quad (j \in J), \qquad y \in [0,1]^{I \times J}, \ z \in [0,1]^{J}.
```

Since $y = 0$, $z = e$ is feasible for every $x$ and $u$, the problem has complete recourse.

## Models

The two models describe the same sets $Y(x, u)$ for binary $x$ and $u$, hence have the same optimal value.

### `uncertain_rhs`

The disruptions only enter right-hand sides. The capacity constraint does not depend on $x$; opening is enforced by
separate activation constraints:

```math
\sum_{j \in J} d_j y_{ij} \le q_i, \qquad y_{ij} \le x_i, \qquad y_{ij} \le 1 - u_i \qquad (i \in I, \ j \in J).
```

### `uncertain_technology_matrix`

The disruptions multiply the first-stage decisions in the capacity constraints. There are no separate activation
constraints:

```math
\sum_{j \in J} d_j y_{ij} \le q_i (1 - u_i)\, x_i \qquad (i \in I).
```

Their continuous relaxations differ: in the first model, the capacity is not scaled by $x_i$, while in the second,
there is no constraint $y_{ij} \le x_i$.

## Instances

The raw files `Cap_F<F>_C<C>.txt` are those published by the authors on
[Chun Cheng's website](https://sites.google.com/site/chun123cheng/instances) (folder
[Robust facility location under disruptions: instances and results](https://drive.google.com/drive/folders/1Gy_guJIuLv52ruY89m4Tgrz49FiMspzn)).
Each line lists a city of the 49-city data set: index, longitude, latitude, population, fixed cost $f$ and
capacity $q$. The first $F$ cities are the candidate facilities $i \in I$ and the first $C$ cities are the customers
$j \in J$. The parameters are computed as follows:

- the demand is $d_j = \lfloor 10^{-5} \cdot \text{population}_j \rfloor$;
- the unit transportation cost is $t_{ij} = \lfloor 20 \cdot \lVert (\text{lon}_i, \text{lat}_i) - (\text{lon}_j, \text{lat}_j) \rVert_2 \rfloor$
  (Euclidean distance between the coordinates in degrees);
- the unit penalty $p$ for unmet demand is the same for all customers. It is the $\delta$-quantile of the
  $F \cdot C$ costs $t_{ij}$: the $\lceil \delta F C \rceil$-th smallest one. Here $\delta = 0.8$ (suffix `_d80`)
  or $\delta = 1$, the largest cost (suffix `_d100`). The paper's results label these cases "p = 0.8" and "p = max".

Uncertainty sets `budgeted-<Gamma>`: $\Gamma \in \{1, 2, 3, 4\}$ as in the paper, plus
$\operatorname{round}(F/2)$ and $\operatorname{round}(\sqrt{F})$; equal budgets share a single file.
