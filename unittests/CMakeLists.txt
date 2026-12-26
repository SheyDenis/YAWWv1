# The C unit tests, built and run on the host. fakes/pebble.h stands in for the SDK's.
INCLUDE("${PROJECT_SOURCE_DIR}/cmake/cmake-utils.cmake")
INCLUDE("${PROJECT_SOURCE_DIR}/cmake/compiler-utils.cmake")
FIND_PACKAGE(cmocka CONFIG REQUIRED)

ADD_EXECUTABLE(test_logging test_logging.c "${PROJECT_SOURCE_DIR}/src/c/logging.c"
               "${PROJECT_SOURCE_DIR}/src/c/utils/env-vars.c")
SET_CMAKE_TARGET_PROPERTIES(TARGET test_logging)
TARGET_INCLUDE_DIRECTORIES(test_logging PRIVATE fakes "${PROJECT_SOURCE_DIR}/src/c")
# setenv() and unsetenv() are POSIX, which C99 without extensions hides.
TARGET_COMPILE_DEFINITIONS(test_logging PRIVATE _POSIX_C_SOURCE=200112L)
SET_COMPILER_WARNING_FLAGS(TARGET test_logging SUPPRESS c23-extensions)
TARGET_LINK_LIBRARIES(test_logging PRIVATE cmocka::cmocka)
ADD_TEST(NAME test_logging COMMAND test_logging)

ADD_EXECUTABLE(test_env_vars test_env_vars.c "${PROJECT_SOURCE_DIR}/src/c/utils/env-vars.c")
SET_CMAKE_TARGET_PROPERTIES(TARGET test_env_vars)
TARGET_INCLUDE_DIRECTORIES(test_env_vars PRIVATE "${PROJECT_SOURCE_DIR}/src/c")
# setenv() and unsetenv() are POSIX, which C99 without extensions hides.
TARGET_COMPILE_DEFINITIONS(test_env_vars PRIVATE _POSIX_C_SOURCE=200112L)
SET_COMPILER_WARNING_FLAGS(TARGET test_env_vars)
TARGET_LINK_LIBRARIES(test_env_vars PRIVATE cmocka::cmocka)
ADD_TEST(NAME test_env_vars COMMAND test_env_vars)

ADD_EXECUTABLE(test_units test_units.c "${PROJECT_SOURCE_DIR}/src/c/units.c")
SET_CMAKE_TARGET_PROPERTIES(TARGET test_units)
TARGET_INCLUDE_DIRECTORIES(test_units PRIVATE "${PROJECT_SOURCE_DIR}/src/c")
SET_COMPILER_WARNING_FLAGS(TARGET test_units)
TARGET_LINK_LIBRARIES(test_units PRIVATE cmocka::cmocka)
ADD_TEST(NAME test_units COMMAND test_units)

ADD_EXECUTABLE(test_settings test_settings.c "${PROJECT_SOURCE_DIR}/src/c/settings.c"
               "${PROJECT_SOURCE_DIR}/src/c/units.c")
SET_CMAKE_TARGET_PROPERTIES(TARGET test_settings)
TARGET_INCLUDE_DIRECTORIES(test_settings PRIVATE "${PROJECT_SOURCE_DIR}/src/c")
SET_COMPILER_WARNING_FLAGS(TARGET test_settings)
TARGET_LINK_LIBRARIES(test_settings PRIVATE cmocka::cmocka)
ADD_TEST(NAME test_settings COMMAND test_settings)
