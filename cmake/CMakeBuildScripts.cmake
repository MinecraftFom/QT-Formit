add_custom_command(TARGET FOrMit POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/avatars"
        "${CMAKE_BINARY_DIR}/avatars"
        COMMENT "Phrase > Copy avatar presets"
)

file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/resources)

foreach(RESOURCE_PACK IN LISTS ZIP_FILES)
    if(IS_DIRECTORY "${RESOURCE_PACK}")
        get_filename_component(DIRECTORY_NAME "${RESOURCE_PACK}" NAME)
        file(ARCHIVE_CREATE
                OUTPUT "${CMAKE_BINARY_DIR}/resources/${DIRECTORY_NAME}.zip"
                PATHS "${RESOURCE_PACK}"
                FORMAT zip
        )
    endif()
endforeach()