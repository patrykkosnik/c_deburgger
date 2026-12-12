add_executable(c_deburgger_cli c_deburgger.c)

set_target_properties(c_deburgger_cli PROPERTIES
  OUTPUT_NAME c_deburgger
)

target_link_libraries(c_deburgger_cli
  PRIVATE
  c_deburgger::core
  c_deburgger::util
  PkgConfig::LIBEDIT
  c_deburgger_options
)

install(TARGETS c_deburgger_cli)
