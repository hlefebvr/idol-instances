# Without loans (Hanasusanto et al., 2015) and with loans (Subramanyam et al., 2020): same instances
add_executable(cbp_Hanasusanto_et_al_2015 main.cpp)
target_link_libraries(cbp_Hanasusanto_et_al_2015 PUBLIC idol)

add_executable(cbpl_Subramanyam_et_al_2020 main.cpp)
target_compile_definitions(cbpl_Subramanyam_et_al_2020 PRIVATE LOANS)
target_link_libraries(cbpl_Subramanyam_et_al_2020 PUBLIC idol)
