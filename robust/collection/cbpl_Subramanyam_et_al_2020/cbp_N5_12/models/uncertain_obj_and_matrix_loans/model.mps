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
    x_0        OBJ        -0.454167942052103
    x_0        invest_once_0 1
    x_0        budget     2.27083971026052
    x_0        first_stage_budget 2.27083971026052
    x_1        OBJ        -0.909719752449168
    x_1        invest_once_1 1
    x_1        budget     4.54859876224584
    x_1        first_stage_budget 4.54859876224584
    x_2        OBJ        -1.94416501028482
    x_2        invest_once_2 1
    x_2        budget     9.72082505142408
    x_2        first_stage_budget 9.72082505142408
    x_3        OBJ        -1.66763646834937
    x_3        budget     8.33818234174684
    x_3        invest_once_3 1
    x_3        first_stage_budget 8.33818234174684
    x_4        OBJ        -1.82958132771904
    x_4        invest_once_4 1
    x_4        budget     9.14790663859521
    x_4        first_stage_budget 9.14790663859521
    y_0        OBJ        -0.363334353641683
    y_0        invest_once_0 1
    y_0        budget     2.27083971026052
    y_1        OBJ        -0.727775801959335
    y_1        invest_once_1 1
    y_1        budget     4.54859876224584
    y_2        OBJ        -1.55533200822785
    y_2        invest_once_2 1
    y_2        budget     9.72082505142408
    y_3        OBJ        -1.3341091746795
    y_3        invest_once_3 1
    y_3        budget     8.33818234174684
    y_4        OBJ        -1.46366506217523
    y_4        invest_once_4 1
    y_4        budget     9.14790663859521
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 17.0131762521362
    RHS       budget     17.0131762521362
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
