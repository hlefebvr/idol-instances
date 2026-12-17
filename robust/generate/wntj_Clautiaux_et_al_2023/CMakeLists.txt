# Writes the collections in idol's file format from the raw data in src/: problem (P) and the order-fixing problem
add_executable(wntj_Clautiaux_et_al_2023 main.cpp)
target_link_libraries(wntj_Clautiaux_et_al_2023 PUBLIC idol)

add_executable(wntjof_Clautiaux_et_al_2023 main.cpp)
target_compile_definitions(wntjof_Clautiaux_et_al_2023 PRIVATE ORDER_FIXING)
target_link_libraries(wntjof_Clautiaux_et_al_2023 PUBLIC idol)
