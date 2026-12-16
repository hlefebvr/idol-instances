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
    x_0        OBJ        -0.0433774465055373
    x_0        invest_once_0 1
    x_0        budget     0.216887232527686
    x_0        first_stage_budget 0.216887232527686
    x_1        OBJ        -0.274502702635667
    x_1        invest_once_1 1
    x_1        budget     1.37251351317834
    x_1        first_stage_budget 1.37251351317834
    x_2        OBJ        -0.521257333658767
    x_2        invest_once_2 1
    x_2        budget     2.60628666829383
    x_2        first_stage_budget 2.60628666829383
    x_3        OBJ        -1.74216514011938
    x_3        budget     8.7108257005969
    x_3        invest_once_3 1
    x_3        first_stage_budget 8.7108257005969
    x_4        OBJ        -0.358820136065168
    x_4        invest_once_4 1
    x_4        budget     1.79410068032584
    x_4        first_stage_budget 1.79410068032584
    y_0        OBJ        -0.0347019572044298
    y_0        invest_once_0 1
    y_0        budget     0.216887232527686
    y_1        OBJ        -0.219602162108534
    y_1        invest_once_1 1
    y_1        budget     1.37251351317834
    y_2        OBJ        -0.417005866927013
    y_2        invest_once_2 1
    y_2        budget     2.60628666829383
    y_3        OBJ        -1.3937321120955
    y_3        invest_once_3 1
    y_3        budget     8.7108257005969
    y_4        OBJ        -0.287056108852135
    y_4        invest_once_4 1
    y_4        budget     1.79410068032584
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 7.3503068974613
    RHS       budget     7.3503068974613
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
