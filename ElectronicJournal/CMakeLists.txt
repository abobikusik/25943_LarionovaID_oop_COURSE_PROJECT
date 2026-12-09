cmake_minimum_required(VERSION 3.16)
project(ElectronicJournal VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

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

option(BUILD_TESTS "unit tests" ON)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
