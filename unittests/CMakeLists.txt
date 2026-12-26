# The C unit tests, built and run on the host. fakes/pebble.h stands in for the SDK's.
INCLUDE("${PROJECT_SOURCE_DIR}/cmake/cmake-utils.cmake")
FIND_PACKAGE(cmocka CONFIG REQUIRED)

ADD_EXECUTABLE(test_logging test_logging.c "${PROJECT_SOURCE_DIR}/src/c/logging.c")
SET_CMAKE_TARGET_PROPERTIES(TARGET test_logging)
TARGET_INCLUDE_DIRECTORIES(test_logging PRIVATE fakes "${PROJECT_SOURCE_DIR}/src/c")
TARGET_COMPILE_OPTIONS(test_logging PRIVATE -Wall -Wextra -Werror)
TARGET_LINK_LIBRARIES(test_logging PRIVATE cmocka::cmocka)
ADD_TEST(NAME test_logging COMMAND test_logging)
