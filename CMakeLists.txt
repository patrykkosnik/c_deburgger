cmake_minimum_required(VERSION 3.20)

project(c_deburgger
  VERSION 0.1.0
  DESCRIPTION "ptrace-based debugger written in C"
  LANGUAGES C
)

set(CMAKE_C_STANDARD 11) # Probably better fit for a debugger
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(CTest)
include(GNUInstallDirs)

add_library(c_deburgger_options INTERFACE)

target_compile_options(c_deburgger_options INTERFACE
  -Wall
  -Wextra
  -Wshadow
)
target_compile_definitions(c_deburgger_options INTERFACE
  _GNU_SOURCE
)

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBEDIT REQUIRED IMPORTED_TARGET libedit)
pkg_check_modules(CRITERION REQUIRED IMPORTED_TARGET criterion)

add_subdirectory(util)   

add_subdirectory(src)    
add_subdirectory(tools)  

if(BUILD_TESTING)
  add_subdirectory(test)
endif()
