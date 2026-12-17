cmake_minimum_required(VERSION 4.1)
project(idol_instances)

set(CMAKE_CXX_STANDARD 20)

include(FetchContent)

FetchContent_Declare(
        idol
        GIT_REPOSITORY https://github.com/hlefebvr/idol.git
        GIT_TAG        origin/main
)

FetchContent_MakeAvailable(idol)

add_subdirectory(robust/generate/uflp_Cheng_et_al_2021)
add_subdirectory(robust/generate/cflp_Cheng_et_al_2021)
add_subdirectory(robust/generate/cbp_Hanasusanto_et_al_2015)
add_subdirectory(robust/generate/kp_Arslan_et_al_2021)
add_subdirectory(robust/generate/ruc_Bertsimas_et_al_2013)
add_subdirectory(robust/generate/rruflp_Alvarez_Miranda_et_al_2015)
add_subdirectory(robust/generate/scheduling_Rodriguez_Ballesteros_et_al_2026)
add_subdirectory(robust/generate/spp_db_Lefebvre_et_al_2025)
add_subdirectory(robust/generate/spp_dkp_Lefebvre_et_al_2025)
add_subdirectory(robust/generate/mkp_Lefebvre_et_al_2024)
add_subdirectory(robust/generate/srp_Subramanyam_2022)
add_subdirectory(robust/generate/uflp_Lefebvre_Thuerauf_2026)
add_subdirectory(robust/generate/mkp_Lefebvre_Thuerauf_2026)
add_subdirectory(robust/generate/fltp_Flambard_et_al_2026)
add_subdirectory(robust/generate/ndp_Flambard_et_al_2026)
add_subdirectory(robust/generate/cflp_Subramanyam_2022)
add_subdirectory(robust/generate/rap_Lefebvre_et_al_2025)
add_subdirectory(robust/generate/rcpsp_Bold_Goerigk_2021)
add_subdirectory(robust/generate/wntj_Clautiaux_et_al_2023)
add_subdirectory(robust/generate/spp_Hanasusanto_et_al_2015)
add_subdirectory(robust/generate/pm_Subramanyam_et_al_2020)
add_subdirectory(robust/generate/scd_Hanasusanto_et_al_2015)
