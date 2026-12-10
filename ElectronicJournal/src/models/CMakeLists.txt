add_library(journal_models STATIC
    Entity.cpp
    Student.cpp
    Subject.cpp
    Grade.cpp
    Validation.cpp
)

target_include_directories(journal_models PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)