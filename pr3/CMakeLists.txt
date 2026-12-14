
cmake_minimum_required(VERSION 3.20)

project(DLL_Practice LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Задания 1 и 2 — общая библиотека MathLib

add_library(MathLib SHARED
        task1/MathLib.cpp
)

target_compile_definitions(MathLib PRIVATE MATHLIB_EXPORTS)

target_include_directories(MathLib PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/task1
)

set_target_properties(MathLib PROPERTIES PREFIX "")

add_executable(main1
        task1/main.cpp
)

target_link_libraries(main1 PRIVATE MathLib)

add_executable(main2
        task2/main2.cpp
)

target_link_libraries(main2 PRIVATE MathLib)


# Задание 3 — ArrayLib

add_library(ArrayLib SHARED
        task3/ArrayLib.cpp
)

target_compile_definitions(ArrayLib PRIVATE ARRAYLIB_EXPORTS)

target_include_directories(ArrayLib PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/task3
)

set_target_properties(ArrayLib PROPERTIES PREFIX "")

add_executable(main3
        task3/main3.cpp
)

target_link_libraries(main3 PRIVATE ArrayLib)


# Задание 4 — Geometry

add_library(Geometry SHARED
        task4/Geometry.cpp
)

target_compile_definitions(Geometry PRIVATE GEOMETRY_EXPORTS)

target_include_directories(Geometry PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/task4
)

set_target_properties(Geometry PROPERTIES PREFIX "")

add_executable(main4
        task4/main4.cpp
)

add_dependencies(main4 Geometry)

add_custom_command(TARGET main4 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:Geometry>
        $<TARGET_FILE_DIR:main4>
)


# Задание 5 — Statistics

add_library(Statistics SHARED
        task5/Statistics.cpp
)

target_compile_definitions(Statistics PRIVATE STATISTICS_EXPORTS)

target_include_directories(Statistics PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/task5
)

set_target_properties(Statistics PROPERTIES PREFIX "")

add_executable(main_statistics
        task5/main_statistics.cpp
)

add_dependencies(main_statistics Statistics)

add_custom_command(TARGET main_statistics POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:Statistics>
        $<TARGET_FILE_DIR:main_statistics>
)
