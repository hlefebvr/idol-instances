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
    x_0        OBJ        -0.86429609556001
    x_0        invest_once_0 1
    x_0        budget     4.32148047780005
    x_0        first_stage_budget 4.32148047780005
    x_1        OBJ        -1.50426903619456
    x_1        invest_once_1 1
    x_1        budget     7.5213451809728
    x_1        first_stage_budget 7.5213451809728
    x_2        OBJ        -1.65920448468876
    x_2        invest_once_2 1
    x_2        budget     8.29602242344378
    x_2        first_stage_budget 8.29602242344378
    x_3        OBJ        -0.75806754541609
    x_3        budget     3.79033772708045
    x_3        invest_once_3 1
    x_3        first_stage_budget 3.79033772708045
    x_4        OBJ        -0.193099229003789
    x_4        invest_once_4 1
    x_4        budget     0.965496145018945
    x_4        first_stage_budget 0.965496145018945
    y_0        OBJ        -0.691436876448008
    y_0        invest_once_0 1
    y_0        budget     4.32148047780005
    y_1        OBJ        -1.20341522895565
    y_1        invest_once_1 1
    y_1        budget     7.5213451809728
    y_2        OBJ        -1.327363587751
    y_2        invest_once_2 1
    y_2        budget     8.29602242344378
    y_3        OBJ        -0.606454036332872
    y_3        invest_once_3 1
    y_3        budget     3.79033772708045
    y_4        OBJ        -0.154479383203031
    y_4        invest_once_4 1
    y_4        budget     0.965496145018945
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       first_stage_budget 12.447340977158
    RHS       budget     12.447340977158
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
