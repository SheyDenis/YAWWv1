/**
 * @file logging.h
 * @author SheyDenis@users.noreply.github.com
 * @brief Logging macros on top of the SDK's app_log(), filtered by the level of g_logger.
 *
 * Each LOG_*() takes a printf style format string and its arguments:
 * @code
 * LOG_WARNING("Weather update failed %d times", count);
 * @endcode
 * Read the output with `scripts/pebble.sh logs`, or pass `--logs` to `install`.
 *
 * The level can be changed at run time with g_logger.set_log_level(). init_logger() turns logging off for good if
 * ENV_VAR_DISABLE_LOGGING is true. The arguments of a filtered out LOG_*() are still evaluated. Direct APP_LOG()
 * calls are not affected.
 * @date 12026-12-14
 *
 */

#ifndef YAWW_LOGGING_H_
#define YAWW_LOGGING_H_

#include <pebble.h>

/** The SDK's AppLogLevel, plus OFF. A level also lets through every level with a lower number. */
enum LogLevel {
  LOG_LEVEL_OFF = 0,
  LOG_LEVEL_ERROR = APP_LOG_LEVEL_ERROR,
  LOG_LEVEL_WARN = APP_LOG_LEVEL_WARNING,
  LOG_LEVEL_INFO = APP_LOG_LEVEL_INFO,
  LOG_LEVEL_DEBUG = APP_LOG_LEVEL_DEBUG,
  LOG_LEVEL_DEBUG_VERBOSE = APP_LOG_LEVEL_DEBUG_VERBOSE,
};

/** Logs a printf style message, with the signature of app_log(). */
typedef void (*log_func)(uint8_t log_level, char const* src_filename, int src_line_number, char const* fmt, ...);
/** Whether the current level lets `level` through. */
typedef bool (*logger_is_enabled_func)(enum LogLevel level);
/** The current level. */
typedef enum LogLevel (*log_level_func)(void);
/** Changes the current level. */
typedef void (*set_log_level_func)(enum LogLevel level);

/** The logger behind the LOG_*() macros. */
struct Logger {
  /** app_log(), or a no-op while the level is filtered out. set_log_level() switches them. */
  log_func log_error;
  log_func log_warning;
  log_func log_info;
  log_func log_debug;
  log_func log_verbose;

  /** Whether the current level lets `level` through. */
  logger_is_enabled_func logger_is_enabled;
  log_level_func log_level;
  /** Ignored once init_logger() turned logging off. */
  set_log_level_func set_log_level;
};

/** The global logger. Starts at DEFAULT_LOG_LEVEL, change it with g_logger.set_log_level(). */
extern struct Logger g_logger;

/** Applies ENV_VAR_DISABLE_LOGGING: if true, sets the level to OFF for good. Call once, before logging. */
void init_logger(void);

/** The level's name, e.g. "WARN". */
char const* log_level_to_string(enum LogLevel level);

/** Something failed. */
#define LOG_ERROR(...) g_logger.log_error(LOG_LEVEL_ERROR, __FILE_NAME__, __LINE__, __VA_ARGS__)
/** Something unexpected that the watchface can handle. */
#define LOG_WARNING(...) g_logger.log_warning(LOG_LEVEL_WARN, __FILE_NAME__, __LINE__, __VA_ARGS__)
/** Normal events worth knowing about. */
#define LOG_INFO(...) g_logger.log_info(LOG_LEVEL_INFO, __FILE_NAME__, __LINE__, __VA_ARGS__)
/** Details for debugging. */
#define LOG_DEBUG(...) g_logger.log_debug(LOG_LEVEL_DEBUG, __FILE_NAME__, __LINE__, __VA_ARGS__)
/** Very frequent or detailed debugging output. */
#define LOG_DEBUG_VERBOSE(...) g_logger.log_verbose(LOG_LEVEL_DEBUG_VERBOSE, __FILE_NAME__, __LINE__, __VA_ARGS__)

#endif  // YAWW_LOGGING_H_
