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
    x_0        OBJ        -1.00005258767153
    x_0        invest_once_0 1
    x_0        budget     5.00026293835764
    x_0        first_stage_budget 5.00026293835764
    x_1        OBJ        -0.100740117775965
    x_1        invest_once_1 1
    x_1        budget     0.503700588879824
    x_1        first_stage_budget 0.503700588879824
    x_2        OBJ        -1.39819615547416
    x_2        invest_once_2 1
    x_2        budget     6.99098077737081
    x_2        first_stage_budget 6.99098077737081
    x_3        OBJ        -1.98479279141775
    x_3        budget     9.92396395708875
    x_3        invest_once_3 1
    x_3        first_stage_budget 9.92396395708875
    x_4        OBJ        -0.534525068446162
    x_4        invest_once_4 1
    x_4        budget     2.67262534223081
    x_4        first_stage_budget 2.67262534223081
    y_0        OBJ        -0.800042070137223
    y_0        invest_once_0 1
    y_0        budget     5.00026293835764
    y_1        OBJ        -0.0805920942207718
    y_1        invest_once_1 1
    y_1        budget     0.503700588879824
    y_2        OBJ        -1.11855692437933
    y_2        invest_once_2 1
    y_2        budget     6.99098077737081
    y_3        OBJ        -1.5878342331342
    y_3        invest_once_3 1
    y_3        budget     9.92396395708875
    y_4        OBJ        -0.42762005475693
    y_4        invest_once_4 1
    y_4        budget     2.67262534223081
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 12.5457668019639
    RHS       budget     12.5457668019639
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
