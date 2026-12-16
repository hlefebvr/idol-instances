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
    x_0        OBJ        -1.18568923303337
    x_0        invest_once_0 1
    x_0        budget     5.92844616516683
    x_0        first_stage_budget 5.92844616516683
    x_1        OBJ        -1.6885314885132
    x_1        invest_once_1 1
    x_1        budget     8.44265744256598
    x_1        first_stage_budget 8.44265744256598
    x_2        OBJ        -1.71589123997966
    x_2        invest_once_2 1
    x_2        budget     8.5794561998983
    x_2        first_stage_budget 8.5794561998983
    x_3        OBJ        -1.69450347476866
    x_3        budget     8.47251737384331
    x_3        invest_once_3 1
    x_3        first_stage_budget 8.47251737384331
    x_4        OBJ        -1.24712739299222
    x_4        invest_once_4 1
    x_4        budget     6.23563696496108
    x_4        first_stage_budget 6.23563696496108
    y_0        OBJ        -0.948551386426692
    y_0        invest_once_0 1
    y_0        budget     5.92844616516683
    y_1        OBJ        -1.35082519081056
    y_1        invest_once_1 1
    y_1        budget     8.44265744256598
    y_2        OBJ        -1.37271299198373
    y_2        invest_once_2 1
    y_2        budget     8.5794561998983
    y_3        OBJ        -1.35560277981493
    y_3        invest_once_3 1
    y_3        budget     8.47251737384331
    y_4        OBJ        -0.997701914393773
    y_4        invest_once_4 1
    y_4        budget     6.23563696496108
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 18.8293570732177
    RHS       budget     18.8293570732177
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
