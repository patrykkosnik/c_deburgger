add_library(lib_c_deburgger lib_c_deburgger.c)
add_library(c_deburgger::lib_c_deburgger ALIAS lib_c_deburgger)

set_target_properties(
  lib_c_deburgger
  PROPERTIES OUTPUT_NAME c_deburgger
)

target_compile_features(lib_c_deburgger PUBLIC c_std_99)
target_include_directories(
  lib_c_deburgger
  PUBLIC
  $<INSTALL_INTERFACE:include>
  $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
  PRIVATE
  ${CMAKE_SOURCE_DIR}/src/include
)
include(GNUInstallDirs)
install(
  TARGETS lib_c_deburgger EXPORT c_deburgger-targets
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
) 
install( DIRECTORY ${PROJECT_SOURCE_DIR}/include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR} )
install(
  EXPORT c_deburgger-targets
  FILE c_deburgger-config.cmake
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/c_deburgger
) 
