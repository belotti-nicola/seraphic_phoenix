add_library(cas OBJECT
    mpsc_stream_buffer.c
)

target_include_directories(cas PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/include/internal
)

target_sources(seraphic_phoenix PRIVATE $<TARGET_OBJECTS:cas>)