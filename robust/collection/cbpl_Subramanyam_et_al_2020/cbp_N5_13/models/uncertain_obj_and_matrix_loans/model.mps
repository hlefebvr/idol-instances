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
    x_0        OBJ        -1.75698525982322
    x_0        invest_once_0 1
    x_0        budget     8.78492629911611
    x_0        first_stage_budget 8.78492629911611
    x_1        OBJ        -0.868311158865511
    x_1        invest_once_1 1
    x_1        budget     4.34155579432756
    x_1        first_stage_budget 4.34155579432756
    x_2        OBJ        -1.03522420444523
    x_2        invest_once_2 1
    x_2        budget     5.17612102222616
    x_2        first_stage_budget 5.17612102222616
    x_3        OBJ        -0.949335969081651
    x_3        budget     4.74667984540825
    x_3        invest_once_3 1
    x_3        first_stage_budget 4.74667984540825
    x_4        OBJ        -0.36872519501845
    x_4        invest_once_4 1
    x_4        budget     1.84362597509225
    x_4        first_stage_budget 1.84362597509225
    y_0        OBJ        -1.40558820785858
    y_0        invest_once_0 1
    y_0        budget     8.78492629911611
    y_1        OBJ        -0.694648927092409
    y_1        invest_once_1 1
    y_1        budget     4.34155579432756
    y_2        OBJ        -0.828179363556185
    y_2        invest_once_2 1
    y_2        budget     5.17612102222616
    y_3        OBJ        -0.759468775265321
    y_3        invest_once_3 1
    y_3        budget     4.74667984540825
    y_4        OBJ        -0.29498015601476
    y_4        invest_once_4 1
    y_4        budget     1.84362597509225
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 12.4464544680852
    RHS       budget     12.4464544680852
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
