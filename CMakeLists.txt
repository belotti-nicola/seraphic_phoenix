cmake_minimum_required(VERSION 3.20)

project(
    seraphic_phoenix
    DESCRIPTION "Swiss army knife for C"
    LANGUAGES C
)

add_library(sp_compile_options INTERFACE)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(CTest)
include(CMakePackageConfigHelpers)

find_program(iwyu_path NAMES include-what-you-use iwyu REQUIRED)
message(STATUS "IWYU trovato in: ${iwyu_path}")

add_compile_options(-Wall -Wextra -Wpedantic)

add_subdirectory(src)
add_subdirectory(test)