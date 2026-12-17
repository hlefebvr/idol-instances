Static robust shortest path with a decision-dependent discrete budgeted uncertainty set: Problem (15) with
$U^{db}$, Sections 3.1, 4.1.1 and 5.5.1 of
[Lefebvre, Schmidt, Stevens and Thürauf](https://arxiv.org/abs/2503.01559) (arXiv:2503.01559, 2025). The raw data
are the graphs of the [authors' repository](https://github.com/simstevens/ddro-via-bilevel)
(`instances/shortest_path_discrete_budgeted`).

## Problem definition

$G = (V, A)$ is a directed graph with a source $s$ and a target $t$. Arc $a$ has the nominal cost $\bar d_a$, the
deviation $\hat d_a = 0.5\,\bar d_a$ and the hedging cost $h_a = 4$.

```math
\min_{x \in \{0,1\}^A, \, y \in Y} \ \sum_{a\in A} h_a x_a + \sum_{a\in A} \bar d_a y_a
+ \max_{u \in U(x)} \ \sum_{a\in A} \hat d_a u_a y_a,
\qquad
U(x) = \Big\{ u \in \{0,1\}^{A} : \sum_{a\in A} u_a \le \Gamma, \ u_a \le 1 - x_a \ (a \in A) \Big\},
```

where $Y$ is the set of $s$-$t$ paths, and $\Gamma = 0.1\,|A|$, as in the authors' files. Since $u$ is binary, this
is equivalent to $\lfloor 0.1 |A| \rfloor$. Hedging an arc ($x_a = 1$) removes its uncertainty. In the discrete
set, the reduction fraction $\gamma_a$ of the continuous set is 1; the `rate` 0.2 stored in the `.graphml` files is
only used by the continuous set.

The problem is static: $x$ and $y$ are chosen before the uncertainty is revealed. The set depends on $x$:
`discrete_budgeted.lp` contains the variables `x_<i>_<j>` of the model besides `u_<i>_<j>`.

## Models

The two models are equivalent: the epigraph constraint holds for every $u \in U(x)$ if and only if it holds at the
maximum.

### `uncertain_obj`

The problem above: the products $\hat d_a u_a$ are objective coefficients of $y_a$.

### `uncertain_matrix`

Epigraph form, in which the deviations are coefficients of the constraint matrix:

```math
\min_{x \in \{0,1\}^A, \, y \in Y, \, z} \ \sum_{a\in A} h_a x_a + z
\quad \text{s.t.} \quad z \ge \sum_{a\in A} (\bar d_a + \hat d_a u_a) y_a \quad \forall u \in U(x).
```

## Instances

There are 90 instances, `shortest_path_<n>_<k>`, with $n \in \{4, 6, \dots, 20\}$ nodes and $k = 1, \dots, 10$. The
repository also has 10 graphs with 2 nodes, which are left out: they have 2 arcs, so $\Gamma = 0.2$ and no arc can
deviate. The graphs are generated as in Section 5.2.1:
- nodes are uniform points on a $100\times100$ grid, and $\bar d_a$ is the Euclidean distance;
- $s$ and $t$ are the two furthest nodes;
- the 20% longest arcs of the complete graph are removed.

The library builds the models from the `.graphml` files; the `.kp` files of that folder of the repository are not
used by this problem.

Uncertainty set: `discrete_budgeted.lp`, decision-dependent. Its hedging variables `x_<i>_<j>` are the decision variables of `model.mps`
(matched by name), fixed when the adversary chooses $u$: they are not uncertain parameters. A reader that treats
them as adversarial variables solves a different problem (see the file format page).
