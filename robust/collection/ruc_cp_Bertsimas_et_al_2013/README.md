Two-stage adaptive robust unit commitment with uncertain nodal loads, **copper plate** (no network), after
[Bertsimas et al. (2013)](https://doi.org/10.1109/TPWRS.2012.2205021).

This collection has the same data, unit commitment model, two-stage split, slacks and uncertainty sets as
`ruc_Bertsimas_et_al_2013` (see its README), but no network: a single energy balance per period,

```math
\sum_g \big( p_g(t) + \underline P_g u_g(t) \big) + \sum_w p_w(t) + \text{shed}(t) - \text{over}(t)
= D(t) + \sum_b \hat d_b(t) \big( u^+_b(t) - u^-_b(t) \big).
```

Only the total load deviation of each period matters, so the nodal set acts through
$\sum_b \hat d_b(t)(u^+_b(t) - u^-_b(t))$. **This is not the paper's model**, which has transmission constraints,
and it is not equivalent to the network collection: it is a relaxation of it (fewer constraints, and the network
model's bus balances sum to this balance).

With all deviations zero, the model is the PGLib-UC model (`uc_model.py`) with unused slacks: for 2020-01-27 and
2020-07-06, both have the same optimal value (Gurobi, zero gap). No reference values are recorded.
