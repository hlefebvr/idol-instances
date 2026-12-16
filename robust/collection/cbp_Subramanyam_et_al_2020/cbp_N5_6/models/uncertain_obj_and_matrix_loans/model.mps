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
    x_0        OBJ        -1.57508430722053
    x_0        invest_once_0 1
    x_0        budget     7.87542153610265
    x_0        first_stage_budget 7.87542153610265
    x_1        OBJ        -1.21295092481957
    x_1        invest_once_1 1
    x_1        budget     6.06475462409785
    x_1        first_stage_budget 6.06475462409785
    x_2        OBJ        -0.436805696384124
    x_2        invest_once_2 1
    x_2        budget     2.18402848192062
    x_2        first_stage_budget 2.18402848192062
    x_3        OBJ        -0.910337634832398
    x_3        budget     4.55168817416199
    x_3        invest_once_3 1
    x_3        first_stage_budget 4.55168817416199
    x_4        OBJ        -1.75773947789879
    x_4        invest_once_4 1
    x_4        budget     8.78869738949393
    x_4        first_stage_budget 8.78869738949393
    y_0        OBJ        -1.26006744577642
    y_0        invest_once_0 1
    y_0        budget     7.87542153610265
    y_1        OBJ        -0.970360739855657
    y_1        invest_once_1 1
    y_1        budget     6.06475462409785
    y_2        OBJ        -0.349444557107299
    y_2        invest_once_2 1
    y_2        budget     2.18402848192062
    y_3        OBJ        -0.728270107865919
    y_3        invest_once_3 1
    y_3        budget     4.55168817416199
    y_4        OBJ        -1.40619158231903
    y_4        invest_once_4 1
    y_4        budget     8.78869738949393
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 14.7322951028885
    RHS       budget     14.7322951028885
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
