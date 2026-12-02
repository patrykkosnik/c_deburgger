add_executable(test_basic test_basic.c)
target_link_libraries(test_basic PRIVATE lib_c_deburgger)
add_test(NAME basic COMMAND test_basic)
