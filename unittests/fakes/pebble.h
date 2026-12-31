/**
 * @file pebble.h
 * @author SheyDenis@users.noreply.github.com
 * @brief The parts of the SDK's pebble.h that the unit tested sources use. Each test implements app_log().
 *
 */

#ifndef YAWW_FAKE_PEBBLE_H_
#define YAWW_FAKE_PEBBLE_H_

#include <stdbool.h>
#include <stdint.h>

/// @brief The SDK's log levels.
typedef enum {
  APP_LOG_LEVEL_ERROR = 1,            ///< @brief Errors.
  APP_LOG_LEVEL_WARNING = 50,         ///< @brief Warnings.
  APP_LOG_LEVEL_INFO = 100,           ///< @brief Info.
  APP_LOG_LEVEL_DEBUG = 200,          ///< @brief Debug.
  APP_LOG_LEVEL_DEBUG_VERBOSE = 255,  ///< @brief Verbose debug.
} AppLogLevel;

/// @brief The SDK's printf style logging, implemented by each test.
void app_log(uint8_t log_level, char const* src_filename, int src_line_number, char const* fmt, ...);

#endif  // YAWW_FAKE_PEBBLE_H_
