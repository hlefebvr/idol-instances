Recoverable robust uncapacitated facility location (RRUFL), from
[Álvarez-Miranda, Fernández and Ljubić (2015)](https://doi.org/10.1016/j.trb.2015.06.001)
([full text](https://ivanaljubic.github.io/docs/publications/RRUFLP-main.pdf)).

**The instances of the paper are not available.** This collection regenerates the 216 instances of the ND-II
(Dis) group of Section 4.1 from the paper's description, with new random draws: they follow the same distribution
but are not the paper's instances, and the paper's results cannot be compared with them.

## Problem

A finite set $K$ of scenarios is given. Scenario $k$ reveals the customers $R^k$ requiring service, the sites $J^k$
where facilities can operate, the links $A^k = R^k \times J^k$, and the costs $c^k, r^k, f^k, p^k$. With
$R^0 = \cup_k R^k$, $J^0 = \cup_k J^k$ and $A^0 = R^0 \times J^0$, the first stage opens facilities $y^0_j$ and
allocates customers $x^0_{ij}$:

```math
\min_{(x^0, y^0)} \ \sum_{j \in J^0} f^0_j y^0_j + \sum_{(i,j) \in A^0} c^0_{ij} x^0_{ij} + \max_{k \in K} \rho(x^0, y^0, k)
\quad \text{s.t.} \quad x^0_{ij} \le y^0_j, \quad \sum_j x^0_{ij} \le 1, \quad x^0, y^0 \text{ binary},
```

where the recovery cost $\rho(x^0, y^0, k)$ is the optimal value of (R.1)-(R.6) of the paper:

```math
\begin{align}
\min \ & \sum_{j \in J^k} f^k_j (y^k_j - y^0_j) + \sum_{(i,j) \in A^k} c^k_{ij} x^k_{ij} + \sum_{(i,l) \in A^k} r^k_{il} z^k_{il}
  + \sum_{j \in J^0 \setminus J^k} p^k_j y^0_j \\
\text{s.t.} \ & \sum_{(i,j) \in A^0} x^0_{ij} + \sum_{(i,j) \in A^k} x^k_{ij} = 1, \quad i \in R^k, \\
& \sum_{(i,j) \in A^0 \setminus A^k} x^0_{ij} \le \sum_{(i,l) \in A^k} z^k_{il}, \quad i \in R^k, \\
& x^k_{ij} + z^k_{ij} \le y^k_j, \quad (i,j) \in A^k, \qquad y^0_j \le y^k_j, \quad j \in J^k, \\
& y^k, x^k, z^k \text{ binary}.
\end{align}
```

## Model

The scenario is selected by binary parameters $u_k$ with $\sum_k u_k = 1$ (`uncertainty_sets/scenarios.mps`, the
paper's finite set). With $a_j(u) = \sum_{k : j \in J^k} u_k$ (site $j$ available) and
$b_i(u) = \sum_{k : i \in R^k} u_k$ (customer $i$ requires service), the second stage is written over $J^0$ and $A^0$:

```math
\begin{align}
\min \ & \sum_j f_j o_j + \sum_j p_j q_j + \sum_{(i,j)} c_{ij}(u) x_{ij} + \sum_{(i,j)} r_{ij}(u) z_{ij} \\
\text{s.t.} \ & y_j \le a_j(u), \quad y_j - y^0_j \ge a_j(u) - 1, \quad o_j \ge y_j - y^0_j, \quad q_j \ge y^0_j - a_j(u), \\
& b_i(u) \le \sum_j x^0_{ij} + \sum_j x_{ij} \le 1, \quad \sum_j x_{ij} \le b_i(u), \quad \sum_l z_{il} \le b_i(u), \\
& \sum_l z_{il} \ge \sum_j (1 - a_j(u))\, x^0_{ij} + b_i(u) - 1, \\
& x_{ij} + z_{ij} \le y_j, \qquad y, x, z \text{ binary}, \quad o, q \ge 0,
\end{align}
```

with $c_{ij}(u) = \sum_{k : i \in R^k, j \in J^k} c^k_{ij} u_k$ and likewise for $r$. For $u = e_k$, this is
(R.1)-(R.6) of scenario $k$: unavailable sites cannot be used, a first-stage facility on an available site stays
open, $o_j$ is the opening cost $f(y_j - y^0_j)$ on $J^k$, $q_j$ the penalty $p\,y^0_j$ on $J^0 \setminus J^k$, and the
re-allocation row is vacuous for customers not in $R^k$. Every scenario can be served (all links of $R^k \times J^k$
exist and $J^k \ne \emptyset$), so the recourse is relatively complete.

Variables: `y0_<j>`, `x0_<i>_<j>` (first stage), `y_<j>`, `o_<j>`, `q_<j>`, `x_<i>_<j>`, `z_<i>_<j>` (second stage);
parameters `u_<k>`, scenario $k = 0, \dots, |K|-1$.

## Instances

`ndII_t<t>_K<K>_f<f>_s3-<sigma3>_s4-<sigma4>`: all 216 combinations of the paper,
$t \in \{25, 50, 75\}$, $|K| \in \{25, 50, 75\}$, $f \in \{0, 0.10, 0.25, 0.50\}$, $\sigma_3 \in \{0, 1\}$ and
$\sigma_4 \in \{0.1, 1, 4\}$. Following Section 4.1 (Dis instances):

1. $n = 100$ nodes uniformly in the unit square; links between nodes at distance at most $1.6/\sqrt{n}$;
2. $R^0$: $t\%$ of the nodes; $R^k$: $|R^0| \cdot \mathrm{rand}[0.4, 0.6]$ nodes of $R^0$;
   $J^k$: $(n - |R^k|) \cdot \mathrm{rand}[0.08, 0.12]$ nodes of $\{1, \dots, n\}$;
3. $c^0_{ij}$: shortest path from $i$ to $j$ with Euclidean link lengths $d$;
4. interdiction: $f \cdot |A| \cdot \mathrm{rand}[0.8, 1.2]$ random links get length $100\,d$; $c^k_{ij}$ is the
   shortest path with these lengths, and $r^k_{ij} = 1.5\, c^k_{ij}$;
5. $f^0_j = \sum_{i \in R^0} c^0_{ij} / |R^0|$, $f^k_j = (1+\sigma_3) f^0_j$, $p^k_j = (1 + \sigma_4) f^0_j$.

The random draws are in `robust/generate/rruflp_Alvarez_Miranda_et_al_2015/src`, written by `generate_data.py`
(Python `random.Random`, seed 2015; the first seed gave a connected network). Choices not fixed by the paper:

- counts are rounded to the nearest integer;
- as the paper does for its Trans instances, 75 scenarios are drawn once per $t$, and an instance with $|K|$
  scenarios uses the first $|K|$; for each scenario, a random order of the links and a factor
  $\rho_k = \mathrm{rand}[0.8, 1.2]$ are drawn once, and the interdicted links for $f$ are the first
  $\mathrm{round}(f\,|A|\,\rho_k)$ of that order, so the scenarios are shared by all values of the other parameters;
- the paper writes the reallocation cost as $1.5\, d^k_{ij}$; it is read as 1.5 times the shortest path $c^k_{ij}$;
- all costs are multiplied by 1000 and rounded to the nearest integer (the coordinates lie in the unit square).

## Validation and reference values

- For 24 random first-stage solutions and scenarios of four instances, the recovery problem (R.1)-(R.6), built
  from the raw draws with independently recomputed costs, has the same optimal value as the second stage of the
  library files with $u = e_k$; the first-stage costs coincide.
- For a few small instances ($t = 25$, $|K| = 25$), the extensive formulation (1)-(2) of the paper (one copy of the
  recovery variables per scenario), built from the raw draws, and the extensive form of the library files have the
  same optimal value. No reference values are recorded.
