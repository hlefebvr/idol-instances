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
    x_0        OBJ        -1.10363251044921
    x_0        invest_once_0 1
    x_0        budget     5.51816255224606
    x_0        first_stage_budget 5.51816255224606
    x_1        OBJ        -0.0672501877762029
    x_1        invest_once_1 1
    x_1        budget     0.336250938881015
    x_1        first_stage_budget 0.336250938881015
    x_2        OBJ        -1.93792353228349
    x_2        invest_once_2 1
    x_2        budget     9.68961766141746
    x_2        first_stage_budget 9.68961766141746
    x_3        OBJ        -0.641994487797889
    x_3        budget     3.20997243898945
    x_3        invest_once_3 1
    x_3        first_stage_budget 3.20997243898945
    x_4        OBJ        -0.442525365590778
    x_4        invest_once_4 1
    x_4        budget     2.21262682795389
    x_4        first_stage_budget 2.21262682795389
    y_0        OBJ        -0.88290600835937
    y_0        invest_once_0 1
    y_0        budget     5.51816255224606
    y_1        OBJ        -0.0538001502209623
    y_1        invest_once_1 1
    y_1        budget     0.336250938881015
    y_2        OBJ        -1.55033882582679
    y_2        invest_once_2 1
    y_2        budget     9.68961766141746
    y_3        OBJ        -0.513595590238312
    y_3        invest_once_3 1
    y_3        budget     3.20997243898945
    y_4        OBJ        -0.354020292472623
    y_4        invest_once_4 1
    y_4        budget     2.21262682795389
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 10.4833152097439
    RHS       budget     10.4833152097439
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
