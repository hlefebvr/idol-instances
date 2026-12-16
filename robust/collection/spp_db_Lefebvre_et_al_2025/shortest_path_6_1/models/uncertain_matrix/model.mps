NAME model
ROWS
 N  OBJ
 E  flow_cons_source
 E  flow_cons_inner_nodes_1
 E  flow_cons_inner_nodes_2
 E  flow_cons_inner_nodes_3
 E  flow_cons_target
 E  flow_cons_inner_nodes_5
 G  epigraph
COLUMNS
    z          OBJ        1
    z          epigraph   1
    MARKER    'MARKER'                 'INTORG'
    y_0_2      OBJ        0
    y_0_2      flow_cons_inner_nodes_2 1
    y_0_2      epigraph   -26.93
    y_0_2      flow_cons_source 1
    y_0_3      OBJ        0
    y_0_3      flow_cons_inner_nodes_3 1
    y_0_3      epigraph   -65.19
    y_0_3      flow_cons_source 1
    y_0_5      OBJ        0
    y_0_5      epigraph   -23.41
    y_0_5      flow_cons_inner_nodes_5 1
    y_0_5      flow_cons_source 1
    y_1_2      OBJ        0
    y_1_2      epigraph   -80.53
    y_1_2      flow_cons_inner_nodes_2 1
    y_1_2      flow_cons_inner_nodes_1 -1
    y_1_3      OBJ        0
    y_1_3      epigraph   -43.68
    y_1_3      flow_cons_inner_nodes_3 1
    y_1_3      flow_cons_inner_nodes_1 -1
    y_1_4      OBJ        0
    y_1_4      epigraph   -4
    y_1_4      flow_cons_target 1
    y_1_4      flow_cons_inner_nodes_1 -1
    y_1_5      OBJ        0
    y_1_5      epigraph   -86.31
    y_1_5      flow_cons_inner_nodes_5 1
    y_1_5      flow_cons_inner_nodes_1 -1
    y_2_0      OBJ        0
    y_2_0      flow_cons_inner_nodes_2 -1
    y_2_0      epigraph   -26.93
    y_2_0      flow_cons_source -1
    y_2_1      OBJ        0
    y_2_1      epigraph   -80.53
    y_2_1      flow_cons_inner_nodes_2 -1
    y_2_1      flow_cons_inner_nodes_1 1
    y_2_3      OBJ        0
    y_2_3      epigraph   -38.95
    y_2_3      flow_cons_inner_nodes_3 1
    y_2_3      flow_cons_inner_nodes_2 -1
    y_2_4      OBJ        0
    y_2_4      epigraph   -82.49
    y_2_4      flow_cons_target 1
    y_2_4      flow_cons_inner_nodes_2 -1
    y_2_5      OBJ        0
    y_2_5      epigraph   -6.08
    y_2_5      flow_cons_inner_nodes_5 1
    y_2_5      flow_cons_inner_nodes_2 -1
    y_3_0      OBJ        0
    y_3_0      flow_cons_inner_nodes_3 -1
    y_3_0      epigraph   -65.19
    y_3_0      flow_cons_source -1
    y_3_1      OBJ        0
    y_3_1      epigraph   -43.68
    y_3_1      flow_cons_inner_nodes_3 -1
    y_3_1      flow_cons_inner_nodes_1 1
    y_3_2      OBJ        0
    y_3_2      epigraph   -38.95
    y_3_2      flow_cons_inner_nodes_3 -1
    y_3_2      flow_cons_inner_nodes_2 1
    y_3_4      OBJ        0
    y_3_4      epigraph   -44.94
    y_3_4      flow_cons_target 1
    y_3_4      flow_cons_inner_nodes_3 -1
    y_3_5      OBJ        0
    y_3_5      epigraph   -44.2
    y_3_5      flow_cons_inner_nodes_5 1
    y_3_5      flow_cons_inner_nodes_3 -1
    y_4_1      OBJ        0
    y_4_1      epigraph   -4
    y_4_1      flow_cons_target -1
    y_4_1      flow_cons_inner_nodes_1 1
    y_4_2      OBJ        0
    y_4_2      epigraph   -82.49
    y_4_2      flow_cons_target -1
    y_4_2      flow_cons_inner_nodes_2 1
    y_4_3      OBJ        0
    y_4_3      epigraph   -44.94
    y_4_3      flow_cons_target -1
    y_4_3      flow_cons_inner_nodes_3 1
    y_5_0      OBJ        0
    y_5_0      epigraph   -23.41
    y_5_0      flow_cons_inner_nodes_5 -1
    y_5_0      flow_cons_source -1
    y_5_1      OBJ        0
    y_5_1      epigraph   -86.31
    y_5_1      flow_cons_inner_nodes_5 -1
    y_5_1      flow_cons_inner_nodes_1 1
    y_5_2      OBJ        0
    y_5_2      epigraph   -6.08
    y_5_2      flow_cons_inner_nodes_5 -1
    y_5_2      flow_cons_inner_nodes_2 1
    y_5_3      OBJ        0
    y_5_3      epigraph   -44.2
    y_5_3      flow_cons_inner_nodes_5 -1
    y_5_3      flow_cons_inner_nodes_3 1
    x_0_2      OBJ        4
    x_0_3      OBJ        4
    x_0_5      OBJ        4
    x_1_2      OBJ        4
    x_1_3      OBJ        4
    x_1_4      OBJ        4
    x_1_5      OBJ        4
    x_2_0      OBJ        4
    x_2_1      OBJ        4
    x_2_3      OBJ        4
    x_2_4      OBJ        4
    x_2_5      OBJ        4
    x_3_0      OBJ        4
    x_3_1      OBJ        4
    x_3_2      OBJ        4
    x_3_4      OBJ        4
    x_3_5      OBJ        4
    x_4_1      OBJ        4
    x_4_2      OBJ        4
    x_4_3      OBJ        4
    x_5_0      OBJ        4
    x_5_1      OBJ        4
    x_5_2      OBJ        4
    x_5_3      OBJ        4
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       flow_cons_source 1
    RHS       flow_cons_inner_nodes_1 -0
    RHS       flow_cons_inner_nodes_2 -0
    RHS       flow_cons_inner_nodes_3 -0
    RHS       flow_cons_target 1
    RHS       flow_cons_inner_nodes_5 -0
    RHS       epigraph   -0
BOUNDS
 LI BND       y_0_2      0
 UI BND       y_0_2      1
 LI BND       y_0_3      0
 UI BND       y_0_3      1
 LI BND       y_0_5      0
 UI BND       y_0_5      1
 LI BND       y_1_2      0
 UI BND       y_1_2      1
 LI BND       y_1_3      0
 UI BND       y_1_3      1
 LI BND       y_1_4      0
 UI BND       y_1_4      1
 LI BND       y_1_5      0
 UI BND       y_1_5      1
 LI BND       y_2_0      0
 UI BND       y_2_0      1
 LI BND       y_2_1      0
 UI BND       y_2_1      1
 LI BND       y_2_3      0
 UI BND       y_2_3      1
 LI BND       y_2_4      0
 UI BND       y_2_4      1
 LI BND       y_2_5      0
 UI BND       y_2_5      1
 LI BND       y_3_0      0
 UI BND       y_3_0      1
 LI BND       y_3_1      0
 UI BND       y_3_1      1
 LI BND       y_3_2      0
 UI BND       y_3_2      1
 LI BND       y_3_4      0
 UI BND       y_3_4      1
 LI BND       y_3_5      0
 UI BND       y_3_5      1
 LI BND       y_4_1      0
 UI BND       y_4_1      1
 LI BND       y_4_2      0
 UI BND       y_4_2      1
 LI BND       y_4_3      0
 UI BND       y_4_3      1
 LI BND       y_5_0      0
 UI BND       y_5_0      1
 LI BND       y_5_1      0
 UI BND       y_5_1      1
 LI BND       y_5_2      0
 UI BND       y_5_2      1
 LI BND       y_5_3      0
 UI BND       y_5_3      1
 LI BND       x_0_2      0
 UI BND       x_0_2      1
 LI BND       x_0_3      0
 UI BND       x_0_3      1
 LI BND       x_0_5      0
 UI BND       x_0_5      1
 LI BND       x_1_2      0
 UI BND       x_1_2      1
 LI BND       x_1_3      0
 UI BND       x_1_3      1
 LI BND       x_1_4      0
 UI BND       x_1_4      1
 LI BND       x_1_5      0
 UI BND       x_1_5      1
 LI BND       x_2_0      0
 UI BND       x_2_0      1
 LI BND       x_2_1      0
 UI BND       x_2_1      1
 LI BND       x_2_3      0
 UI BND       x_2_3      1
 LI BND       x_2_4      0
 UI BND       x_2_4      1
 LI BND       x_2_5      0
 UI BND       x_2_5      1
 LI BND       x_3_0      0
 UI BND       x_3_0      1
 LI BND       x_3_1      0
 UI BND       x_3_1      1
 LI BND       x_3_2      0
 UI BND       x_3_2      1
 LI BND       x_3_4      0
 UI BND       x_3_4      1
 LI BND       x_3_5      0
 UI BND       x_3_5      1
 LI BND       x_4_1      0
 UI BND       x_4_1      1
 LI BND       x_4_2      0
 UI BND       x_4_2      1
 LI BND       x_4_3      0
 UI BND       x_4_3      1
 LI BND       x_5_0      0
 UI BND       x_5_0      1
 LI BND       x_5_1      0
 UI BND       x_5_1      1
 LI BND       x_5_2      0
 UI BND       x_5_2      1
 LI BND       x_5_3      0
 UI BND       x_5_3      1
 LO BND       z          0
 UP BND       z          1640.13
ENDATA
