include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest
  GIT_TAG 850cb69efda7ef00aed1c08fbe2bc1b6b4e615ee
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(
    libtest 
    src/partisub.cpp
)

target_link_libraries(
    libtest
    partisub
    gtest_main
)

target_compile_options(libtest PRIVATE -Wall -Wpedantic -Wextra)

option(CODE_COVERAGE "Enable coverage testing" OFF)
if(CODE_COVERAGE AND CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(libtest PRIVATE -O0 -g --coverage)
    target_link_options(libtest PRIVATE --coverage)
endif()

include(GoogleTest)
gtest_discover_tests(libtest)
