add_library(datastructures OBJECT
    sp_queue.c
    sp_ring_buffer.c
)

target_include_directories(datastructures PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/include/internal
)

add_subdirectory(cas)
add_subdirectory(utility)
add_subdirectory(sp_string)

target_sources(seraphic_phoenix PRIVATE $<TARGET_OBJECTS:datastructures>)