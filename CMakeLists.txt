# IDE indexing and the C unit tests: nothing here produces the watchface, which waf builds with `uv run poe build`.
CMAKE_MINIMUM_REQUIRED(VERSION 3.21)

# The tests run on the host with its compiler, so they replace the IDE target, which uses the SDK's.
OPTION(BUILD_TESTING "Build the C unit tests of unittests/ instead of the IDE target" OFF)
IF (BUILD_TESTING)
    PROJECT(YAWW C)
    ENABLE_TESTING()
    ADD_SUBDIRECTORY(unittests)
    RETURN()
ENDIF ()

# The presets set the toolchain file and PEBBLE_PLATFORM: without them CMake would use the host compiler.
IF (NOT CMAKE_TOOLCHAIN_FILE)
    MESSAGE(FATAL_ERROR "Configure with a preset of CMakePresets.json, e.g. `cmake --preset basalt`")
ENDIF ()

PROJECT(YAWW C)

# PEBBLE_DEFINITIONS of the selected platform.
INCLUDE(cmake/PebbleDefinitions.cmake)

# Target properties and warnings.
INCLUDE(cmake/CMakeUtils.cmake)
INCLUDE(cmake/CompilerUtils.cmake)

# pebble.h includes headers that waf generates.
IF (NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/build/include/message_keys.auto.h")
    MESSAGE(WARNING "The generated headers are missing: run `uv run poe build`")
ENDIF ()

# The target that gives the IDE the sources and their flags. It is not part of the default build.
FILE(GLOB_RECURSE sources CONFIGURE_DEPENDS src/c/*.c src/c/*.h)
ADD_LIBRARY(yaww_ide OBJECT EXCLUDE_FROM_ALL ${sources})
TARGET_COMPILE_DEFINITIONS(yaww_ide PRIVATE ${PEBBLE_DEFINITIONS})
TARGET_COMPILE_OPTIONS(yaww_ide PRIVATE -mcpu=cortex-m3 -mthumb)
SET_CMAKE_TARGET_PROPERTIES(TARGET yaww_ide)
SET_COMPILER_WARNING_FLAGS(TARGET yaww_ide SUPPRESS c23-extensions)
# The project's headers are included by their path from src/c/.
TARGET_INCLUDE_DIRECTORIES(yaww_ide PRIVATE src/c)
TARGET_INCLUDE_DIRECTORIES(yaww_ide SYSTEM PRIVATE
                           "${PEBBLE_SDK}/sdk-core/pebble/${PEBBLE_PLATFORM}/include"
                           build/include
                           build/${PEBBLE_PLATFORM})
