Robust bilevel multiple knapsack problem with a wait-and-see follower, from
[Lefebvre and Thürauf (2026)](https://optimization-online.org/?p=34583), *Robust bilevel optimization with a
wait-and-see follower: a column-and-constraint generation approach*, Section 6.2.

## Problem

There are $n$ items and $K$ knapsacks of capacity $W$. Item $j$ has a nominal weight $\bar w_j$, a weight increase
$\hat w_j$, a leader profit $\bar p_j$ and a follower profit $p_j$. The leader assigns every item to one knapsack
(first stage). Then up to $\Gamma$ weights increase, and an optimistic follower packs items into the knapsacks they
were assigned to, maximizing its own profit:

```math
\min_{x \in X} \ \max_{u \in U_\Gamma} \ \min_{y \in S(x, u)} \ -\sum_{k=1}^K \sum_{j=1}^n \bar p_j y_{jk},
\qquad
X = \left\{ x \in \{0,1\}^{n\times K} : \textstyle\sum_{k} x_{jk} = 1 \ (j = 1, \dots, n) \right\},
```

where $S(x, u)$ is the set of optimal solutions of the follower's problem

```math
\min_{y \in \{0,1\}^{n\times K}} \ -\sum_{k=1}^K \sum_{j=1}^n p_j y_{jk}
\quad \text{s.t.} \quad
\sum_{j=1}^n (\bar w_j + u_j \hat w_j) y_{jk} \le W \ (k = 1, \dots, K), \qquad y_{jk} \le x_{jk},
```

and $U_\Gamma = \{u \in \{0,1\}^n : \sum_j u_j \le \Gamma\}$, $\Gamma \in \{2, 3\}$.

The leader maximizes its own profit, i.e., minimizes $-\bar p^\top y$, as in the authors' experiments. The preprint
writes the leader's objective as $\min \sum \bar p_{ij} y_{ij}$, where $\bar p_{ij}$ denotes the objective
coefficients.

## Formulation in the files (`uncertain_rhs`)

The product $u_j y_{jk}$ in the capacity constraints is replaced by a follower variable $z_{jk} \in [0, 1]$ with

```math
\sum_{j} \bar w_j y_{jk} + \hat w_j z_{jk} \le W, \qquad z_{jk} \le y_{jk}, \qquad z_{jk} \ge y_{jk} + u_j - 1,
```

so that $u$ only enters right-hand sides. The McCormick inequality $z_{jk} \le u_j$ is omitted. The formulation is
nevertheless exact: $z$ has no cost and only appears in the capacity constraints with a nonnegative coefficient. Hence,
for given $(x, u, y)$, a feasible $z$ exists if and only if $z = u \circ y$ is feasible. The follower's feasible set,
projected onto $y$, and therefore $S(x, u)$, are unchanged.

## Instances

These are the authors' 450 instances: $n \in \{6, 8, 10, 12, 14\}$; $K \in \{2, 3, 4\}$;
$\alpha \in \{0.25, 0.5, 0.75\}$; $H \in \{0.2, 0.5\}$; 5 instances per combination. Profits and nominal weights are
uniform integers in $[1, 1000]$. The weight increase is $\hat w_j = \operatorname{round}(\bar w_j \delta_j)$ with
$\delta_j$ uniform in $[0, H]$, and $W = \operatorname{round}(\alpha \sum_j \bar w_j / K)$. In the preprint,
Section 6.2.3 states $\hat w_j = \operatorname{round}(\bar w_j(1+\delta_j))$, but the generator and the experiments use
the increase $\bar w_j \delta_j$. Instance `mkp_N<n>_K<K>_A<100α>_H<100H>_<k>` is the raw file
`instance_<n>_<K>_<100α>_<100H>__<k>.txt`.
