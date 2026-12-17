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
    x_0        OBJ        -1.80020425279859
    x_0        invest_once_0 1
    x_0        budget     9.00102126399294
    x_0        first_stage_budget 9.00102126399294
    x_1        OBJ        -0.80861306143547
    x_1        invest_once_1 1
    x_1        budget     4.04306530717735
    x_1        first_stage_budget 4.04306530717735
    x_2        OBJ        -1.79069022805278
    x_2        invest_once_2 1
    x_2        budget     8.95345114026391
    x_2        first_stage_budget 8.95345114026391
    x_3        OBJ        -0.130164959917845
    x_3        budget     0.650824799589225
    x_3        invest_once_3 1
    x_3        first_stage_budget 0.650824799589225
    x_4        OBJ        -1.37095476537565
    x_4        invest_once_4 1
    x_4        budget     6.85477382687824
    x_4        first_stage_budget 6.85477382687824
    y_0        OBJ        -1.44016340223887
    y_0        invest_once_0 1
    y_0        budget     9.00102126399294
    y_1        OBJ        -0.646890449148376
    y_1        invest_once_1 1
    y_1        budget     4.04306530717735
    y_2        OBJ        -1.43255218244223
    y_2        invest_once_2 1
    y_2        budget     8.95345114026391
    y_3        OBJ        -0.104131967934276
    y_3        invest_once_3 1
    y_3        budget     0.650824799589225
    y_4        OBJ        -1.09676381230052
    y_4        invest_once_4 1
    y_4        budget     6.85477382687824
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 14.7515681689508
    RHS       budget     14.7515681689508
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
