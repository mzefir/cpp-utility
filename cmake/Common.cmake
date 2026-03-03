set(CMakeMinVersion "3.18")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(ProjectTitle "Zef Utility")
set(ProjectDescription "Wide range of utility functions and classes for C++ projects.")
set(ProjectVersion "1.2.0")
set(ProjectExecutable "utility")

# Project source files, insert only *.cc files. Do not add main.cc file but main.cc must be present in main directory.
# 
# Those files will be used in 2 subprojects:
# - to build an executable of application
# - to build a library which is included as dependency for tests subproject
set(ProjectSrc
  "src/Math/Decimal.cc"
  "src/System.cc"
)

set(ProjectAppSrc
)

# Tests source files
set(TestsSrc
  "test/src/Math/DecimalTest.cc"
)