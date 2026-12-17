NAME model
ROWS
 N  OBJ
 E  sequence_0
 E  sequence_1
 E  sequence_2
 E  sequence_3
 E  sequence_4
 L  linking_0
 L  linking_1
 L  linking_2
 L  linking_3
 L  linking_4
 L  linking_5
 L  linking_6
 L  fix_if_scheduled_0
 L  deadline_0
 G  release_date_0
 L  fix_if_scheduled_1
 L  deadline_1
 G  non_overlap_1
 G  release_date_1
 L  fix_if_scheduled_2
 L  deadline_2
 G  non_overlap_2
 G  release_date_2
 L  fix_if_scheduled_3
 L  deadline_3
 G  non_overlap_3
 G  release_date_3
 L  fix_if_scheduled_4
 L  deadline_4
 G  non_overlap_4
 G  release_date_4
 L  fix_if_scheduled_5
 L  deadline_5
 G  non_overlap_5
 G  release_date_5
 L  fix_if_scheduled_6
 L  deadline_6
 G  non_overlap_6
 G  release_date_6
COLUMNS
    __constant OBJ        1
    t_0        OBJ        0
    t_0        non_overlap_1 -1
    t_0        release_date_0 1
    t_0        deadline_0 1
    t_1        OBJ        0
    t_1        release_date_1 1
    t_1        non_overlap_1 1
    t_1        non_overlap_2 -1
    t_1        deadline_1 1
    t_2        OBJ        0
    t_2        release_date_2 1
    t_2        non_overlap_2 1
    t_2        non_overlap_3 -1
    t_2        deadline_2 1
    t_3        OBJ        0
    t_3        release_date_3 1
    t_3        non_overlap_3 1
    t_3        non_overlap_4 -1
    t_3        deadline_3 1
    t_4        OBJ        0
    t_4        release_date_4 1
    t_4        non_overlap_4 1
    t_4        non_overlap_5 -1
    t_4        deadline_4 1
    t_5        OBJ        0
    t_5        release_date_5 1
    t_5        non_overlap_5 1
    t_5        non_overlap_6 -1
    t_5        deadline_5 1
    t_6        OBJ        0
    t_6        release_date_6 1
    t_6        non_overlap_6 1
    t_6        deadline_6 1
    MARKER    'MARKER'                 'INTORG'
    U_0        OBJ        -46
    U_0        sequence_0 1
    U_1        OBJ        -42
    U_1        sequence_1 1
    U_2        OBJ        89
    U_2        sequence_2 1
    U_3        OBJ        -80
    U_3        sequence_3 1
    U_4        OBJ        10
    U_4        sequence_4 1
    y_0        OBJ        -51
    y_0        release_date_0 -29
    y_0        fix_if_scheduled_0 -1
    y_0        linking_0  1
    y_1        OBJ        -82
    y_1        release_date_1 -42
    y_1        non_overlap_1 -42
    y_1        fix_if_scheduled_1 -1
    y_1        linking_1  1
    y_2        OBJ        -47
    y_2        non_overlap_2 -37
    y_2        fix_if_scheduled_2 -1
    y_2        release_date_2 -54
    y_2        linking_2  1
    y_3        OBJ        -82
    y_3        release_date_3 -42
    y_3        non_overlap_3 -42
    y_3        fix_if_scheduled_3 -1
    y_3        linking_3  1
    y_4        OBJ        -87
    y_4        release_date_4 -118
    y_4        fix_if_scheduled_4 -1
    y_4        non_overlap_4 -93
    y_4        linking_4  1
    y_5        OBJ        -82
    y_5        release_date_5 -42
    y_5        non_overlap_5 -42
    y_5        fix_if_scheduled_5 -1
    y_5        linking_5  1
    y_6        OBJ        -7
    y_6        release_date_6 -46
    y_6        non_overlap_6 -46
    y_6        fix_if_scheduled_6 -1
    y_6        linking_6  1
    z_0        OBJ        0
    z_0        release_date_0 -7
    z_0        fix_if_scheduled_0 1
    z_1        OBJ        0
    z_1        release_date_1 -78
    z_1        non_overlap_1 -78
    z_1        fix_if_scheduled_1 1
    z_2        OBJ        0
    z_2        release_date_2 -23
    z_2        non_overlap_2 -23
    z_2        fix_if_scheduled_2 1
    z_3        OBJ        0
    z_3        release_date_3 -78
    z_3        non_overlap_3 -78
    z_3        fix_if_scheduled_3 1
    z_4        OBJ        0
    z_4        release_date_4 -32
    z_4        non_overlap_4 -32
    z_4        fix_if_scheduled_4 1
    z_5        OBJ        0
    z_5        release_date_5 -78
    z_5        non_overlap_5 -78
    z_5        fix_if_scheduled_5 1
    z_6        OBJ        0
    z_6        release_date_6 -39
    z_6        non_overlap_6 -39
    z_6        fix_if_scheduled_6 1
    x_0        OBJ        0
    x_0        linking_0  -1
    x_0        sequence_1 1
    x_1        OBJ        0
    x_1        linking_1  -1
    x_1        sequence_0 1
    x_2        OBJ        0
    x_2        linking_2  -1
    x_2        sequence_4 1
    x_3        OBJ        0
    x_3        linking_3  -1
    x_3        sequence_0 1
    x_4        OBJ        0
    x_4        linking_4  -1
    x_4        sequence_3 1
    x_5        OBJ        0
    x_5        linking_5  -1
    x_5        sequence_0 1
    x_6        OBJ        0
    x_6        linking_6  -1
    x_6        sequence_2 1
    MARKER    'MARKER'                 'INTEND'
RHS
    RHS       sequence_0 1
    RHS       sequence_1 1
    RHS       sequence_2 1
    RHS       sequence_3 1
    RHS       sequence_4 1
    RHS       linking_0  -0
    RHS       linking_1  -0
    RHS       linking_2  -0
    RHS       linking_3  -0
    RHS       linking_4  -0
    RHS       linking_5  -0
    RHS       linking_6  -0
    RHS       fix_if_scheduled_0 -0
    RHS       deadline_0 55
    RHS       release_date_0 13
    RHS       fix_if_scheduled_1 -0
    RHS       deadline_1 125
    RHS       non_overlap_1 -0
    RHS       release_date_1 13
    RHS       fix_if_scheduled_2 -0
    RHS       deadline_2 125
    RHS       non_overlap_2 -0
    RHS       release_date_2 13
    RHS       fix_if_scheduled_3 -0
    RHS       deadline_3 178
    RHS       non_overlap_3 -0
    RHS       release_date_3 13
    RHS       fix_if_scheduled_4 -0
    RHS       deadline_4 178
    RHS       non_overlap_4 -0
    RHS       release_date_4 13
    RHS       fix_if_scheduled_5 -0
    RHS       deadline_5 188
    RHS       non_overlap_5 -0
    RHS       release_date_5 13
    RHS       fix_if_scheduled_6 -0
    RHS       deadline_6 203
    RHS       non_overlap_6 -0
    RHS       release_date_6 50
BOUNDS
 FX BND       __constant 274
 LI BND       U_0        0
 UI BND       U_0        1
 LI BND       U_1        0
 UI BND       U_1        1
 LI BND       U_2        0
 UI BND       U_2        1
 LI BND       U_3        0
 UI BND       U_3        1
 LI BND       U_4        0
 UI BND       U_4        1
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
 LI BND       y_5        0
 UI BND       y_5        1
 LI BND       y_6        0
 UI BND       y_6        1
 LI BND       z_0        0
 UI BND       z_0        1
 LI BND       z_1        0
 UI BND       z_1        1
 LI BND       z_2        0
 UI BND       z_2        1
 LI BND       z_3        0
 UI BND       z_3        1
 LI BND       z_4        0
 UI BND       z_4        1
 LI BND       z_5        0
 UI BND       z_5        1
 LI BND       z_6        0
 UI BND       z_6        1
 LO BND       t_0        0
 LO BND       t_1        0
 LO BND       t_2        0
 LO BND       t_3        0
 LO BND       t_4        0
 LO BND       t_5        0
 LO BND       t_6        0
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
 LI BND       x_5        0
 UI BND       x_5        1
 LI BND       x_6        0
 UI BND       x_6        1
ENDATA
