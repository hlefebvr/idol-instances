NAME model
ROWS
 N  OBJ
 E  flow_cons_source
 E  flow_cons_target
COLUMNS
    MARKER    'MARKER'                 'INTORG'
    y_0_1      OBJ        104.62
    y_0_1      flow_cons_target 1
    y_0_1      flow_cons_source 1
    y_1_0      OBJ        104.62
    y_1_0      flow_cons_target -1
    y_1_0      flow_cons_source -1
    x_0_1      OBJ        4
    x_1_0      OBJ        4
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       flow_cons_source 1
    RHS       flow_cons_target 1
BOUNDS
 LI BND       y_0_1      0
 UI BND       y_0_1      1
 LI BND       y_1_0      0
 UI BND       y_1_0      1
 LI BND       x_0_1      0
 UI BND       x_0_1      1
 LI BND       x_1_0      0
 UI BND       x_1_0      1
ENDATA
