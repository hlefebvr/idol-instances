Supply chain design with uncertain demands, from
[Hanasusanto, Kuhn and Wiesemann (2015)](https://doi.org/10.1287/opre.2015.1392), Section 4.1.

## Instances

$N$ points are drawn uniformly in $[0,10]^2$; point $n$ is both the $n$-th candidate site and the $n$-th customer,
and $c_{sc}$ is the Euclidean distance between $s$ and $c$. $F = N/5$ factories are built, each serving up to
$B = N/F = 5$ customers. The code of the paper is not available: the instances are generated with `std::mt19937`
(seed 0), 20 per $N \in \{10, 15, \dots, 40\}$.

## Model

```math
\min_{x\in\{0,1\}^S :\, e^\top x = F} \ \max_{\xi\in\Xi} \ \min_{y \in Y(x)} \ \sum_{s, c} c_{sc}\,\xi_c\, y_{sc},
```

where $Y(x)$ is the set of binary $y$ with $y_{sc} \le x_s$, $\sum_{s} y_{sc} = 1$ for every customer $c$, and
$\sum_c y_{sc} \le B$ for every site $s$. The uncertainty sets are

```math
\Xi = \left\{ \xi \in [0, \bar\xi]^C : e^\top \xi = 100 \right\}, \quad \bar\xi \in \{50, 100\}
\qquad (\texttt{capped\_simplex-50}, \ \texttt{capped\_simplex-100}).
```
