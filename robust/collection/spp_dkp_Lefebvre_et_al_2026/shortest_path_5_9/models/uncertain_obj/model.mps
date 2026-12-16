NAME model
ROWS
 N  OBJ
 E  flow_cons_inner_nodes_2
 E  flow_cons_inner_nodes_3
 E  flow_cons_inner_nodes_4
 E  flow_cons_source
 E  flow_cons_target
COLUMNS
    MARKER    'MARKER'                 'INTORG'
    y_0_2      OBJ        35
    y_0_2      flow_cons_source 1
    y_0_2      flow_cons_inner_nodes_2 1
    y_0_3      OBJ        50.45
    y_0_3      flow_cons_source 1
    y_0_3      flow_cons_inner_nodes_3 1
    y_0_4      OBJ        19.92
    y_0_4      flow_cons_source 1
    y_0_4      flow_cons_inner_nodes_4 1
    y_1_2      OBJ        40.02
    y_1_2      flow_cons_target -1
    y_1_2      flow_cons_inner_nodes_2 1
    y_1_3      OBJ        12
    y_1_3      flow_cons_target -1
    y_1_3      flow_cons_inner_nodes_3 1
    y_2_0      OBJ        35
    y_2_0      flow_cons_source -1
    y_2_0      flow_cons_inner_nodes_2 -1
    y_2_1      OBJ        40.02
    y_2_1      flow_cons_target 1
    y_2_1      flow_cons_inner_nodes_2 -1
    y_2_3      OBJ        39.12
    y_2_3      flow_cons_inner_nodes_3 1
    y_2_3      flow_cons_inner_nodes_2 -1
    y_2_4      OBJ        45.19
    y_2_4      flow_cons_inner_nodes_4 1
    y_2_4      flow_cons_inner_nodes_2 -1
    y_3_0      OBJ        50.45
    y_3_0      flow_cons_source -1
    y_3_0      flow_cons_inner_nodes_3 -1
    y_3_1      OBJ        12
    y_3_1      flow_cons_target 1
    y_3_1      flow_cons_inner_nodes_3 -1
    y_3_2      OBJ        39.12
    y_3_2      flow_cons_inner_nodes_3 -1
    y_3_2      flow_cons_inner_nodes_2 1
    y_3_4      OBJ        42.94
    y_3_4      flow_cons_inner_nodes_4 1
    y_3_4      flow_cons_inner_nodes_3 -1
    y_4_0      OBJ        19.92
    y_4_0      flow_cons_source -1
    y_4_0      flow_cons_inner_nodes_4 -1
    y_4_2      OBJ        45.19
    y_4_2      flow_cons_inner_nodes_4 -1
    y_4_2      flow_cons_inner_nodes_2 1
    y_4_3      OBJ        42.94
    y_4_3      flow_cons_inner_nodes_4 -1
    y_4_3      flow_cons_inner_nodes_3 1
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       flow_cons_inner_nodes_2 -0
    RHS       flow_cons_inner_nodes_3 -0
    RHS       flow_cons_inner_nodes_4 -0
    RHS       flow_cons_source 1
    RHS       flow_cons_target 1
BOUNDS
 LI BND       y_0_2      0
 UI BND       y_0_2      1
 LI BND       y_0_3      0
 UI BND       y_0_3      1
 LI BND       y_0_4      0
 UI BND       y_0_4      1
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
 LI BND       y_2_4      0
 UI BND       y_2_4      1
 LI BND       y_3_0      0
 UI BND       y_3_0      1
 LI BND       y_3_1      0
 UI BND       y_3_1      1
 LI BND       y_3_2      0
 UI BND       y_3_2      1
 LI BND       y_3_4      0
 UI BND       y_3_4      1
 LI BND       y_4_0      0
 UI BND       y_4_0      1
 LI BND       y_4_2      0
 UI BND       y_4_2      1
 LI BND       y_4_3      0
 UI BND       y_4_3      1
ENDATA
