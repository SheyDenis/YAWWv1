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

# Adds a test of the sources that use the SDK, with fakes/pebble.c in its place, for a display of WIDTH x HEIGHT. The
# arguments after HEIGHT are the sources under src/c/.
FUNCTION(ADD_PEBBLE_TEST_SIZE NAME SOURCE WIDTH HEIGHT)
    LIST(TRANSFORM ARGN PREPEND "${PROJECT_SOURCE_DIR}/src/c/" OUTPUT_VARIABLE sources)
    ADD_EXECUTABLE(${NAME} ${SOURCE} fakes/pebble.c ${sources})
    SET_CMAKE_TARGET_PROPERTIES(TARGET ${NAME})
    TARGET_INCLUDE_DIRECTORIES(${NAME} PRIVATE fakes "${PROJECT_SOURCE_DIR}/src/c")
    # setenv() is POSIX, which C99 without extensions hides.
    TARGET_COMPILE_DEFINITIONS(${NAME} PRIVATE _POSIX_C_SOURCE=200112L
                               PBL_DISPLAY_WIDTH=${WIDTH} PBL_DISPLAY_HEIGHT=${HEIGHT})
    SET_COMPILER_WARNING_FLAGS(TARGET ${NAME} SUPPRESS c23-extensions)
    TARGET_LINK_LIBRARIES(${NAME} PRIVATE cmocka::cmocka)
    ADD_TEST(NAME ${NAME} COMMAND ${NAME})
ENDFUNCTION()

# Adds the test NAME.c at both display sizes. The arguments after NAME are the sources under src/c/.
FUNCTION(ADD_PEBBLE_TEST NAME)
    ADD_PEBBLE_TEST_SIZE(${NAME} ${NAME}.c 144 168 ${ARGN})
    ADD_PEBBLE_TEST_SIZE(${NAME}_emery ${NAME}.c 200 228 ${ARGN})
ENDFUNCTION()

ADD_PEBBLE_TEST(test_weather weather.c utils/clock.c settings.c units.c)
ADD_PEBBLE_TEST(test_bluetooth bluetooth.c weather.c ui/title-bar-layer.c ui/ui-layer.c utils/clock.c settings.c units.c)
ADD_PEBBLE_TEST(test_calendar ui/calendar-layer.c ui/ui-layer.c settings.c units.c)
ADD_PEBBLE_TEST(test_layers ui/ui-layer.c ui/date-layer.c ui/time-layer.c ui/title-bar-layer.c
                ui/weather-layer.c weather.c utils/clock.c settings.c units.c)
