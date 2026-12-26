# The defines waf passes to the compiler for each platform, from build/c4che/<platform>_cache.py (SDK 4.44).
# Update them when the SDK version changes.

IF(PEBBLE_PLATFORM STREQUAL "aplite")
    SET(PEBBLE_DEFINITIONS
            RELEASE
            PBL_PLATFORM_APLITE
            PBL_BW
            PBL_RECT
            PBL_COMPASS
            PBL_DISPLAY_WIDTH=144
            PBL_DISPLAY_HEIGHT=168
            PBL_SDK_FROZEN
            PBL_SDK_3
            _TIME_H_
            time_t=long)
ELSEIF(PEBBLE_PLATFORM STREQUAL "basalt")
    SET(PEBBLE_DEFINITIONS
            RELEASE
            PBL_PLATFORM_BASALT
            PBL_COLOR
            PBL_RECT
            PBL_MICROPHONE
            PBL_SMARTSTRAP
            PBL_HEALTH
            PBL_COMPASS
            PBL_SMARTSTRAP_POWER
            PBL_DISPLAY_WIDTH=144
            PBL_DISPLAY_HEIGHT=168
            PBL_SDK_FROZEN
            PBL_SDK_3
            _TIME_H_
            time_t=long)
ELSEIF(PEBBLE_PLATFORM STREQUAL "diorite")
    SET(PEBBLE_DEFINITIONS
            RELEASE
            PBL_PLATFORM_DIORITE
            PBL_BW
            PBL_RECT
            PBL_MICROPHONE
            PBL_HEALTH
            PBL_SMARTSTRAP
            PBL_DISPLAY_WIDTH=144
            PBL_DISPLAY_HEIGHT=168
            PBL_SDK_FROZEN
            PBL_SDK_3
            _TIME_H_
            time_t=long)
ELSEIF(PEBBLE_PLATFORM STREQUAL "emery")
    SET(PEBBLE_DEFINITIONS
            RELEASE
            PBL_PLATFORM_EMERY
            PBL_COLOR
            PBL_RECT
            PBL_MICROPHONE
            PBL_SMARTSTRAP
            PBL_HEALTH
            PBL_SMARTSTRAP_POWER
            PBL_COMPASS
            PBL_TOUCH
            PBL_RGB_BACKLIGHT
            PBL_SPEAKER
            PBL_DISPLAY_WIDTH=200
            PBL_DISPLAY_HEIGHT=228
            PBL_SDK_3
            _TIME_H_
            time_t=long)
ELSEIF(PEBBLE_PLATFORM STREQUAL "flint")
    SET(PEBBLE_DEFINITIONS
            RELEASE
            PBL_PLATFORM_FLINT
            PBL_BW
            PBL_RECT
            PBL_MICROPHONE
            PBL_HEALTH
            PBL_COMPASS
            PBL_SPEAKER
            PBL_DISPLAY_WIDTH=144
            PBL_DISPLAY_HEIGHT=168
            PBL_SDK_3
            _TIME_H_
            time_t=long)
ELSE()
    MESSAGE(FATAL_ERROR "Unknown PEBBLE_PLATFORM: '${PEBBLE_PLATFORM}'")
ENDIF()

LIST(JOIN PEBBLE_DEFINITIONS " " definitions_text)
MESSAGE(STATUS "Pebble definitions for ${PEBBLE_PLATFORM}: ${definitions_text}")
