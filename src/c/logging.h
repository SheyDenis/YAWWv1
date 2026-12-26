/**
 * @file logging.h
 * @author SheyDenis
 * @brief Logging macros on top of the SDK's APP_LOG(), filtered by the level of g_logger.
 *
 * Each LOG_*() takes a printf style format string and its arguments:
 * @code
 * LOG_WARNING("Weather update failed %d times", count);
 * @endcode
 * Read the output with `scripts/pebble.sh logs`, or pass `--logs` to `install`.
 *
 * The level is g_logger.level, which can be changed at run time. The arguments of a filtered out
 * LOG_*() are not evaluated, so they must not have side effects. Direct APP_LOG() calls are not affected.
 * @date 12026-12-14
 *
 */

#ifndef YAWW_LOGGING_H_
#define YAWW_LOGGING_H_

#include <pebble.h>

#ifndef DEFAULT_LOG_LEVEL
#define DEFAULT_LOG_LEVEL LOG_LEVEL_DEBUG
#endif

/** The SDK's AppLogLevel, plus OFF. A level also lets through every level with a lower number. */
enum LogLevel {
  LOG_LEVEL_OFF = 0,
  LOG_LEVEL_ERROR = APP_LOG_LEVEL_ERROR,
  LOG_LEVEL_WARN = APP_LOG_LEVEL_WARNING,
  LOG_LEVEL_INFO = APP_LOG_LEVEL_INFO,
  LOG_LEVEL_DEBUG = APP_LOG_LEVEL_DEBUG,
  LOG_LEVEL_DEBUG_VERBOSE = APP_LOG_LEVEL_DEBUG_VERBOSE,
};

/** What the LOG_*() macros check before logging. */
struct Logger {
  enum LogLevel level;
};

/** The global logger. Starts at DEFAULT_LOG_LEVEL, assign to its level to change it. */
extern struct Logger g_logger;

/** The level's name, e.g. "WARN". */
char const* log_level_to_string(enum LogLevel level);

/** Whether the logger's level lets `level` through. */
bool logger_is_enabled(struct Logger const* logger, enum LogLevel level);

/**
 * Logs through g_logger. A macro, so the caller's file and line are recorded. It calls app_log() itself:
 * APP_LOG() takes the format separately, which leaves its `...` empty for a message without arguments.
 */
#define LOG_AT(level, ...)                                  \
  do {                                                      \
    if (logger_is_enabled(&g_logger, level)) {              \
      app_log(level, __FILE_NAME__, __LINE__, __VA_ARGS__); \
    }                                                       \
  } while (0)

/** Something failed. */
#define LOG_ERROR(...) LOG_AT(LOG_LEVEL_ERROR, __VA_ARGS__)
/** Something unexpected that the watchface can handle. */
#define LOG_WARNING(...) LOG_AT(LOG_LEVEL_WARN, __VA_ARGS__)
/** Normal events worth knowing about. */
#define LOG_INFO(...) LOG_AT(LOG_LEVEL_INFO, __VA_ARGS__)
/** Details for debugging. */
#define LOG_DEBUG(...) LOG_AT(LOG_LEVEL_DEBUG, __VA_ARGS__)
/** Very frequent or detailed debugging output. */
#define LOG_DEBUG_VERBOSE(...) LOG_AT(LOG_LEVEL_DEBUG_VERBOSE, __VA_ARGS__)

#endif  // YAWW_LOGGING_H_
