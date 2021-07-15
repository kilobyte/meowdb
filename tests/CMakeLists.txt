add_executable(volatile volatile.cc)
add_executable(basic basic.cc)

add_test(volatile volatile)
target_link_libraries(volatile ${LIBS})
add_test(basic basic)
target_link_libraries(basic ${LIBS})
