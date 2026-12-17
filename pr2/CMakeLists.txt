cmake_minimum_required(VERSION 3.20)
project(sigscan LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_options("-BC:/Program Files/JetBrains/CLion 2026.2.3.1/bin/mingw/x86_64-w64-mingw32/bin")

add_library(miniz STATIC third_party/miniz/miniz.c)
target_include_directories(miniz PUBLIC third_party/miniz)

add_executable(sigscan
        src/main.cpp
        src/search.cpp
        src/scanner.cpp
)

target_link_libraries(sigscan PRIVATE miniz)
