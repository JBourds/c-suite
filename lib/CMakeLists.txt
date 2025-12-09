file(GLOB SOURCES "src/*.c")
add_library(collections STATIC
    ${SOURCES}
)

target_include_directories(collections PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}/include
)

