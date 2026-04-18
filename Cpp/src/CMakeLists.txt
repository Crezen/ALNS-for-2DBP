cmake_minimum_required(VERSION 3.24)
project(2dpacking_Cpp)

set(CMAKE_CXX_STANDARD 23)

add_compile_options(-O3)
add_compile_options(-Wall)


add_subdirectory(solution)
add_subdirectory(base)
add_subdirectory(algorithm)
add_executable(2dpacking_Cpp main.cpp)
target_link_libraries(2dpacking_Cpp PUBLIC solution base algorithm)
target_include_directories(2dpacking_Cpp PUBLIC solution base algorithm)

