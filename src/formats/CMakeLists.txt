add_library(formats OBJECT
    sp_csvreader.c
)

target_include_directories(formats PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/include/internal
)

target_sources(seraphic_phoenix PRIVATE $<TARGET_OBJECTS:formats>)