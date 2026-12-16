Minimize
 obj: 0 x_0_1
Subject To
 hedging_0_1: + 1 x_0_1 + 1 u_0_1 <= 1
 hedging_1_0: + 1 x_1_0 + 1 u_1_0 <= 1
 budget: + 1 u_0_1 + 1 u_1_0 <= 0.2
Bounds
 0 <= x_0_1 <= 1
 0 <= x_1_0 <= 1
 0 <= u_0_1 <= 1
 0 <= u_1_0 <= 1
Generals
 x_0_1
 x_1_0
 u_0_1
 u_1_0
End
