# cmake_minimum_required(VERSION 3.16)
# project(tg_client LANGUAGES CXX)
#
# find_package(Td 1.8.71 REQUIRED CONFIG)
#
# add_executable(tg-client tg/tg.cc)
# target_compile_features(tg-client PRIVATE cxx_std_14)
# target_link_libraries(tg-client PRIVATE Td::TdStatic)


cmake_minimum_required(VERSION 3.16)
project(tg_client LANGUAGES CXX)

find_package(Td 1.8.71 REQUIRED CONFIG)

add_executable(tg-client tg/tg.cc)

target_compile_features(tg-client PRIVATE cxx_std_14)
target_link_libraries(tg-client PRIVATE Td::TdStatic)

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(tg-client PRIVATE
        -Oz
        -flto
        -ffunction-sections
        -fdata-sections
    )

    target_link_options(tg-client PRIVATE
        -flto
        -Wl,--gc-sections
        -Wl,--strip-all
    )
endif()

set_property(TARGET tg-client PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
