This set of instances is taken from the paper by [Cheng, Adulyasak and Rousseau (2021)](https://doi.org/10.1287/ijoo.2021.0054),
*Robust facility location under disruptions*, INFORMS Journal on Optimization 3(3):298-314, on two-stage robust
capacitated facility location problems with facility disruptions. It should not be confused with the related paper of
the same authors with demand uncertainty (Omega 103, 2021).


## Uncertainty set

Disruptions are binary: $u_i = 1$ if facility $i$ is disrupted. The uncertainty sets `budgeted-<Γ>.mps` are

```math
U_\Gamma = \left\{ u \in \{0,1\}^{I} : \textstyle\sum_{i \in I} u_i \le \Gamma \right\}.
```

The paper uses $\Gamma \in \{1, 2, 3, 4\}$. The library adds $\Gamma = \operatorname{round}(F/2)$ and
$\Gamma = \operatorname{round}(\sqrt{F})$; when these coincide with one of $1, \dots, 4$, there is a single file.

## Problem

$x_i \in \{0,1\}$ (first stage) opens facility $i$. In the second stage, $y_{ij} \in [0,1]$ is the fraction of
the demand of customer $j$ served by facility $i$, and $z_j \in [0,1]$ is the fraction of the demand of $j$ that is
not met, penalized at $p$ per unit:

```math
\min_{x \in \{0,1\}^{I}} \ \sum_{i \in I} f_i x_i + \max_{u \in U_\Gamma} \ \min_{(y, z) \in Y(x, u)} \
\sum_{i \in I} \sum_{j \in J} d_j t_{ij} y_{ij} + \sum_{j \in J} p\, d_j z_j .
```

The second-stage feasible set $Y(x, u)$ is written in two ways, which give the same optimal value. Both contain
the demand constraints

```math
\sum_{i \in I} y_{ij} + z_j \ge 1 \quad (j \in J), \qquad y \in [0,1]^{I \times J}, \ z \in [0,1]^{J}.
```

Since $y = 0$, $z = e$ is feasible for every $x$ and $u$, the problem has complete recourse.

### Model `uncertain_rhs`

The disruptions only enter right-hand sides. The capacity constraint does not depend on $x$; opening is enforced by
separate activation constraints:

```math
\sum_{j \in J} d_j y_{ij} \le q_i, \qquad y_{ij} \le x_i, \qquad y_{ij} \le 1 - u_i \qquad (i \in I, \ j \in J).
```

### Model `uncertain_technology_matrix`

The disruptions multiply the first-stage decisions in the capacity constraints. There are no separate activation
constraints:

```math
\sum_{j \in J} d_j y_{ij} \le q_i (1 - u_i)\, x_i \qquad (i \in I).
```

For binary $x$ and $u$, both models have the same feasible sets $Y(x, u)$, and hence the same optimal value. Their
continuous relaxations differ: in the first model, the capacity is not scaled by $x_i$, while in the second, there
is no constraint $y_{ij} \le x_i$.

## Data

The raw files `Cap_F<F>_C<C>.txt` are those published by the authors (identical copies, see the link below). Each
line lists a city of the 49-city data set: index, longitude, latitude, population, fixed cost $f$ and capacity $q$.
The first $F$ cities are the candidate facilities $i \in I$ and the first $C$ cities are the customers $j \in J$.
The parameters are computed as follows:

- the demand is $d_j = \lfloor 10^{-5} \cdot \text{population}_j \rfloor$;
- the unit transportation cost is $t_{ij} = \lfloor 20 \cdot \lVert (\text{lon}_i, \text{lat}_i) - (\text{lon}_j, \text{lat}_j) \rVert_2 \rfloor$
  (Euclidean distance between the coordinates in degrees);
- the unit penalty $p$ for unmet demand is the same for all customers. It is the $\delta$-quantile of the
  $F \cdot C$ costs $t_{ij}$: the $\lceil \delta F C \rceil$-th smallest one. Here $\delta = 0.8$ (suffix `_d80`)
  or $\delta = 1$, the largest cost (suffix `_d100`). The paper's results label these cases "p = 0.8" and "p = max".

These conventions are confirmed by the published optimal values, which `robust/results/best_known.csv` imports.

## Other resources

The original instances and the results of the paper are available on
[Chun Cheng's website](https://sites.google.com/site/chun123cheng/instances), in the folder
[Robust facility location under disruptions: instances and results](https://drive.google.com/drive/folders/1Gy_guJIuLv52ruY89m4Tgrz49FiMspzn).
