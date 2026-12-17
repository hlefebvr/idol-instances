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
    x_0        OBJ        -1.34358860256775
    x_0        invest_once_0 1
    x_0        budget     6.71794301283877
    x_0        first_stage_budget 6.71794301283877
    x_1        OBJ        -0.648165389768007
    x_1        invest_once_1 1
    x_1        budget     3.24082694884004
    x_1        first_stage_budget 3.24082694884004
    x_2        OBJ        -0.632439974014146
    x_2        invest_once_2 1
    x_2        budget     3.16219987007073
    x_2        first_stage_budget 3.16219987007073
    x_3        OBJ        -1.66663162042875
    x_3        budget     8.33315810214373
    x_3        invest_once_3 1
    x_3        first_stage_budget 8.33315810214373
    x_4        OBJ        -1.55160643458601
    x_4        invest_once_4 1
    x_4        budget     7.75803217293004
    x_4        first_stage_budget 7.75803217293004
    y_0        OBJ        -1.0748708820542
    y_0        invest_once_0 1
    y_0        budget     6.71794301283877
    y_1        OBJ        -0.518532311814406
    y_1        invest_once_1 1
    y_1        budget     3.24082694884004
    y_2        OBJ        -0.505951979211317
    y_2        invest_once_2 1
    y_2        budget     3.16219987007073
    y_3        OBJ        -1.333305296343
    y_3        invest_once_3 1
    y_3        budget     8.33315810214373
    y_4        OBJ        -1.24128514766881
    y_4        invest_once_4 1
    y_4        budget     7.75803217293004
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 14.6060800534117
    RHS       budget     14.6060800534117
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
