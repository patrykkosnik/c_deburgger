cmake_minimum_required(VERSION 3.20)

project(c_deburgger
  VERSION 0.1.0
  DESCRIPTION "ptrace-based debugger written in C"
  LANGUAGES C
)

option(C_DEBURGGER_WERROR   "Treat compiler warnings as errors"      OFF)
option(C_DEBURGGER_SANITIZE "Build with AddressSanitizer and UBSan"  OFF)
option(C_DEBURGGER_ANALYZER "Run GCC's static analyzer (-fanalyzer)" OFF)

set(CMAKE_C_STANDARD 11)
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

if(C_DEBURGGER_WERROR)
  target_compile_options(c_deburgger_options INTERFACE -Werror)
endif()

if(C_DEBURGGER_SANITIZE)
  set(sanitize_flags
    -fsanitize=address,undefined
    -fno-sanitize-recover=all   # UB aborts the test instead of just printing
    -fno-omit-frame-pointer     # readable stack traces
  )
  target_compile_options(c_deburgger_options INTERFACE ${sanitize_flags})
  target_link_options(c_deburgger_options INTERFACE ${sanitize_flags})
endif()

if(C_DEBURGGER_ANALYZER)
  if(NOT CMAKE_C_COMPILER_ID STREQUAL "GNU")
    message(FATAL_ERROR "C_DEBURGGER_ANALYZER requires GCC")
  endif()
  target_compile_options(c_deburgger_options INTERFACE -fanalyzer)
endif()

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBEDIT REQUIRED IMPORTED_TARGET libedit)

add_subdirectory(util)
add_subdirectory(src)
add_subdirectory(tools)

if(BUILD_TESTING)
  add_subdirectory(test)
endif()
