
add_library(c_deburgger_core
  process.c
)
add_library(c_deburgger::core ALIAS c_deburgger_core)

set_target_properties(c_deburgger_core PROPERTIES
  OUTPUT_NAME c_deburgger
  EXPORT_NAME core
)

target_include_directories(c_deburgger_core
  PUBLIC
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
  PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(c_deburgger_core
  PRIVATE
    c_deburgger::util
    $<BUILD_INTERFACE:c_deburgger_options>
)

install(TARGETS c_deburgger_core
  EXPORT c_deburgger-targets
)

install(DIRECTORY ${PROJECT_SOURCE_DIR}/include/
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT c_deburgger-targets
  FILE c_deburgger-config.cmake
  NAMESPACE c_deburgger::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/c_deburgger
)
