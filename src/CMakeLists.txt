add_library(seraphic_phoenix STATIC sp_version.c)

target_include_directories(seraphic_phoenix
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_SOURCE_DIR}/include/internal
)

target_link_libraries(seraphic_phoenix PRIVATE atomic)

add_subdirectory(datastructures)
add_subdirectory(formats)