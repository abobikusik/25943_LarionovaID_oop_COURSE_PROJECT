find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(CMAKE_AUTOMOC ON)

add_library(journal_ui STATIC
    AppStyles.h
    AppStyles.cpp
    UiHelpers.h
    UiHelpers.cpp
    StudentsTab.h
    StudentsTab.cpp
    SubjectsTab.h
    SubjectsTab.cpp
    GroupSheetTab.h
    GroupSheetTab.cpp
    GradesTab.h
    GradesTab.cpp
    AnalyticsTab.h
    AnalyticsTab.cpp
    MainWindow.h
    MainWindow.cpp
)

target_include_directories(journal_ui PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_link_libraries(journal_ui PUBLIC
    journal_core
    journal_storage
    Qt6::Widgets
)