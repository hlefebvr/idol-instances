set(SRP_SRC_DIR    ${CMAKE_CURRENT_SOURCE_DIR}/src)

find_program(JULIA_EXECUTABLE julia)

if(NOT JULIA_EXECUTABLE)
    message(WARNING "Julia not found — srp_Subramanyam_2022_jl cannot be run. Install Julia to enable this target.")
else()
    include(ExternalProject)

    ExternalProject_Add(
            RobustOptLagrangianDual_download
            GIT_REPOSITORY https://github.com/Subramanyam-Lab/RobustOptLagrangianDual.jl.git
            GIT_TAG        main
            SOURCE_DIR     ${CMAKE_CURRENT_BINARY_DIR}/RobustOptLagrangianDual
            CONFIGURE_COMMAND ""
            BUILD_COMMAND ""
            INSTALL_COMMAND ""
    )

    add_custom_target(srp_Subramanyam_2022_jl
            COMMAND ${JULIA_EXECUTABLE}
                ${CMAKE_CURRENT_SOURCE_DIR}/generate.jl
                ${CMAKE_CURRENT_BINARY_DIR}/RobustOptLagrangianDual
                ${SRP_SRC_DIR}
            DEPENDS RobustOptLagrangianDual_download
            COMMENT "Generating srp_Subramanyam_2022 raw instance data via Julia"
            VERBATIM
    )
endif()

add_executable(srp_Subramanyam_2022 main.cpp)
target_link_libraries(srp_Subramanyam_2022 PUBLIC idol)
