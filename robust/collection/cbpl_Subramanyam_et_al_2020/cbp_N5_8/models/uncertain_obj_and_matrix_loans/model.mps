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
    x_0        OBJ        -0.25882467543107
    x_0        invest_once_0 1
    x_0        budget     1.29412337715535
    x_0        first_stage_budget 1.29412337715535
    x_1        OBJ        -1.15784477531164
    x_1        invest_once_1 1
    x_1        budget     5.78922387655821
    x_1        first_stage_budget 5.78922387655821
    x_2        OBJ        -0.184520340312182
    x_2        invest_once_2 1
    x_2        budget     0.92260170156091
    x_2        first_stage_budget 0.92260170156091
    x_3        OBJ        -1.82108943790985
    x_3        budget     9.10544718954924
    x_3        invest_once_3 1
    x_3        first_stage_budget 9.10544718954924
    x_4        OBJ        -0.165943489820716
    x_4        invest_once_4 1
    x_4        budget     0.829717449103578
    x_4        first_stage_budget 0.829717449103578
    y_0        OBJ        -0.207059740344856
    y_0        invest_once_0 1
    y_0        budget     1.29412337715535
    y_1        OBJ        -0.926275820249313
    y_1        invest_once_1 1
    y_1        budget     5.78922387655821
    y_2        OBJ        -0.147616272249746
    y_2        invest_once_2 1
    y_2        budget     0.92260170156091
    y_3        OBJ        -1.45687155032788
    y_3        invest_once_3 1
    y_3        budget     9.10544718954924
    y_4        OBJ        -0.132754791856573
    y_4        invest_once_4 1
    y_4        budget     0.829717449103578
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 8.97055679696365
    RHS       budget     8.97055679696365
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
