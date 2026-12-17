Two-stage adaptive robust unit commitment with uncertain nodal loads and a DC network, after
[Bertsimas et al. (2013)](https://doi.org/10.1109/TPWRS.2012.2205021). The copper-plate variant is the collection
`ruc_cp_Bertsimas_et_al_2013`.

**These are not the paper's instances.** The paper uses ISO New England data (312 units, 174 loads, 2816 nodes),
which are not public. The instances combine public data with the paper's two-stage structure and uncertainty set;
the paper's results cannot be compared with them.

## Data

- The 12 days `rts_gmlc/<day>.json` of [PGLib-UC](https://github.com/power-grid-lib/pglib-uc) (commit `39a7f38`,
  CC BY 4.0): 48 hourly periods, 73 thermal units (piecewise linear production costs, start-up categories, ramping
  and start-up/shut-down limits, minimum up/down times, initial conditions, must-run), 81 renewable units (hourly
  bounds), system demand $D(t)$ and spinning reserve requirement $R(t)$. PGLib-UC derives them from RTS-GMLC
  (hourly ramp rates divided by three).
- The [RTS-GMLC](https://github.com/GridMod/RTS-GMLC) source data (commit `3ece0d3`, `RTS_Data/SourceData`; the
  repository has no license file): 73 buses, 120 branches (reactance, continuous rating), one DC line (100 MW,
  `MW Load` of `dc_branch.csv`), the bus of every unit (`gen.csv`), and the bus loads `MW Load` of `bus.csv`.

The raw files are in `robust/generate/ruc_Bertsimas_et_al_2013/src/raw`; `prepare_data.py` flattens them.

## Model

The unit commitment model is the PGLib-UC model (`MODEL.pdf`, `uc_model.py`), equations (1)-(24) there, split
into two stages as in the paper (Section III): commitment decisions $x$ and dispatch decisions $y(d)$,

```math
\min_{x} \Big( c^\top x + \max_{d \in D} \min_{y \in \Omega(x, d)} b^\top y \Big).
```

- **First stage**: commitment $u_g(t)$, start-up $v_g(t)$, shut-down $w_g(t)$ and start-up categories
  $\delta^s_g(t)$, with the constraints involving only them (initial up/down times, logical, minimum up/down,
  start-up category selection, must-run, shut-down at $t = 1$) and their costs: no-load cost $CP^1_g u_g(t)$ and
  start-up costs.
- **Second stage**: power above minimum $p_g(t)$, reserves $r_g(t)$, piecewise production $\lambda^l_g(t)$ and cost
  $c_g(t)$, renewable output $p_w(t)$, with generation limits, ramping, the reserve requirement and the energy
  balance.

Network (this collection): DC power flow with bus angles $\theta_b(t)$ (reference bus 113 at 0) and branch flows
$f_l(t) = 100\,(\theta_{\text{from}} - \theta_{\text{to}}) / x_l$ (MW, reactance in p.u. on 100 MVA), bounded by the
continuous rating, plus the DC line; one energy balance per bus and period, with load $d_b(t)$. Only the base case
is modeled: the paper's N−1 contingency constraints (20) would add one PTDF row per branch pair and period. The
DC-angle formulation is equivalent to the PTDF formulation of the paper for the base case.

Differences with the paper's model, documented here:

- the unit commitment constraints are those of PGLib-UC (start-up categories, start-up/shut-down limits) rather
  than the appendix of the paper; the paper's three reserve products are replaced by the single spinning reserve
  of PGLib-UC;
- **slacks**: the paper includes a slack in the energy balance of the inner problem to keep it feasible
  (Section III), without giving its penalty; its dispatch simulation (Section V) penalizes energy, reserve and
  transmission violations at $\kappa = 5000$ \$/MWh. Here every energy balance has load shedding and over-generation
  variables, the reserve requirement a shortfall variable, and every branch an overload variable, all at
  5000 \$/MWh. With them the recourse is relatively complete (no unit violates its initial ramp-down condition).

## Uncertainty

The nodal loads are $\bar d_b(t) = D(t)\, s_b$, with the share $s_b$ of bus $b$ in the total `MW Load` of
`bus.csv` ($N_d = 51$ load buses). As in (5) of the paper, with $\hat d_b(t) = 0.1\, \bar d_b(t)$ (Section V),

```math
d_b(t) = \bar d_b(t) + \hat d_b(t) \big( u^+_b(t) - u^-_b(t) \big), \qquad
\sum_{b} \big( u^+_b(t) + u^-_b(t) \big) \le \Delta, \quad u^\pm_b(t) \in [0, 1], \quad \text{for every } t,
```

whose projection on $d$ is the paper's set $\{ d : \sum_b |d_b(t) - \bar d_b(t)| / \hat d_b(t) \le \Delta,\
|d_b(t) - \bar d_b(t)| \le \hat d_b(t) \}$. The budgets are $\Delta = k \sqrt{N_d}$ for $k \in \{0.5, 1, \dots, 3\}$
(Table II of the paper), rounded to 4 decimals: `nodal_budgeted-<Delta>.mps`. The parameters are `up_<bus>_<t>` and
`um_<bus>_<t>`.

## Validation

- With all deviations zero, the copper-plate model and the PGLib-UC reference implementation `uc_model.py` (exported
  to an LP file) have the same optimal value for 2020-01-27 and 2020-07-06 (Gurobi, zero gap); no slack is used.
- For 2020-07-06, the nominal network model has a slightly larger optimal value (by 0.03%, congestion) and uses
  no slack.
- No reference values are recorded.
