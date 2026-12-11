add_library(journal_core STATIC
    JournalManager.cpp
    ActionLogger.cpp
)

target_include_directories(journal_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_link_libraries(journal_core PUBLIC
    journal_models
)