add_library(journal_storage STATIC
    JsonStorage.cpp
)

target_include_directories(journal_storage PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_link_libraries(journal_storage PUBLIC
    journal_core
    nlohmann_json::nlohmann_json
)