# The Pebble SDK's compiler, which scripts/install-sdk.sh installs in .pebble/.
SET(CMAKE_SYSTEM_NAME Generic)
SET(CMAKE_SYSTEM_PROCESSOR arm)

# The SDK version in use.
SET(PEBBLE_SDK "${CMAKE_CURRENT_LIST_DIR}/../.pebble/pebble-sdk/SDKs/current")
IF (NOT EXISTS "${PEBBLE_SDK}/sdk-core")
    MESSAGE(FATAL_ERROR "Pebble SDK not found at ${PEBBLE_SDK}: run scripts/install-sdk.sh")
ENDIF ()

SET(CMAKE_C_COMPILER "${PEBBLE_SDK}/toolchain/arm-none-eabi/bin/arm-none-eabi-gcc")
# The compiler check can't link an app without the SDK's linker script.
SET(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
