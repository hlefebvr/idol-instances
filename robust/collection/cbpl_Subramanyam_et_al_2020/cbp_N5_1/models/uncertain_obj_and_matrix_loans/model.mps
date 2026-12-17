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
    x_0        OBJ        -0.34181917257171
    x_0        invest_once_0 1
    x_0        budget     1.70909586285855
    x_0        first_stage_budget 1.70909586285855
    x_1        OBJ        -0.716304340497769
    x_1        invest_once_1 1
    x_1        budget     3.58152170248884
    x_1        first_stage_budget 3.58152170248884
    x_2        OBJ        -1.5013722777967
    x_2        invest_once_2 1
    x_2        budget     7.5068613889835
    x_2        first_stage_budget 7.5068613889835
    x_3        OBJ        -1.21566133355509
    x_3        budget     6.07830666777545
    x_3        invest_once_3 1
    x_3        first_stage_budget 6.07830666777545
    x_4        OBJ        -0.650094455277413
    x_4        invest_once_4 1
    x_4        budget     3.25047227638706
    x_4        first_stage_budget 3.25047227638706
    y_0        OBJ        -0.273455338057368
    y_0        invest_once_0 1
    y_0        budget     1.70909586285855
    y_1        OBJ        -0.573043472398215
    y_1        invest_once_1 1
    y_1        budget     3.58152170248884
    y_2        OBJ        -1.20109782223736
    y_2        invest_once_2 1
    y_2        budget     7.5068613889835
    y_3        OBJ        -0.972529066844072
    y_3        invest_once_3 1
    y_3        budget     6.07830666777545
    y_4        OBJ        -0.52007556422193
    y_4        invest_once_4 1
    y_4        budget     3.25047227638706
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 11.0631289492467
    RHS       budget     11.0631289492467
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
