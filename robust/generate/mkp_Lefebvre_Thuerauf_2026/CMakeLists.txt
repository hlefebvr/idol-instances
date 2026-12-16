# Writes the collection in idol's file format from the raw data in src/
add_executable(mkp_Lefebvre_Thuerauf_2026 main.cpp Instance.cpp)
target_link_libraries(mkp_Lefebvre_Thuerauf_2026 PUBLIC idol)

# Generator of the raw data in src/ (kept for reference; instances are random)
add_executable(mkp_Lefebvre_Thuerauf_2026_generate data-generator/generate.cpp Instance.cpp)
target_link_libraries(mkp_Lefebvre_Thuerauf_2026_generate PUBLIC idol)
