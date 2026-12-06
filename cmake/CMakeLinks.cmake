target_link_libraries(FOrMit PUBLIC
        CURL::libcurl
)

target_link_libraries(FOrMit PUBLIC
        json-c::json-c
)

target_link_libraries(FOrMit PUBLIC
        Qt::Core
        Qt::Gui
        Qt::Widgets
)