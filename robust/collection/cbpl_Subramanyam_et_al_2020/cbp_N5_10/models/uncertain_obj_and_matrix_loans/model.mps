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
    x_0        OBJ        -0.242119754337033
    x_0        invest_once_0 1
    x_0        budget     1.21059877168517
    x_0        first_stage_budget 1.21059877168517
    x_1        OBJ        -0.483091376252478
    x_1        invest_once_1 1
    x_1        budget     2.41545688126239
    x_1        first_stage_budget 2.41545688126239
    x_2        OBJ        -0.456527227651989
    x_2        invest_once_2 1
    x_2        budget     2.28263613825995
    x_2        first_stage_budget 2.28263613825995
    x_3        OBJ        -0.979018644013398
    x_3        budget     4.89509322006699
    x_3        invest_once_3 1
    x_3        first_stage_budget 4.89509322006699
    x_4        OBJ        -1.78304536545228
    x_4        invest_once_4 1
    x_4        budget     8.91522682726139
    x_4        first_stage_budget 8.91522682726139
    y_0        OBJ        -0.193695803469627
    y_0        invest_once_0 1
    y_0        budget     1.21059877168517
    y_1        OBJ        -0.386473101001982
    y_1        invest_once_1 1
    y_1        budget     2.41545688126239
    y_2        OBJ        -0.365221782121591
    y_2        invest_once_2 1
    y_2        budget     2.28263613825995
    y_3        OBJ        -0.783214915210719
    y_3        invest_once_3 1
    y_3        budget     4.89509322006699
    y_4        OBJ        -1.42643629236182
    y_4        invest_once_4 1
    y_4        budget     8.91522682726139
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 9.85950591926794
    RHS       budget     9.85950591926794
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
