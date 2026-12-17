Robust bilevel uncapacitated facility location with facility disruptions and a wait-and-see follower, Section 6.1
of [Lefebvre and Thürauf (2026)](https://optimization-online.org/?p=34583). It extends the two-stage robust problem
of [Cheng et al. (2021)](https://doi.org/10.1287/ijoo.2021.0054). The instances are those of the paper's
experiments (`wait-and-see-follower/uflp` of the authors' code).

## Problem definition

There are facilities $i \in V_1$ and customers $j \in V_2$.

- **Leader.** Opens the facilities $x \in \{0,1\}^{V_1}$.
- **Uncertainty.** Up to $\Gamma$ facilities are disrupted:
  $U = \{u \in \{0,1\}^{V_1} : \sum_i u_i \le \Gamma\}$.
- **Follower.** Assigns the fractions $y_{ij} \ge 0$ of the customers' demands and the unmet fractions
  $z_j \ge 0$, by solving

```math
S(x,u) = \arg\min_{y,z \ge 0} \Big\{ \sum_{i,j} c_{ij} d_j y_{ij} + \sum_j p_j d_j z_j :
\sum_i y_{ij} + z_j = 1 \ (j \in V_2), \ y_{ij} \le x_i (1 - u_i) \ (i \in V_1, j \in V_2) \Big\}.
```

The problem is **optimistic**: among the follower's optimal solutions, the one best for the leader is chosen:

```math
\min_{x \in \{0,1\}^{V_1}} \ \sum_i \bar f_i x_i + \max_{u \in U} \ \min_{(y,z) \in S(x,u)} \
\sum_{i,j} \bar c_{ij} d_j y_{ij} + \sum_j \bar p_j d_j z_j .
```

The follower's objective is stored in `stages.aux`, and the leader's in `model.mps`. The follower is always feasible,
since $z_j = 1$ is allowed.

## Models

The two models write the follower's constraint $y_{ij} \le x_i (1 - u_i)$ in two ways, which are equivalent because
$x$ and $u$ are binary.

### `uncertain_technology_matrix`

As in the paper, the coefficient of $x_i$ is uncertain:

```math
y_{ij} \le x_i - u_i x_i \qquad (i \in V_1, \ j \in V_2).
```

### `uncertain_rhs`

The disruptions enter the right-hand sides:

```math
y_{ij} \le x_i, \qquad y_{ij} \le 1 - u_i \qquad (i \in V_1, \ j \in V_2).
```

## Instances

There are 480 nominal instances `uflp_F<F>_C<C>_d<d>_s<s>_<k>`, each with the budgets $\Gamma \in \{2, 3\}$,
as in the paper.

- **Base files.** `Cap_F<F>_C<C>` are built from the 49-site data set of Daskin. They have $F + C$ rows: the first $F$
  rows are the facilities, and the next $C$ rows are the customers. The sizes are $F \in \{10, 12, 14\}$ and
  $C \in \{F, \dots, 30\}$ by steps of 2, so there are 30 base files.
- **Leader data.**
  - Transportation costs $\bar c_{ij} = \lfloor 20 \cdot \text{Euclid}(i, j) \rfloor$, in (longitude, latitude)
    degrees.
  - Penalty $\bar p$ ($d$ = `d80`): the $\lceil 0.8 FC \rceil$-th smallest $\bar c_{ij}$. With `d100`, it is the largest
    $\bar c_{ij}$.
- **Follower data** (`src/follower_objective`).
  - $c_{ij} = |\bar c_{ij} \psi_{ij}|$ and $p_j = |\bar p \phi_j|$, rounded to 3 decimals, where $\psi, \phi \sim
    N(1, \sigma^2)$, $\sigma = s/100 \in \{0.3, 0.5\}$.
  - 4 draws ($k$) per configuration.
  - The seeds come from `std::random_device`, so they are not reproducible; the files are the ones of the
    experiments.

Two details of the experiments' instances differ from the description of Section 6.1.3:

1. **Demand.** The paper sets $d_j = \lfloor P_j / 10^5 \rfloor$, with $P_j$ the population of customer $j$. The
   code (idol's `read_instance_2021_Cheng_et_al` with `t_is_symetric = false`) reads the location of customer $j$ in
   row $F + j$, but its population in row $j$. For $j < F$, that row is a facility. For example, in `Cap_F10_C12`,
   customer 0 is at row 11 (population 6,478,216, demand 64), but receives the demand 297 of row 1.
2. **Follower costs.** The paper writes $\lceil |\bar c_{ij} \psi_{ij}| \rceil$ (integers); the files are rounded to
   3 decimals instead.
