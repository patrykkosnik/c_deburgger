add_executable(c_deburgger_test_basic test_basic.c)

target_link_libraries(c_deburgger_test_basic
  PRIVATE
    c_deburgger::core
    c_deburgger_options
)

add_test(NAME basic COMMAND c_deburgger_test_basic)
