cmake_minimum_required(VERSION 3.5)
project(Bomb LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_executable(Bomb src/Bomb.cpp)
set_target_properties(Bomb PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin
)
target_compile_options(Bomb PRIVATE -static)