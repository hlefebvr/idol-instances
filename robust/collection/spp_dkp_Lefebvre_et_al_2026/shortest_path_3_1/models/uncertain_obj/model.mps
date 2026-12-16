NAME model
ROWS
 N  OBJ
 E  flow_cons_inner_nodes_2
 E  flow_cons_source
 E  flow_cons_target
COLUMNS
    MARKER    'MARKER'                 'INTORG'
    y_0_1      OBJ        104.62
    y_0_1      flow_cons_target 1
    y_0_1      flow_cons_source 1
    y_0_2      OBJ        26.93
    y_0_2      flow_cons_source 1
    y_0_2      flow_cons_inner_nodes_2 1
    y_1_0      OBJ        104.62
    y_1_0      flow_cons_target -1
    y_1_0      flow_cons_source -1
    y_1_2      OBJ        80.53
    y_1_2      flow_cons_target -1
    y_1_2      flow_cons_inner_nodes_2 1
    y_2_0      OBJ        26.93
    y_2_0      flow_cons_source -1
    y_2_0      flow_cons_inner_nodes_2 -1
    y_2_1      OBJ        80.53
    y_2_1      flow_cons_target 1
    y_2_1      flow_cons_inner_nodes_2 -1
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       flow_cons_inner_nodes_2 -0
    RHS       flow_cons_source 1
    RHS       flow_cons_target 1
BOUNDS
 LI BND       y_0_1      0
 UI BND       y_0_1      1
 LI BND       y_0_2      0
 UI BND       y_0_2      1
 LI BND       y_1_0      0
 UI BND       y_1_0      1
 LI BND       y_1_2      0
 UI BND       y_1_2      1
 LI BND       y_2_0      0
 UI BND       y_2_0      1
 LI BND       y_2_1      0
 UI BND       y_2_1      1
ENDATA
