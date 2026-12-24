include(FetchContent)
FetchContent_Declare(googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG 063de7e9578f82b369302001269680b4b1553359  # v1.18.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Add new test files to this list.
add_executable(skyguard_tests
  test_api.cpp
)
target_link_libraries(skyguard_tests PRIVATE skyguard GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(skyguard_tests)
