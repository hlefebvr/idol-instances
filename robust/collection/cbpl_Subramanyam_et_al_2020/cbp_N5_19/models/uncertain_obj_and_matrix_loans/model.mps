NAME model
ROWS
 N  OBJ
 L  first_stage_budget
 L  budget
 L  invest_once_0
 L  invest_once_1
 L  invest_once_2
 L  invest_once_3
 L  invest_once_4
COLUMNS
    x0         OBJ        0.12
    x0         budget     -1
    x0         first_stage_budget -1
    y0         OBJ        0.144
    y0         budget     -1
    MARKER    'MARKER'                 'INTORG'
    x_0        OBJ        -1.77041455205085
    x_0        invest_once_0 1
    x_0        budget     8.85207276025428
    x_0        first_stage_budget 8.85207276025428
    x_1        OBJ        -1.68970716659772
    x_1        invest_once_1 1
    x_1        budget     8.44853583298858
    x_1        first_stage_budget 8.44853583298858
    x_2        OBJ        -1.02025600684971
    x_2        invest_once_2 1
    x_2        budget     5.10128003424853
    x_2        first_stage_budget 5.10128003424853
    x_3        OBJ        -0.255377288973106
    x_3        budget     1.27688644486553
    x_3        invest_once_3 1
    x_3        first_stage_budget 1.27688644486553
    x_4        OBJ        -1.24294606007589
    x_4        invest_once_4 1
    x_4        budget     6.21473030037944
    x_4        first_stage_budget 6.21473030037944
    y_0        OBJ        -1.41633164164068
    y_0        invest_once_0 1
    y_0        budget     8.85207276025428
    y_1        OBJ        -1.35176573327817
    y_1        invest_once_1 1
    y_1        budget     8.44853583298858
    y_2        OBJ        -0.816204805479764
    y_2        invest_once_2 1
    y_2        budget     5.10128003424853
    y_3        OBJ        -0.204301831178485
    y_3        invest_once_3 1
    y_3        budget     1.27688644486553
    y_4        OBJ        -0.994356848060711
    y_4        invest_once_4 1
    y_4        budget     6.21473030037944
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 14.9467526863682
    RHS       budget     14.9467526863682
    RHS       invest_once_0 1
    RHS       invest_once_1 1
    RHS       invest_once_2 1
    RHS       invest_once_3 1
    RHS       invest_once_4 1
BOUNDS
 LI BND       x_0        0
 UI BND       x_0        1
 LI BND       x_1        0
 UI BND       x_1        1
 LI BND       x_2        0
 UI BND       x_2        1
 LI BND       x_3        0
 UI BND       x_3        1
 LI BND       x_4        0
 UI BND       x_4        1
 LI BND       y_0        0
 UI BND       y_0        1
 LI BND       y_1        0
 UI BND       y_1        1
 LI BND       y_2        0
 UI BND       y_2        1
 LI BND       y_3        0
 UI BND       y_3        1
 LI BND       y_4        0
 UI BND       y_4        1
 LO BND       x0         0
 LO BND       y0         0
ENDATA
