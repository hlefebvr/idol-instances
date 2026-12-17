Two-stage robust single-machine scheduling minimizing the weighted number of tardy jobs ($1|r_j|\sum w_jU_j$) with
uncertain penalties, order-fixing problem $(\tilde P)$ of
[Clautiaux, Detienne and Lefebvre (2023)](https://doi.org/10.1007/s10951-022-00775-1). Problem $(P)$ is the
collection `wntj_Clautiaux_et_al_2023`, with the same instances.

## Problem definition

Each job $j \in J$ has a weight $w_j$, a release date $r_j$, a deadline $d_j$, a processing time $p_j$, a repair
time $\tau_j$, a maximum penalty $\bar\delta_j$ and an outsourcing cost $f_j$. A job is either rejected ($U_j = 1$,
cost $w_j$) or accepted. An accepted job is outsourced (cost $f_j$), executed as is (penalty $\bar\delta_j \xi_j$
if it turns out to be faulty) or executed and repaired (taking $p_j + \tau_j$, no penalty). At most $\Gamma$
penalties deviate:

```math
\Xi = \Big\{ \xi \in [0, 1]^{J} : \textstyle\sum_j \xi_j \le \Gamma \Big\}.
```

Sequences are described by job occurrences. Every job $i$ is an occurrence $(r_i, d_i)$; for every job $j$ with
$r_i < r_j$, $d_i > d_j$ and $r_i + p_i + p_j \le d_j$, an occurrence $(r_i, d_j)$ of $i$ is added. Occurrences
$k$ are sorted by non-decreasing deadline $\bar d_k$, ties broken by release date; $G_j$ denotes the occurrences of
job $j$ and $j(k)$ the job of occurrence $k$. The scheduling constraints are

```math
Y = \left\{ (y, z, t) \ : \
\begin{array}{ll}
z_k \le y_k, \quad t_k \le \bar d_k, & \forall k, \\
t_k - t_{k-1} - (p_k y_k + \tau_k z_k) \ge 0, & \forall k > 1, \\
t_k - (p_k y_k + \tau_k z_k) - M_k y_k \ge r_k - M_k, & \forall k, \\
y, z \in \{0,1\}, \ t \ge 0
\end{array}
\right\}
```

with $M_k = \max(0, r_k - \min_{\ell > k} r_\ell)$.

In problem $(\tilde P)$, the job occurrences, hence the sequence, are fixed in the first stage; the second stage can
only execute, repair or outsource the selected occurrences.

## Models

### `order_fixing`

Problem $(\tilde P)$ of Section 4.1, with $\rho_k$ substituted:

```math
\min_{(U, x) \in X} \ \sum_j \big( w_j U_j + f_j (1 - U_j) \big)
+ \max_{\xi \in \Xi} \ \min_{(y, z, t) \in Y} \Big\{ \sum_k \big( (\bar\delta_k \xi_{j(k)} - f_k) y_k - \bar\delta_k \xi_{j(k)} z_k \big)
\ : \ y_k \le x_k, \ \forall k \Big\},
```

where $X = \{ (U, x) \text{ binary} : \sum_{k \in G_j} x_k + U_j = 1, \ j \in J \}$.

## Instances

The 480 instances of the authors, `instance_n<N>_r<R1>_d<R2>_<k>`: $N \in \{5, 10, 15, 20, 30, 40\}$ jobs,
$R_1, R_2 \in \{5, 10, 20, 30\}$, 5 instances each, generated as in Section 5.2. The paper reports results for
$N \in \{5, 10, 15, 20, 25\}$; the 25-job instances are not among these files. The raw files list one job per
line in the order `w r d p tau deltabar f`.

Uncertainty sets `budgeted-<Gamma>`: $\Gamma \in \{1, 2, 3\}$ for 5 jobs, $\{1, \dots, 7\}$ for 10 jobs and
$\{1, \dots, 10\}$ otherwise.
