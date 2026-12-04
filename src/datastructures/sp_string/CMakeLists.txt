include("${CMAKE_CURRENT_SOURCE_DIR}/../../../cmake/CheckHeader.cmake")

add_library(sp_string OBJECT
    sp_string_core.c
    sp_string_view.c
)

target_include_directories(sp_string PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/include/internal
)

set_target_properties(sp_string PROPERTIES
    PUBLIC_HEADER "${CMAKE_SOURCE_DIR}/include/internal/datastructures/sp_string/sp_string_core.h;${CMAKE_SOURCE_DIR}/include/internal/datastructures/sp_string/sp_string_view.h"
)

target_sources(seraphic_phoenix PRIVATE $<TARGET_OBJECTS:sp_string>)

target_compile_options(sp_string PRIVATE
    $<$<OR:$<C_COMPILER_ID:GNU>,$<C_COMPILER_ID:Clang>,$<C_COMPILER_ID:AppleClang>>:
        -Wall
        -Wextra
        -Wpedantic
    >
    $<$<C_COMPILER_ID:MSVC>:/W4>
)

add_header_check(sp_string)