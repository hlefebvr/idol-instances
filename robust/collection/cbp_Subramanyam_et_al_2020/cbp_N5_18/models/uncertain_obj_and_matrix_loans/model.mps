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
    x_0        OBJ        -1.33646795030563
    x_0        invest_once_0 1
    x_0        budget     6.68233975152817
    x_0        first_stage_budget 6.68233975152817
    x_1        OBJ        -0.913769292003319
    x_1        invest_once_1 1
    x_1        budget     4.5688464600166
    x_1        first_stage_budget 4.5688464600166
    x_2        OBJ        -0.170133605733779
    x_2        invest_once_2 1
    x_2        budget     0.850668028668896
    x_2        first_stage_budget 0.850668028668896
    x_3        OBJ        -0.466347511799261
    x_3        budget     2.3317375589963
    x_3        invest_once_3 1
    x_3        first_stage_budget 2.3317375589963
    x_4        OBJ        -0.162743444141199
    x_4        invest_once_4 1
    x_4        budget     0.813717220705997
    x_4        first_stage_budget 0.813717220705997
    y_0        OBJ        -1.06917436024451
    y_0        invest_once_0 1
    y_0        budget     6.68233975152817
    y_1        OBJ        -0.731015433602656
    y_1        invest_once_1 1
    y_1        budget     4.5688464600166
    y_2        OBJ        -0.136106884587023
    y_2        invest_once_2 1
    y_2        budget     0.850668028668896
    y_3        OBJ        -0.373078009439409
    y_3        invest_once_3 1
    y_3        budget     2.3317375589963
    y_4        OBJ        -0.13019475531296
    y_4        invest_once_4 1
    y_4        budget     0.813717220705997
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 7.62365450995798
    RHS       budget     7.62365450995798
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
