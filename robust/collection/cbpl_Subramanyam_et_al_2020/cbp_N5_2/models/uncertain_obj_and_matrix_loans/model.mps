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
    x_0        OBJ        -0.0187134036415112
    x_0        invest_once_0 1
    x_0        budget     0.093567018207556
    x_0        first_stage_budget 0.093567018207556
    x_1        OBJ        -1.68468415861363
    x_1        invest_once_1 1
    x_1        budget     8.42342079306815
    x_1        first_stage_budget 8.42342079306815
    x_2        OBJ        -1.29434827721296
    x_2        invest_once_2 1
    x_2        budget     6.47174138606479
    x_2        first_stage_budget 6.47174138606479
    x_3        OBJ        -1.68277224466034
    x_3        budget     8.41386122330168
    x_3        invest_once_3 1
    x_3        first_stage_budget 8.41386122330168
    x_4        OBJ        -0.529460328765868
    x_4        invest_once_4 1
    x_4        budget     2.64730164382934
    x_4        first_stage_budget 2.64730164382934
    y_0        OBJ        -0.014970722913209
    y_0        invest_once_0 1
    y_0        budget     0.093567018207556
    y_1        OBJ        -1.3477473268909
    y_1        invest_once_1 1
    y_1        budget     8.42342079306815
    y_2        OBJ        -1.03547862177037
    y_2        invest_once_2 1
    y_2        budget     6.47174138606479
    y_3        OBJ        -1.34621779572827
    y_3        invest_once_3 1
    y_3        budget     8.41386122330168
    y_4        OBJ        -0.423568263012695
    y_4        invest_once_4 1
    y_4        budget     2.64730164382934
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 13.0249460322358
    RHS       budget     13.0249460322358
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
