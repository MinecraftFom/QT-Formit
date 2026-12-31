add_custom_command(TARGET FOrMit POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/avatars"
        "${CMAKE_BINARY_DIR}/avatars"
        COMMENT "Phrase > Copy avatar presets"
)

add_custom_command(TARGET FOrMit POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/resources"
        "${CMAKE_BINARY_DIR}/resources"
        COMMENT "Phrase > Copy default resource packs"
)