# The C unit tests, built and run on the host. The tests of the sources that use the SDK
# compile against its headers, with fakes/pebble.c in place of its functions.
INCLUDE("${PROJECT_SOURCE_DIR}/cmake/CMakeUtils.cmake")
INCLUDE("${PROJECT_SOURCE_DIR}/cmake/CompilerUtils.cmake")
FIND_PACKAGE(cmocka CONFIG REQUIRED)

ADD_EXECUTABLE(test-env-vars test-env-vars.c "${PROJECT_SOURCE_DIR}/src/c/utils/env-vars.c")
SET_CMAKE_TARGET_PROPERTIES(TARGET test-env-vars)
TARGET_INCLUDE_DIRECTORIES(test-env-vars PRIVATE "${PROJECT_SOURCE_DIR}/src/c")
# setenv() and unsetenv() are POSIX, which C99 without extensions hides.
TARGET_COMPILE_DEFINITIONS(test-env-vars PRIVATE _POSIX_C_SOURCE=200112L)
SET_COMPILER_WARNING_FLAGS(TARGET test-env-vars)
TARGET_LINK_LIBRARIES(test-env-vars PRIVATE cmocka::cmocka)
ADD_TEST(NAME test-env-vars COMMAND test-env-vars)

ADD_EXECUTABLE(test-units test-units.c "${PROJECT_SOURCE_DIR}/src/c/units.c")
SET_CMAKE_TARGET_PROPERTIES(TARGET test-units)
TARGET_INCLUDE_DIRECTORIES(test-units PRIVATE "${PROJECT_SOURCE_DIR}/src/c")
SET_COMPILER_WARNING_FLAGS(TARGET test-units)
TARGET_LINK_LIBRARIES(test-units PRIVATE cmocka::cmocka)
ADD_TEST(NAME test-units COMMAND test-units)

ADD_EXECUTABLE(test-settings test-settings.c "${PROJECT_SOURCE_DIR}/src/c/settings.c"
               "${PROJECT_SOURCE_DIR}/src/c/units.c")
SET_CMAKE_TARGET_PROPERTIES(TARGET test-settings)
TARGET_INCLUDE_DIRECTORIES(test-settings PRIVATE "${PROJECT_SOURCE_DIR}/src/c")
SET_COMPILER_WARNING_FLAGS(TARGET test-settings)
TARGET_LINK_LIBRARIES(test-settings PRIVATE cmocka::cmocka)
ADD_TEST(NAME test-settings COMMAND test-settings)

# The SDK's headers, and those `uv run poe build` generates, which pebble.h includes.
SET(PEBBLE_SDK_PLATFORMS "${PROJECT_SOURCE_DIR}/.pebble/pebble-sdk/SDKs/current/sdk-core/pebble")
SET(PEBBLE_BUILD "${PROJECT_SOURCE_DIR}/build")
FOREACH (platform basalt emery)
    IF (NOT EXISTS "${PEBBLE_SDK_PLATFORMS}/${platform}/include/pebble.h")
        MESSAGE(FATAL_ERROR "Pebble SDK not found: run scripts/install-sdk.sh")
    ENDIF ()
    IF (NOT EXISTS "${PEBBLE_BUILD}/include/message_keys.auto.h"
        OR NOT EXISTS "${PEBBLE_BUILD}/${platform}/src/resource_ids.auto.h")
        MESSAGE(FATAL_ERROR "The generated headers are missing: run `uv run poe build`")
    ENDIF ()
ENDFOREACH ()

# Adds a test of the sources that use the SDK, built as for PLATFORM. The arguments after PLATFORM are the sources under
# src/c/.
FUNCTION(ADD_PEBBLE_TEST_PLATFORM NAME SOURCE PLATFORM)
    SET(PEBBLE_PLATFORM ${PLATFORM})
    INCLUDE("${PROJECT_SOURCE_DIR}/cmake/PebbleDefinitions.cmake")
    # These are for the watch's C library, and break the host's <time.h>.
    LIST(REMOVE_ITEM PEBBLE_DEFINITIONS _TIME_H_ time_t=long)
    LIST(TRANSFORM ARGN PREPEND "${PROJECT_SOURCE_DIR}/src/c/" OUTPUT_VARIABLE sources)
    ADD_EXECUTABLE(${NAME} ${SOURCE} fakes/pebble.c ${sources})
    SET_CMAKE_TARGET_PROPERTIES(TARGET ${NAME})
    TARGET_INCLUDE_DIRECTORIES(${NAME} PRIVATE "${PROJECT_SOURCE_DIR}/src/c")
    # fakes/ comes first: its pebble.h includes the SDK's with #include_next.
    TARGET_INCLUDE_DIRECTORIES(${NAME} SYSTEM PRIVATE
                               fakes
                               "${PEBBLE_SDK_PLATFORMS}/${PLATFORM}/include"
                               "${PEBBLE_BUILD}/include"
                               "${PEBBLE_BUILD}/${PLATFORM}")
    # setenv() is POSIX, which C99 without extensions hides.
    TARGET_COMPILE_DEFINITIONS(${NAME} PRIVATE _POSIX_C_SOURCE=200112L ${PEBBLE_DEFINITIONS})
    SET_COMPILER_WARNING_FLAGS(TARGET ${NAME} SUPPRESS c23-extensions)
    TARGET_LINK_LIBRARIES(${NAME} PRIVATE cmocka::cmocka)
    ADD_TEST(NAME ${NAME} COMMAND ${NAME})
ENDFUNCTION()

# Adds the test NAME.c at both display sizes. The arguments after NAME are the sources under src/c/.
FUNCTION(ADD_PEBBLE_TEST NAME)
    ADD_PEBBLE_TEST_PLATFORM(${NAME} ${NAME}.c basalt ${ARGN})
    ADD_PEBBLE_TEST_PLATFORM(${NAME}-emery ${NAME}.c emery ${ARGN})
ENDFUNCTION()

ADD_PEBBLE_TEST_PLATFORM(test-logging test-logging.c basalt logging.c utils/env-vars.c)
ADD_PEBBLE_TEST(test-weather weather.c utils/clock.c settings.c units.c)
ADD_PEBBLE_TEST(test-bluetooth bluetooth.c weather.c ui/title-bar-layer.c ui/ui-layer.c utils/clock.c settings.c units.c)
ADD_PEBBLE_TEST(test-calendar ui/calendar-layer.c ui/ui-layer.c settings.c units.c)
ADD_PEBBLE_TEST(test-layers ui/ui-layer.c ui/date-layer.c ui/time-layer.c ui/title-bar-layer.c
                ui/weather-layer.c weather.c utils/clock.c settings.c units.c)
ADD_PEBBLE_TEST(test-main-window ui/main-window.c ui/ui-layer.c ui/calendar-layer.c ui/date-layer.c ui/time-layer.c
                ui/title-bar-layer.c ui/weather-layer.c weather.c utils/clock.c settings.c units.c)
ADD_PEBBLE_TEST(test-messaging messaging.c logging.c utils/env-vars.c utils/pebble-strings.c ui/ui-layer.c
                ui/weather-layer.c weather.c utils/clock.c settings.c units.c)
# int32_t is long on the watch, where messaging.c's cast to int is needed, but int on the host.
SET_SOURCE_FILES_PROPERTIES("${PROJECT_SOURCE_DIR}/src/c/messaging.c" PROPERTIES COMPILE_OPTIONS -Wno-useless-cast)
