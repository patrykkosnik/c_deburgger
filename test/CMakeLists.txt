find_library(CRITERION_LIBRARY NAMES criterion REQUIRED)
find_path(CRITERION_INCLUDE_DIR NAMES criterion/criterion.h REQUIRED)

add_library(criterion::criterion UNKNOWN IMPORTED)
set_target_properties(criterion::criterion PROPERTIES
  IMPORTED_LOCATION "${CRITERION_LIBRARY}"
  INTERFACE_INCLUDE_DIRECTORIES "${CRITERION_INCLUDE_DIR}"
)


# c_deburgger_add_test_suite(<area> [LIBS <extra targets>...])
function(c_deburgger_add_test_suite area)
  cmake_parse_arguments(ARG "" "" "LIBS" ${ARGN})

  set(target c_deburgger_test_${area})
  add_executable(${target} test_${area}.c)
  target_link_libraries(${target}
    PRIVATE
      c_deburgger::core
      c_deburgger_options
      criterion::criterion
      ${ARG_LIBS}
  )

  add_test(NAME ${area} COMMAND ${target})
  set_tests_properties(${area} PROPERTIES TIMEOUT 60)
endfunction()

c_deburgger_add_test_suite(process)
#c_deburgger_add_test_suite(arena LIBS c_deburgger::util)
