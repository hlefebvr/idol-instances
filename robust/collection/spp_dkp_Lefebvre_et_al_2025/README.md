Static robust shortest path with a decision-dependent discrete knapsack uncertainty set: Problem (16) with
$U^{dk}$, Sections 4.1.2 and 5.5.2 of
[Lefebvre, Schmidt, Stevens and Thürauf](https://arxiv.org/abs/2503.01559) (arXiv:2503.01559, 2025). The raw data
are those of the [authors' repository](https://github.com/simstevens/ddro-via-bilevel)
(`instances/shortest_path_discrete_knapsack`).

## Problem definition

$G = (V, A)$ is a directed graph with a source $s$ and a target $t$. Arc $a$ has the nominal cost $\bar d_a$ and the
deviation $\hat d_a = 0.5\,\bar d_a$.

```math
\min_{y \in Y} \ \sum_{a\in A} \bar d_a y_a + \max_{u \in U(y)} \ \sum_{a\in A} \hat d_a u_a y_a,
\qquad
U(y) = \Big\{ u \in \{0,1\}^{A} : \sum_{a\in A} f_a u_a \le b + \sum_{a\in A} w_a y_a \Big\},
```

where $Y$ is the set of $s$-$t$ paths ($y \in \{0,1\}^A$ with unit flow conservation). The problem is static: all
decisions $y$ are taken before the uncertainty is revealed. The uncertainty set depends on $y$: the budget grows
with the chosen arcs. `discrete_knapsack.lp` therefore contains the variables `y_<i>_<j>` of the model besides
`u_<i>_<j>`.

## Models

The two models are equivalent: the epigraph constraint holds for every $u \in U(y)$ if and only if it holds at the
maximum.

### `uncertain_obj`

The problem above: the products $\hat d_a u_a$ are objective coefficients of $y_a$.

### `uncertain_matrix`

Epigraph form, in which the deviations are coefficients of the constraint matrix:

```math
\min_{y \in Y, \, z} \ z
\quad \text{s.t.} \quad z \ge \sum_{a\in A} (\bar d_a + \hat d_a u_a) y_a \quad \forall u \in U(y).
```

## Instances

There are 90 instances, `shortest_path_<n>_<k>`, with $n \in \{4, 6, \dots, 20\}$ nodes and $k = 1, \dots, 10$. The
repository also has 10 graphs with 2 nodes, which are left out: their only $s$-$t$ path is the arc $s \to t$, so
there is no decision to make. The graphs are generated as described in Section 5.2.1 of the paper:
- nodes are uniform points on a $100\times 100$ grid, and $\bar d_a$ is the Euclidean distance;
- $s$ and $t$ are the two furthest nodes;
- the 20% longest arcs of the complete graph are removed;
- $f$, $w$ and $b$ come from the `gen2` knapsack generator with uncorrelated weights, and the capacity is
  $0.1\,W_{\mathrm{sum}}$.

The library builds the models from the `.graphml` (graph, $\bar d$, $s$, $t$) and `.kp` (seed, $b$, $w$, $f$, in the
arc order of the `.graphml`) files. The repository lacks the `.mps` file of `shortest_path_18_8`; the raw data of
that instance are present.

Uncertainty set: `discrete_knapsack.lp`, decision-dependent. Its path variables `y_<i>_<j>` are the decision variables of `model.mps`
(matched by name), fixed when the adversary chooses $u$: they are not uncertain parameters. A reader that treats
them as adversarial variables solves a different problem (see the file format page).
