NAME model
ROWS
 N  OBJ
 G  precedence_1_2
 G  precedence_2_4
 G  precedence_1_3
 G  precedence_3_4
 G  precedence_4_5
 G  precedence_5_7
 G  precedence_4_6
 G  precedence_6_7
 G  precedence_7_8
 G  precedence_8_10
 G  precedence_7_9
 G  precedence_9_10
 G  precedence_10_11
 G  precedence_11_13
 G  precedence_10_12
 G  precedence_12_13
 G  precedence_13_14
 G  precedence_14_16
 G  precedence_13_15
 G  precedence_15_16
 G  precedence_16_17
 G  precedence_17_19
 G  precedence_16_18
 G  precedence_18_19
 G  precedence_19_20
 G  precedence_20_22
 G  precedence_19_21
 G  precedence_21_22
 G  precedence_22_23
 G  precedence_23_25
 G  precedence_22_24
 G  precedence_24_25
COLUMNS
    y_1        OBJ        0
    y_1        precedence_1_3 -1
    y_1        precedence_1_2 -1
    y_2        OBJ        0
    y_2        precedence_2_4 -1
    y_2        precedence_1_2 1
    y_3        OBJ        0
    y_3        precedence_3_4 -1
    y_3        precedence_1_3 1
    y_4        OBJ        0
    y_4        precedence_4_5 -1
    y_4        precedence_3_4 1
    y_4        precedence_4_6 -1
    y_4        precedence_2_4 1
    y_5        OBJ        0
    y_5        precedence_5_7 -1
    y_5        precedence_4_5 1
    y_6        OBJ        0
    y_6        precedence_6_7 -1
    y_6        precedence_4_6 1
    y_7        OBJ        0
    y_7        precedence_7_8 -1
    y_7        precedence_6_7 1
    y_7        precedence_7_9 -1
    y_7        precedence_5_7 1
    y_8        OBJ        0
    y_8        precedence_8_10 -1
    y_8        precedence_7_8 1
    y_9        OBJ        0
    y_9        precedence_9_10 -1
    y_9        precedence_7_9 1
    y_10       OBJ        0
    y_10       precedence_10_11 -1
    y_10       precedence_9_10 1
    y_10       precedence_10_12 -1
    y_10       precedence_8_10 1
    y_11       OBJ        0
    y_11       precedence_11_13 -1
    y_11       precedence_10_11 1
    y_12       OBJ        0
    y_12       precedence_12_13 -1
    y_12       precedence_10_12 1
    y_13       OBJ        0
    y_13       precedence_13_14 -1
    y_13       precedence_12_13 1
    y_13       precedence_13_15 -1
    y_13       precedence_11_13 1
    y_14       OBJ        0
    y_14       precedence_14_16 -1
    y_14       precedence_13_14 1
    y_15       OBJ        0
    y_15       precedence_15_16 -1
    y_15       precedence_13_15 1
    y_16       OBJ        0
    y_16       precedence_16_17 -1
    y_16       precedence_15_16 1
    y_16       precedence_16_18 -1
    y_16       precedence_14_16 1
    y_17       OBJ        0
    y_17       precedence_17_19 -1
    y_17       precedence_16_17 1
    y_18       OBJ        0
    y_18       precedence_18_19 -1
    y_18       precedence_16_18 1
    y_19       OBJ        0
    y_19       precedence_19_20 -1
    y_19       precedence_18_19 1
    y_19       precedence_19_21 -1
    y_19       precedence_17_19 1
    y_20       OBJ        0
    y_20       precedence_20_22 -1
    y_20       precedence_19_20 1
    y_21       OBJ        0
    y_21       precedence_21_22 -1
    y_21       precedence_19_21 1
    y_22       OBJ        0
    y_22       precedence_22_23 -1
    y_22       precedence_21_22 1
    y_22       precedence_22_24 -1
    y_22       precedence_20_22 1
    y_23       OBJ        0
    y_23       precedence_23_25 -1
    y_23       precedence_22_23 1
    y_24       OBJ        0
    y_24       precedence_24_25 -1
    y_24       precedence_22_24 1
    y_25       OBJ        1
    y_25       precedence_24_25 1
    y_25       precedence_23_25 1
RHS
    RHS       precedence_1_2 -0
    RHS       precedence_2_4 -0
    RHS       precedence_1_3 -0
    RHS       precedence_3_4 1
    RHS       precedence_4_5 -0
    RHS       precedence_5_7 -0
    RHS       precedence_4_6 -0
    RHS       precedence_6_7 1
    RHS       precedence_7_8 -0
    RHS       precedence_8_10 -0
    RHS       precedence_7_9 -0
    RHS       precedence_9_10 1
    RHS       precedence_10_11 -0
    RHS       precedence_11_13 -0
    RHS       precedence_10_12 -0
    RHS       precedence_12_13 1
    RHS       precedence_13_14 -0
    RHS       precedence_14_16 -0
    RHS       precedence_13_15 -0
    RHS       precedence_15_16 1
    RHS       precedence_16_17 -0
    RHS       precedence_17_19 -0
    RHS       precedence_16_18 -0
    RHS       precedence_18_19 1
    RHS       precedence_19_20 -0
    RHS       precedence_20_22 -0
    RHS       precedence_19_21 -0
    RHS       precedence_21_22 1
    RHS       precedence_22_23 -0
    RHS       precedence_23_25 -0
    RHS       precedence_22_24 -0
    RHS       precedence_24_25 1
BOUNDS
 LO BND       y_1        0
 LO BND       y_2        0
 LO BND       y_3        0
 LO BND       y_4        0
 LO BND       y_5        0
 LO BND       y_6        0
 LO BND       y_7        0
 LO BND       y_8        0
 LO BND       y_9        0
 LO BND       y_10       0
 LO BND       y_11       0
 LO BND       y_12       0
 LO BND       y_13       0
 LO BND       y_14       0
 LO BND       y_15       0
 LO BND       y_16       0
 LO BND       y_17       0
 LO BND       y_18       0
 LO BND       y_19       0
 LO BND       y_20       0
 LO BND       y_21       0
 LO BND       y_22       0
 LO BND       y_23       0
 LO BND       y_24       0
 LO BND       y_25       0
ENDATA
