add_executable(c_deburgger c_deburgger.c)
target_link_libraries(c_deburgger PRIVATE lib_c_deburgger)
target_link_libraries(c_deburgger PRIVATE PkgConfig::LIBEDIT)
include(GNUInstallDirs)
install(
  TARGETS c_deburgger
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
) 
