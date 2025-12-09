cmake_minimum_required(VERSION 4.2)
project("collections" C)

add_subdirectory(lib)

include(CTest)
add_subdirectory(external)
add_subdirectory(test)
