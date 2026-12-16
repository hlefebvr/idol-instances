NAME model
ROWS
 N  OBJ
 E  flow_cons_inner_nodes_0
 E  flow_cons_inner_nodes_1
 E  flow_cons_inner_nodes_2
 E  flow_cons_source
 E  flow_cons_target
 G  epigraph
COLUMNS
    z          OBJ        1
    z          epigraph   1
    MARKER    'MARKER'                 'INTORG'
    y_0_1      OBJ        0
    y_0_1      flow_cons_inner_nodes_1 1
    y_0_1      epigraph   -49.98
    y_0_1      flow_cons_inner_nodes_0 -1
    y_0_2      OBJ        0
    y_0_2      flow_cons_inner_nodes_2 1
    y_0_2      epigraph   -62.77
    y_0_2      flow_cons_inner_nodes_0 -1
    y_0_3      OBJ        0
    y_0_3      flow_cons_source -1
    y_0_3      epigraph   -64.07
    y_0_3      flow_cons_inner_nodes_0 -1
    y_0_4      OBJ        0
    y_0_4      flow_cons_target 1
    y_0_4      epigraph   -31.89
    y_0_4      flow_cons_inner_nodes_0 -1
    y_1_0      OBJ        0
    y_1_0      flow_cons_inner_nodes_1 -1
    y_1_0      epigraph   -49.98
    y_1_0      flow_cons_inner_nodes_0 1
    y_1_2      OBJ        0
    y_1_2      epigraph   -16.55
    y_1_2      flow_cons_inner_nodes_2 1
    y_1_2      flow_cons_inner_nodes_1 -1
    y_1_3      OBJ        0
    y_1_3      epigraph   -22.02
    y_1_3      flow_cons_source -1
    y_1_3      flow_cons_inner_nodes_1 -1
    y_1_4      OBJ        0
    y_1_4      epigraph   -71.11
    y_1_4      flow_cons_target 1
    y_1_4      flow_cons_inner_nodes_1 -1
    y_2_0      OBJ        0
    y_2_0      flow_cons_inner_nodes_2 -1
    y_2_0      epigraph   -62.77
    y_2_0      flow_cons_inner_nodes_0 1
    y_2_1      OBJ        0
    y_2_1      epigraph   -16.55
    y_2_1      flow_cons_inner_nodes_2 -1
    y_2_1      flow_cons_inner_nodes_1 1
    y_2_3      OBJ        0
    y_2_3      epigraph   -30.68
    y_2_3      flow_cons_source -1
    y_2_3      flow_cons_inner_nodes_2 -1
    y_3_0      OBJ        0
    y_3_0      flow_cons_source 1
    y_3_0      epigraph   -64.07
    y_3_0      flow_cons_inner_nodes_0 1
    y_3_1      OBJ        0
    y_3_1      epigraph   -22.02
    y_3_1      flow_cons_source 1
    y_3_1      flow_cons_inner_nodes_1 1
    y_3_2      OBJ        0
    y_3_2      epigraph   -30.68
    y_3_2      flow_cons_source 1
    y_3_2      flow_cons_inner_nodes_2 1
    y_4_0      OBJ        0
    y_4_0      flow_cons_target -1
    y_4_0      epigraph   -31.89
    y_4_0      flow_cons_inner_nodes_0 1
    y_4_1      OBJ        0
    y_4_1      epigraph   -71.11
    y_4_1      flow_cons_target -1
    y_4_1      flow_cons_inner_nodes_1 1
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       flow_cons_inner_nodes_0 -0
    RHS       flow_cons_inner_nodes_1 -0
    RHS       flow_cons_inner_nodes_2 -0
    RHS       flow_cons_source 1
    RHS       flow_cons_target 1
    RHS       epigraph   -0
BOUNDS
 LI BND       y_0_1      0
 UI BND       y_0_1      1
 LI BND       y_0_2      0
 UI BND       y_0_2      1
 LI BND       y_0_3      0
 UI BND       y_0_3      1
 LI BND       y_0_4      0
 UI BND       y_0_4      1
 LI BND       y_1_0      0
 UI BND       y_1_0      1
 LI BND       y_1_2      0
 UI BND       y_1_2      1
 LI BND       y_1_3      0
 UI BND       y_1_3      1
 LI BND       y_1_4      0
 UI BND       y_1_4      1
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
 LI BND       y_4_0      0
 UI BND       y_4_0      1
 LI BND       y_4_1      0
 UI BND       y_4_1      1
 LO BND       z          0
 UP BND       z          844.7494
ENDATA
