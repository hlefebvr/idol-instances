Worst-case makespan of a project with uncertain task durations, from
[Subramanyam, Gounaris and Wiesemann (2020)](https://doi.org/10.1007/s12532-019-00174-2), Section 4.4, on the instance
class of [Wiesemann, Kuhn and Rustem (2012)](https://doi.org/10.1007/s10107-011-0478-7), Example 2.2.

## Model

The tasks are $V = \{1, \dots, N\}$ with $N = 3m+1$, and the precedences are
$A = \{(3l+1, 3l+p), (3l+p, 3l+4) : l = 0, \dots, m-1, \ p = 2, 3\}$. Task durations are
$d_{3l+2}(\xi) = \xi_{l+1}$, $d_{3l+3}(\xi) = 1 - \xi_{l+1}$ and $d_{3l+1} = 0$:

```math
\max_{\xi\in\Xi} \ \min_{y \ge 0} \left\{ y_N : y_j - y_i \ge d_i(\xi) \ \forall (i,j)\in A \right\},
\qquad
\Xi = \left\{\xi\in\mathbb{R}^m_+ : \|\xi - e/2\|_1 \le 1/2\right\}.
```

The optimal value is $(m+1)/2$, whereas static and affine decision rules give $m$.

The uncertainty set `l1_ball.mps` uses auxiliary variables $w_l \ge |u_l - 1/2|$ with $\sum_l w_l \le 1/2$.
