include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(unit_tests
    test_models.cpp
    test_manager.cpp
    test_storage.cpp
)

target_link_libraries(unit_tests PRIVATE
    journal_models
    journal_core
    journal_storage
    gtest_main
)

include(GoogleTest)
gtest_discover_tests(unit_tests)