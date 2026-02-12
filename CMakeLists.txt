cmake_minimum_required(VERSION 3.20)
project(note)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(note
        main.cpp
        Note.cpp
        Collection.cpp
        NoteManager.cpp
)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(note_tests
        test_note.cpp
        test_collection.cpp
        test_noteManager.cpp
        Note.cpp
        Collection.cpp
        NoteManager.cpp
)

target_link_libraries(note_tests gtest_main)

include(GoogleTest)
gtest_discover_tests(note_tests)
