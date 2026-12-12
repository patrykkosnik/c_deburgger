add_library(c_deburgger_util STATIC
  arena.c
  str_help.c
)
add_library(c_deburgger::util ALIAS c_deburgger_util)

set_target_properties(c_deburgger_util PROPERTIES
  EXPORT_NAME util
)

target_include_directories(c_deburgger_util
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_link_libraries(c_deburgger_util
  PRIVATE
    $<BUILD_INTERFACE:c_deburgger_options>
)

install(TARGETS c_deburgger_util
  EXPORT c_deburgger-targets
)
