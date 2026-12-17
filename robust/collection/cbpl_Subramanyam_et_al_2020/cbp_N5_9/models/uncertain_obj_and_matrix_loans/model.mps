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
    x_0        OBJ        -0.111931660889724
    x_0        invest_once_0 1
    x_0        budget     0.559658304448618
    x_0        first_stage_budget 0.559658304448618
    x_1        OBJ        -0.173064979876718
    x_1        invest_once_1 1
    x_1        budget     0.86532489938359
    x_1        first_stage_budget 0.86532489938359
    x_2        OBJ        -0.474346581023533
    x_2        invest_once_2 1
    x_2        budget     2.37173290511766
    x_2        first_stage_budget 2.37173290511766
    x_3        OBJ        -1.67902594228017
    x_3        budget     8.39512971140087
    x_3        invest_once_3 1
    x_3        first_stage_budget 8.39512971140087
    x_4        OBJ        -1.0447410652568
    x_4        invest_once_4 1
    x_4        budget     5.22370532628399
    x_4        first_stage_budget 5.22370532628399
    y_0        OBJ        -0.0895453287117788
    y_0        invest_once_0 1
    y_0        budget     0.559658304448618
    y_1        OBJ        -0.138451983901374
    y_1        invest_once_1 1
    y_1        budget     0.86532489938359
    y_2        OBJ        -0.379477264818826
    y_2        invest_once_2 1
    y_2        budget     2.37173290511766
    y_3        OBJ        -1.34322075382414
    y_3        invest_once_3 1
    y_3        budget     8.39512971140087
    y_4        OBJ        -0.835792852205438
    y_4        invest_once_4 1
    y_4        budget     5.22370532628399
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 8.70777557331736
    RHS       budget     8.70777557331736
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
