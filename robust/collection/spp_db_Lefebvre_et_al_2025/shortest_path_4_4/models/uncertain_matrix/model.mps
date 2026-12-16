NAME model
ROWS
 N  OBJ
 E  flow_cons_inner_nodes_0
 E  flow_cons_source
 E  flow_cons_target
 E  flow_cons_inner_nodes_3
 G  epigraph
COLUMNS
    z          OBJ        1
    z          epigraph   1
    MARKER    'MARKER'                 'INTORG'
    y_0_1      OBJ        0
    y_0_1      epigraph   -24.33
    y_0_1      flow_cons_source -1
    y_0_1      flow_cons_inner_nodes_0 -1
    y_0_2      OBJ        0
    y_0_2      epigraph   -69.57
    y_0_2      flow_cons_target 1
    y_0_2      flow_cons_inner_nodes_0 -1
    y_0_3      OBJ        0
    y_0_3      epigraph   -73.55
    y_0_3      flow_cons_inner_nodes_3 1
    y_0_3      flow_cons_inner_nodes_0 -1
    y_1_0      OBJ        0
    y_1_0      epigraph   -24.33
    y_1_0      flow_cons_source 1
    y_1_0      flow_cons_inner_nodes_0 1
    y_1_3      OBJ        0
    y_1_3      flow_cons_inner_nodes_3 1
    y_1_3      epigraph   -76.53
    y_1_3      flow_cons_source 1
    y_2_0      OBJ        0
    y_2_0      epigraph   -69.57
    y_2_0      flow_cons_target -1
    y_2_0      flow_cons_inner_nodes_0 1
    y_2_3      OBJ        0
    y_2_3      epigraph   -37.48
    y_2_3      flow_cons_inner_nodes_3 1
    y_2_3      flow_cons_target -1
    y_3_0      OBJ        0
    y_3_0      epigraph   -73.55
    y_3_0      flow_cons_inner_nodes_3 -1
    y_3_0      flow_cons_inner_nodes_0 1
    y_3_1      OBJ        0
    y_3_1      flow_cons_inner_nodes_3 -1
    y_3_1      epigraph   -76.53
    y_3_1      flow_cons_source -1
    y_3_2      OBJ        0
    y_3_2      epigraph   -37.48
    y_3_2      flow_cons_inner_nodes_3 -1
    y_3_2      flow_cons_target 1
    x_0_1      OBJ        4
    x_0_2      OBJ        4
    x_0_3      OBJ        4
    x_1_0      OBJ        4
    x_1_3      OBJ        4
    x_2_0      OBJ        4
    x_2_3      OBJ        4
    x_3_0      OBJ        4
    x_3_1      OBJ        4
    x_3_2      OBJ        4
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       flow_cons_inner_nodes_0 -0
    RHS       flow_cons_source 1
    RHS       flow_cons_target 1
    RHS       flow_cons_inner_nodes_3 -0
    RHS       epigraph   -0
BOUNDS
 LI BND       y_0_1      0
 UI BND       y_0_1      1
 LI BND       y_0_2      0
 UI BND       y_0_2      1
 LI BND       y_0_3      0
 UI BND       y_0_3      1
 LI BND       y_1_0      0
 UI BND       y_1_0      1
 LI BND       y_1_3      0
 UI BND       y_1_3      1
 LI BND       y_2_0      0
 UI BND       y_2_0      1
 LI BND       y_2_3      0
 UI BND       y_2_3      1
 LI BND       y_3_0      0
 UI BND       y_3_0      1
 LI BND       y_3_1      0
 UI BND       y_3_1      1
 LI BND       y_3_2      0
 UI BND       y_3_2      1
 LI BND       x_0_1      0
 UI BND       x_0_1      1
 LI BND       x_0_2      0
 UI BND       x_0_2      1
 LI BND       x_0_3      0
 UI BND       x_0_3      1
 LI BND       x_1_0      0
 UI BND       x_1_0      1
 LI BND       x_1_3      0
 UI BND       x_1_3      1
 LI BND       x_2_0      0
 UI BND       x_2_0      1
 LI BND       x_2_3      0
 UI BND       x_2_3      1
 LI BND       x_3_0      0
 UI BND       x_3_0      1
 LI BND       x_3_1      0
 UI BND       x_3_1      1
 LI BND       x_3_2      0
 UI BND       x_3_2      1
 LO BND       z          0
 UP BND       z          844.38
ENDATA
