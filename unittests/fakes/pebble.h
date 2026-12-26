/**
 * @file pebble.h
 * @author SheyDenis
 * @brief The parts of the SDK's pebble.h that the unit tested sources use. Each test implements app_log().
 *
 */

#ifndef YAWW_FAKE_PEBBLE_H_
#define YAWW_FAKE_PEBBLE_H_

#include <stdbool.h>
#include <stdint.h>

typedef enum {
  APP_LOG_LEVEL_ERROR = 1,
  APP_LOG_LEVEL_WARNING = 50,
  APP_LOG_LEVEL_INFO = 100,
  APP_LOG_LEVEL_DEBUG = 200,
  APP_LOG_LEVEL_DEBUG_VERBOSE = 255,
} AppLogLevel;

void app_log(uint8_t log_level, char const* src_filename, int src_line_number, char const* fmt, ...);

#define APP_LOG(level, fmt, args...) app_log(level, __FILE_NAME__, __LINE__, fmt, ##args)

#endif  // YAWW_FAKE_PEBBLE_H_
