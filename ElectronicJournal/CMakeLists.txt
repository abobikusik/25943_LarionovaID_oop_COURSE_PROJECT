cmake_minimum_required(VERSION 3.16)
project(ElectronicJournal VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(src/models)
add_subdirectory(src/core)

add_executable(ElectronicJournal
    src/main.cpp
)

target_link_libraries(ElectronicJournal PRIVATE journal_core)
