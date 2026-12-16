# Writes the collection in idol's file format from the raw data in src/
add_executable(uflp_Lefebvre_Thuerauf_2026 main.cpp)
target_link_libraries(uflp_Lefebvre_Thuerauf_2026 PUBLIC idol)

# Generators of the raw data in src/ (kept for reference; the follower objectives are random)
add_executable(uflp_Lefebvre_Thuerauf_2026_generate_base_instances data-generator/generate_base_instances.cpp)
target_link_libraries(uflp_Lefebvre_Thuerauf_2026_generate_base_instances PUBLIC idol)

add_executable(uflp_Lefebvre_Thuerauf_2026_generate_follower_objective data-generator/generate_follower_objective.cpp)
target_link_libraries(uflp_Lefebvre_Thuerauf_2026_generate_follower_objective PUBLIC idol)
