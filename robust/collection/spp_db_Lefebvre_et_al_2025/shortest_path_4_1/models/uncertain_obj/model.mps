NAME model
ROWS
 N  OBJ
 E  flow_cons_source
 E  flow_cons_target
 E  flow_cons_inner_nodes_2
 E  flow_cons_inner_nodes_3
COLUMNS
    MARKER    'MARKER'                 'INTORG'
    y_0_2      OBJ        26.93
    y_0_2      flow_cons_inner_nodes_2 1
    y_0_2      flow_cons_source 1
    y_0_3      OBJ        65.19
    y_0_3      flow_cons_inner_nodes_3 1
    y_0_3      flow_cons_source 1
    y_1_2      OBJ        80.53
    y_1_2      flow_cons_inner_nodes_2 1
    y_1_2      flow_cons_target -1
    y_1_3      OBJ        43.68
    y_1_3      flow_cons_inner_nodes_3 1
    y_1_3      flow_cons_target -1
    y_2_0      OBJ        26.93
    y_2_0      flow_cons_inner_nodes_2 -1
    y_2_0      flow_cons_source -1
    y_2_1      OBJ        80.53
    y_2_1      flow_cons_inner_nodes_2 -1
    y_2_1      flow_cons_target 1
    y_2_3      OBJ        38.95
    y_2_3      flow_cons_inner_nodes_3 1
    y_2_3      flow_cons_inner_nodes_2 -1
    y_3_0      OBJ        65.19
    y_3_0      flow_cons_inner_nodes_3 -1
    y_3_0      flow_cons_source -1
    y_3_1      OBJ        43.68
    y_3_1      flow_cons_inner_nodes_3 -1
    y_3_1      flow_cons_target 1
    y_3_2      OBJ        38.95
    y_3_2      flow_cons_inner_nodes_3 -1
    y_3_2      flow_cons_inner_nodes_2 1
    x_0_2      OBJ        4
    x_0_3      OBJ        4
    x_1_2      OBJ        4
    x_1_3      OBJ        4
    x_2_0      OBJ        4
    x_2_1      OBJ        4
    x_2_3      OBJ        4
    x_3_0      OBJ        4
    x_3_1      OBJ        4
    x_3_2      OBJ        4
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       flow_cons_source 1
    RHS       flow_cons_target 1
    RHS       flow_cons_inner_nodes_2 -0
    RHS       flow_cons_inner_nodes_3 -0
BOUNDS
 LI BND       y_0_2      0
 UI BND       y_0_2      1
 LI BND       y_0_3      0
 UI BND       y_0_3      1
 LI BND       y_1_2      0
 UI BND       y_1_2      1
 LI BND       y_1_3      0
 UI BND       y_1_3      1
 LI BND       y_2_0      0
 UI BND       y_2_0      1
 LI BND       y_2_1      0
 UI BND       y_2_1      1
 LI BND       y_2_3      0
 UI BND       y_2_3      1
 LI BND       y_3_0      0
 UI BND       y_3_0      1
 LI BND       y_3_1      0
 UI BND       y_3_1      1
 LI BND       y_3_2      0
 UI BND       y_3_2      1
 LI BND       x_0_2      0
 UI BND       x_0_2      1
 LI BND       x_0_3      0
 UI BND       x_0_3      1
 LI BND       x_1_2      0
 UI BND       x_1_2      1
 LI BND       x_1_3      0
 UI BND       x_1_3      1
 LI BND       x_2_0      0
 UI BND       x_2_0      1
 LI BND       x_2_1      0
 UI BND       x_2_1      1
 LI BND       x_2_3      0
 UI BND       x_2_3      1
 LI BND       x_3_0      0
 UI BND       x_3_0      1
 LI BND       x_3_1      0
 UI BND       x_3_1      1
 LI BND       x_3_2      0
 UI BND       x_3_2      1
ENDATA
