cmake_minimum_required(VERSION 4.2)
project("collections" C)

add_subdirectory(lib)

set_property(TARGET ${PROJECT_NAME} PROPERTY C_STANDARD 23)
set_property(TARGET ${PROJECT_NAME} PROPERTY C_STANDARD_REQUIRED ON)
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Werror)

include(CTest)
add_subdirectory(external)
add_subdirectory(test)
