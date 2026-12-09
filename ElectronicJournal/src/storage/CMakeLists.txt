include(FetchContent) 
FetchContent_Declare(     
    json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz 
) 
FetchContent_MakeAvailable(json)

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