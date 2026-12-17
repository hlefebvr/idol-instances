Shortest path (route planning) with uncertain arc weights, from
[Hanasusanto, Kuhn and Wiesemann (2015)](https://doi.org/10.1287/opre.2015.1392), Section 4.2, also used by
[Subramanyam, Gounaris and Wiesemann (2020)](https://doi.org/10.1007/s12532-019-00174-2), Section 4.1.

## Problem definition

Once the arc weights are known, a shortest $s$-$t$ path is chosen; there is no first stage:

```math
\max_{\xi\in\Xi} \ \min_{y \in Y} \ \sum_{(i,j)\in A} \left(1 + \tfrac{1}{2}\xi_{ij}\right) d_{ij} y_{ij},
\qquad
\Xi = \left\{ \xi \in [0,1]^{A} : \textstyle\sum_{(i,j)\in A} \xi_{ij} \le \Gamma \right\},
```

where $Y$ is the set of binary $y$ with
$\sum_{(j,l)\in A} y_{jl} - \sum_{(i,j)\in A} y_{ij} \ge \mathbb{1}[j = s] - \mathbb{1}[j = t]$ for every node $j$.
The uncertain parameter $u_a$ of the files corresponds to the $a$-th arc, in the order of the variables `y_<i>_<j>`.

## Models

### `uncertain_obj`

The problem above: the second-stage $s$-$t$ path $y$ (flow conservation) with the arc weights
$(1 + \frac{1}{2}\xi_{ij}) d_{ij}$ in the objective. There are no first-stage decisions.

## Instances

$N$ points are drawn uniformly in $[0,10]^2$ and $d_{ij}$ is the Euclidean distance between $i$ and $j$. Starting
from the complete directed graph, the $\lfloor 0.7 N(N-1) \rfloor$ longest arcs are removed; the longest one defines
the source $s$ and the target $t$. The instances are generated with the generator `gen_SPP` of
[Subramanyam et al.](https://github.com/AnirudhSubramanyam/KAdaptabilitySolver) with seeds $1, 2, \dots$; seeds for
which $t$ cannot be reached from $s$ are skipped. Instance `spp_N<n>_<seed>` is `gen_SPP(n, seed)`.

Uncertainty sets `budgeted-<Gamma>`: $\Gamma \in \{3, 6\}$.
