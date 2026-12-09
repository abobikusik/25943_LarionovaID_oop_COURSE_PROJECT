cmake_minimum_required(VERSION 3.16)
project(ElectronicJournal VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent) 
FetchContent_Declare(     
    json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz 
) 
FetchContent_MakeAvailable(json)

add_subdirectory(src/models)
add_subdirectory(src/core)
add_subdirectory(src/storage)

add_executable(ElectronicJournal
    src/main.cpp
)

target_link_libraries(ElectronicJournal PRIVATE 
    journal_core
    journal_storage
    )
