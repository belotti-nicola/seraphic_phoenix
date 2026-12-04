add_library(utility OBJECT
    futex.c
    safe_linear_buffer.c
)

target_include_directories(utility PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/include/internal
)

target_sources(seraphic_phoenix PRIVATE $<TARGET_OBJECTS:utility>)