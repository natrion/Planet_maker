
file(GLOB_RECURSE FILES
        "${SRC_DIR}/*"
)

foreach(FILE ${FILES})
    if(NOT IS_DIRECTORY "${FILE}")
        get_filename_component(EXT "${FILE}" EXT)

        if(NOT EXT MATCHES "^\\.(cpp|h|hpp|c)$")
            file(RELATIVE_PATH REL_PATH "${SRC_DIR}" "${FILE}")

            get_filename_component(DEST_SUBDIR "${DEST_DIR}/${REL_PATH}" DIRECTORY)
            file(MAKE_DIRECTORY "${DEST_SUBDIR}")
            file(COPY_FILE "${FILE}" "${DEST_DIR}/${REL_PATH}" ONLY_IF_DIFFERENT)
        endif()
    endif()
endforeach()
