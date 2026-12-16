Two-stage robust single-machine scheduling minimizing the weighted number of tardy jobs ($1|r_j|\sum w_jU_j$) with
uncertain penalties, from [Clautiaux, Detienne and Lefebvre (2023)](https://doi.org/10.1007/s10951-022-00775-1).

Each job $j$ has a weight $w_j$, a release date $r_j$, a deadline $d_j$, a processing time $p_j$, a repair time
$\tau_j$, a maximum penalty $\bar\delta_j$ and an outsourcing cost $f_j$. The raw files list one job per line in the
order `w r d p tau deltabar f`.

## Job occurrences

Every job $i$ is a job occurrence $(r_i, d_i)$. For every job $j$ with $r_i < r_j$, $d_i > d_j$ and
$r_i + p_i + p_j \le d_j$, an occurrence $(r_i, d_j)$ of $i$ is added. Occurrences $k$ are sorted by non-decreasing
deadline $\bar d_k$, with ties broken by release date, and $G_j$ denotes the occurrences of job $j$.

## Model P

```math
\min_{U\in\{0,1\}^{J}} \sum_{j} \big(w_jU_j + f_j(1-U_j)\big) + \max_{\xi\in\Xi} \min_{(y,z,t)\in Y(U)} \sum_{k} \big(\bar\delta_k\xi_{j(k)} - f_k\big)y_k - \bar\delta_k\xi_{j(k)} z_k
```

where $Y(U)$ is given by

```math
\begin{align}
& \textstyle\sum_{k\in G_j} y_k \le 1 - U_j, && j\in J, \\
& z_k \le y_k, \quad t_k \le \bar d_k, && k, \\
& t_k - t_{k-1} - (p_k y_k + \tau_k z_k) \ge 0, && k > 1, \\
& t_k - (p_k y_k + \tau_k z_k) - M_k y_k \ge r_k - M_k, && k, \\
& y, z \in \{0,1\}, \ t \ge 0,
\end{align}
```

with $M_k = \max(0, r_k - \min_{\ell > k} r_\ell)$, and

```math
\Xi = \left\{\xi\in[0,1]^{J} : \textstyle\sum_j \xi_j \le \Gamma\right\}.
```

## Model order_fixing

Problem $(\tilde P)$: the occurrences $x_k$ are selected in the first stage, $\sum_{k\in G_j} x_k + U_j = 1$, and the
recourse must satisfy $y_k \le x_k$, replacing the linking constraint of model P.
