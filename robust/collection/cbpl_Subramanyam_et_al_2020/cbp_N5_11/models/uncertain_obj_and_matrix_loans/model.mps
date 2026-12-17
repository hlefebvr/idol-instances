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
    x_0        OBJ        -0.546017807103532
    x_0        invest_once_0 1
    x_0        budget     2.73008903551766
    x_0        first_stage_budget 2.73008903551766
    x_1        OBJ        -1.94015015124131
    x_1        invest_once_1 1
    x_1        budget     9.70075075620656
    x_1        first_stage_budget 9.70075075620656
    x_2        OBJ        -0.0509947074585192
    x_2        invest_once_2 1
    x_2        budget     0.254973537292596
    x_2        first_stage_budget 0.254973537292596
    x_3        OBJ        -1.776087411795
    x_3        budget     8.88043705897502
    x_3        invest_once_3 1
    x_3        first_stage_budget 8.88043705897502
    x_4        OBJ        -1.41721768328262
    x_4        invest_once_4 1
    x_4        budget     7.08608841641309
    x_4        first_stage_budget 7.08608841641309
    y_0        OBJ        -0.436814245682825
    y_0        invest_once_0 1
    y_0        budget     2.73008903551766
    y_1        OBJ        -1.55212012099305
    y_1        invest_once_1 1
    y_1        budget     9.70075075620656
    y_2        OBJ        -0.0407957659668153
    y_2        invest_once_2 1
    y_2        budget     0.254973537292596
    y_3        OBJ        -1.420869929436
    y_3        invest_once_3 1
    y_3        budget     8.88043705897502
    y_4        OBJ        -1.13377414662609
    y_4        invest_once_4 1
    y_4        budget     7.08608841641309
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 14.3261694022025
    RHS       budget     14.3261694022025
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
