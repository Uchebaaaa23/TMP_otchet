cmake_minimum_required(VERSION 3.20)
project(PrC__17 CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if (CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
elseif (MSVC)
    add_compile_options(/W4 /permissive-)
endif()

# Отдельная цель для каждого T*.cpp
add_executable(T1 T1.cpp)
add_executable(T2 T2.cpp)
add_executable(T3 T3.cpp)
add_executable(T4 T4.cpp)
add_executable(T5 T5.cpp)
add_executable(T6 T6.cpp)
add_executable(T7 T7.cpp)
add_executable(T8 T8.cpp)
add_executable(T9 T9.cpp)
add_executable(T10 T10.cpp)
add_executable(T11 T11.cpp)


# Если рядом есть data.txt — копируем её к исполняемым файлам (для T9/T10)
if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/data.txt")
    configure_file(
            "${CMAKE_CURRENT_SOURCE_DIR}/data.txt"
            "${CMAKE_CURRENT_BINARY_DIR}/data.txt"
            COPYONLY
    )
endif()
