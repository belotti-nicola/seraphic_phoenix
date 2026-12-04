function(add_header_check TARGET_LIB)
    get_target_property(HEADERS ${TARGET_LIB} PUBLIC_HEADER)

    if(NOT HEADERS)
        message("WRN::HEADERS EMPTY")
        return()
    endif()

    set(CHECK_SOURCES "")
    foreach(h IN LISTS HEADERS)
        get_filename_component(fname "${h}" NAME)
        string(REPLACE "." "_" name "${fname}")
        set(out_file "${CMAKE_CURRENT_BINARY_DIR}/hdrcheck_${TARGET_LIB}/${name}.c")
        
        file(WRITE "${out_file}" "#include \"${h}\"\n")
        list(APPEND CHECK_SOURCES "${out_file}")
    endforeach()

    add_library(${TARGET_LIB}_hdrcheck OBJECT ${CHECK_SOURCES})
    target_link_libraries(${TARGET_LIB}_hdrcheck PRIVATE ${TARGET_LIB})

endfunction()