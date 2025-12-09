add_executable(vec
    main.c
)

target_link_libraries(vec
    collections
    Unity
)

add_test(vec_test vec)
