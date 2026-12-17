Two-stage adaptive robust unit commitment with uncertain nodal loads, **copper plate** (no network), after
[Bertsimas et al. (2013)](https://doi.org/10.1109/TPWRS.2012.2205021). The variant with a DC network is the collection
`ruc_Bertsimas_et_al_2013`.

**These are not the paper's instances, and this is not the paper's model**, which has transmission constraints. The
problem is a relaxation of the network problem of `ruc_Bertsimas_et_al_2013` (fewer constraints, and the bus
balances of the network model sum to the balance below), not an equivalent one.

## Problem definition

The data, unit commitment model, two-stage split, slacks and uncertainty sets are those of
`ruc_Bertsimas_et_al_2013` (see its page): commitment decisions $x$ in the first stage, dispatch decisions $y(d)$
in the second stage,

```math
\min_{x} \Big( c^\top x + \max_{d \in D} \min_{y \in \Omega(x, d)} b^\top y \Big),
```

where the nodal loads $d_b(t) = \bar d_b(t) + \hat d_b(t) (u^+_b(t) - u^-_b(t))$ vary in the nodal budgeted sets of
the paper.

## Models

### `copper_plate`

There is no network: a single energy balance per period,

```math
\sum_g \big( p_g(t) + \underline P_g u_g(t) \big) + \sum_w p_w(t) + \text{shed}(t) - \text{over}(t)
= D(t) + \sum_b \hat d_b(t) \big( u^+_b(t) - u^-_b(t) \big).
```

Only the total load deviation of each period matters, so the nodal set acts through
$\sum_b \hat d_b(t)(u^+_b(t) - u^-_b(t))$. With all deviations zero, the model is the PGLib-UC model (`uc_model.py`)
plus slack variables.

## Instances

The 12 days of PGLib-UC `rts_gmlc`, with the bus load shares of RTS-GMLC, as in `ruc_Bertsimas_et_al_2013`.
Uncertainty sets `nodal_budgeted-<Delta>`: $\Delta = k \sqrt{N_d}$, $k \in \{0.5, 1, \dots, 3\}$, $N_d = 51$.
