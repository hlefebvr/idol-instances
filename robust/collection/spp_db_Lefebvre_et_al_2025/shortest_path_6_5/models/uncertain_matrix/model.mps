NAME model
ROWS
 N  OBJ
 E  flow_cons_source
 E  flow_cons_inner_nodes_1
 E  flow_cons_inner_nodes_2
 E  flow_cons_inner_nodes_3
 E  flow_cons_inner_nodes_4
 E  flow_cons_target
 G  epigraph
COLUMNS
    z          OBJ        1
    z          epigraph   1
    MARKER    'MARKER'                 'INTORG'
    y_0_3      OBJ        0
    y_0_3      flow_cons_inner_nodes_3 1
    y_0_3      epigraph   -24.08
    y_0_3      flow_cons_source 1
    y_0_4      OBJ        0
    y_0_4      flow_cons_inner_nodes_4 1
    y_0_4      epigraph   -45.62
    y_0_4      flow_cons_source 1
    y_1_2      OBJ        0
    y_1_2      epigraph   -4.24
    y_1_2      flow_cons_inner_nodes_2 1
    y_1_2      flow_cons_inner_nodes_1 -1
    y_1_3      OBJ        0
    y_1_3      epigraph   -39.85
    y_1_3      flow_cons_inner_nodes_3 1
    y_1_3      flow_cons_inner_nodes_1 -1
    y_1_4      OBJ        0
    y_1_4      epigraph   -23.26
    y_1_4      flow_cons_inner_nodes_4 1
    y_1_4      flow_cons_inner_nodes_1 -1
    y_1_5      OBJ        0
    y_1_5      epigraph   -9.43
    y_1_5      flow_cons_target 1
    y_1_5      flow_cons_inner_nodes_1 -1
    y_2_1      OBJ        0
    y_2_1      epigraph   -4.24
    y_2_1      flow_cons_inner_nodes_2 -1
    y_2_1      flow_cons_inner_nodes_1 1
    y_2_3      OBJ        0
    y_2_3      epigraph   -43.66
    y_2_3      flow_cons_inner_nodes_3 1
    y_2_3      flow_cons_inner_nodes_2 -1
    y_2_4      OBJ        0
    y_2_4      epigraph   -25
    y_2_4      flow_cons_inner_nodes_4 1
    y_2_4      flow_cons_inner_nodes_2 -1
    y_2_5      OBJ        0
    y_2_5      epigraph   -9.43
    y_2_5      flow_cons_target 1
    y_2_5      flow_cons_inner_nodes_2 -1
    y_3_0      OBJ        0
    y_3_0      flow_cons_inner_nodes_3 -1
    y_3_0      epigraph   -24.08
    y_3_0      flow_cons_source -1
    y_3_1      OBJ        0
    y_3_1      epigraph   -39.85
    y_3_1      flow_cons_inner_nodes_3 -1
    y_3_1      flow_cons_inner_nodes_1 1
    y_3_2      OBJ        0
    y_3_2      epigraph   -43.66
    y_3_2      flow_cons_inner_nodes_3 -1
    y_3_2      flow_cons_inner_nodes_2 1
    y_3_4      OBJ        0
    y_3_4      epigraph   -27.8
    y_3_4      flow_cons_inner_nodes_4 1
    y_3_4      flow_cons_inner_nodes_3 -1
    y_3_5      OBJ        0
    y_3_5      epigraph   -46.53
    y_3_5      flow_cons_target 1
    y_3_5      flow_cons_inner_nodes_3 -1
    y_4_0      OBJ        0
    y_4_0      flow_cons_inner_nodes_4 -1
    y_4_0      epigraph   -45.62
    y_4_0      flow_cons_source -1
    y_4_1      OBJ        0
    y_4_1      epigraph   -23.26
    y_4_1      flow_cons_inner_nodes_4 -1
    y_4_1      flow_cons_inner_nodes_1 1
    y_4_2      OBJ        0
    y_4_2      epigraph   -25
    y_4_2      flow_cons_inner_nodes_4 -1
    y_4_2      flow_cons_inner_nodes_2 1
    y_4_3      OBJ        0
    y_4_3      epigraph   -27.8
    y_4_3      flow_cons_inner_nodes_4 -1
    y_4_3      flow_cons_inner_nodes_3 1
    y_4_5      OBJ        0
    y_4_5      epigraph   -32.65
    y_4_5      flow_cons_target 1
    y_4_5      flow_cons_inner_nodes_4 -1
    y_5_1      OBJ        0
    y_5_1      epigraph   -9.43
    y_5_1      flow_cons_target -1
    y_5_1      flow_cons_inner_nodes_1 1
    y_5_2      OBJ        0
    y_5_2      epigraph   -9.43
    y_5_2      flow_cons_target -1
    y_5_2      flow_cons_inner_nodes_2 1
    y_5_3      OBJ        0
    y_5_3      epigraph   -46.53
    y_5_3      flow_cons_target -1
    y_5_3      flow_cons_inner_nodes_3 1
    y_5_4      OBJ        0
    y_5_4      epigraph   -32.65
    y_5_4      flow_cons_target -1
    y_5_4      flow_cons_inner_nodes_4 1
    x_0_3      OBJ        4
    x_0_4      OBJ        4
    x_1_2      OBJ        4
    x_1_3      OBJ        4
    x_1_4      OBJ        4
    x_1_5      OBJ        4
    x_2_1      OBJ        4
    x_2_3      OBJ        4
    x_2_4      OBJ        4
    x_2_5      OBJ        4
    x_3_0      OBJ        4
    x_3_1      OBJ        4
    x_3_2      OBJ        4
    x_3_4      OBJ        4
    x_3_5      OBJ        4
    x_4_0      OBJ        4
    x_4_1      OBJ        4
    x_4_2      OBJ        4
    x_4_3      OBJ        4
    x_4_5      OBJ        4
    x_5_1      OBJ        4
    x_5_2      OBJ        4
    x_5_3      OBJ        4
    x_5_4      OBJ        4
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       flow_cons_source 1
    RHS       flow_cons_inner_nodes_1 -0
    RHS       flow_cons_inner_nodes_2 -0
    RHS       flow_cons_inner_nodes_3 -0
    RHS       flow_cons_inner_nodes_4 -0
    RHS       flow_cons_target 1
    RHS       epigraph   -0
BOUNDS
 LI BND       y_0_3      0
 UI BND       y_0_3      1
 LI BND       y_0_4      0
 UI BND       y_0_4      1
 LI BND       y_1_2      0
 UI BND       y_1_2      1
 LI BND       y_1_3      0
 UI BND       y_1_3      1
 LI BND       y_1_4      0
 UI BND       y_1_4      1
 LI BND       y_1_5      0
 UI BND       y_1_5      1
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
 LI BND       y_4_0      0
 UI BND       y_4_0      1
 LI BND       y_4_1      0
 UI BND       y_4_1      1
 LI BND       y_4_2      0
 UI BND       y_4_2      1
 LI BND       y_4_3      0
 UI BND       y_4_3      1
 LI BND       y_4_5      0
 UI BND       y_4_5      1
 LI BND       y_5_1      0
 UI BND       y_5_1      1
 LI BND       y_5_2      0
 UI BND       y_5_2      1
 LI BND       y_5_3      0
 UI BND       y_5_3      1
 LI BND       y_5_4      0
 UI BND       y_5_4      1
 LI BND       x_0_3      0
 UI BND       x_0_3      1
 LI BND       x_0_4      0
 UI BND       x_0_4      1
 LI BND       x_1_2      0
 UI BND       x_1_2      1
 LI BND       x_1_3      0
 UI BND       x_1_3      1
 LI BND       x_1_4      0
 UI BND       x_1_4      1
 LI BND       x_1_5      0
 UI BND       x_1_5      1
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
 LI BND       x_4_0      0
 UI BND       x_4_0      1
 LI BND       x_4_1      0
 UI BND       x_4_1      1
 LI BND       x_4_2      0
 UI BND       x_4_2      1
 LI BND       x_4_3      0
 UI BND       x_4_3      1
 LI BND       x_4_5      0
 UI BND       x_4_5      1
 LI BND       x_5_1      0
 UI BND       x_5_1      1
 LI BND       x_5_2      0
 UI BND       x_5_2      1
 LI BND       x_5_3      0
 UI BND       x_5_3      1
 LI BND       x_5_4      0
 UI BND       x_5_4      1
 LO BND       z          0
 UP BND       z          994.65
ENDATA
