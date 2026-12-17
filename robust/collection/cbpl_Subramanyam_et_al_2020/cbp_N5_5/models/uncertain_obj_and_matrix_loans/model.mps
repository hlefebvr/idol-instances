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
    x_0        OBJ        -0.912259545155238
    x_0        invest_once_0 1
    x_0        budget     4.56129772577619
    x_0        first_stage_budget 4.56129772577619
    x_1        OBJ        -0.966817235428602
    x_1        invest_once_1 1
    x_1        budget     4.83408617714301
    x_1        first_stage_budget 4.83408617714301
    x_2        OBJ        -1.57747884291015
    x_2        invest_once_2 1
    x_2        budget     7.88739421455075
    x_2        first_stage_budget 7.88739421455075
    x_3        OBJ        -0.458883658492645
    x_3        budget     2.29441829246322
    x_3        invest_once_3 1
    x_3        first_stage_budget 2.29441829246322
    x_4        OBJ        -1.76059520930557
    x_4        invest_once_4 1
    x_4        budget     8.80297604652787
    x_4        first_stage_budget 8.80297604652787
    y_0        OBJ        -0.729807636124191
    y_0        invest_once_0 1
    y_0        budget     4.56129772577619
    y_1        OBJ        -0.773453788342881
    y_1        invest_once_1 1
    y_1        budget     4.83408617714301
    y_2        OBJ        -1.26198307432812
    y_2        invest_once_2 1
    y_2        budget     7.88739421455075
    y_3        OBJ        -0.367106926794116
    y_3        invest_once_3 1
    y_3        budget     2.29441829246322
    y_4        OBJ        -1.40847616744446
    y_4        invest_once_4 1
    y_4        budget     8.80297604652787
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 14.1900862282305
    RHS       budget     14.1900862282305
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
