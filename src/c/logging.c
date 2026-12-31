/**
 * @file logging.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The global logger of logging.h.
 * @date 12026-12-14
 *
 */

#include "logging.h"

#include "constants.h"
#include "utils/attributes.h"

/// @brief The logger's current level.
static enum LogLevel g_log_level = DEFAULT_LOG_LEVEL;

/// @brief Implements Logger's log_level.
static enum LogLevel log_level(void) {
  return g_log_level;
}

/**
 * @brief A log_func that drops the message.
 *
 * Stands in for app_log() at the filtered out levels: the SDK has no vsnprintf() to forward the arguments with.
 */
static void drop_log(uint8_t level, char const* src_filename, int src_line_number, char const* fmt, ...) {
  MAYBE_UNUSED(level);
  MAYBE_UNUSED(src_filename);
  MAYBE_UNUSED(src_line_number);
  MAYBE_UNUSED(fmt);
}

/// @brief The log_func for messages of `level` while the logger's level is `current`.
#define LOG_FUNC_FOR(level, current) ((level) <= (current) ? &app_log : &drop_log)

/// @brief Implements Logger's set_log_level: points each log function at app_log() or drop_log().
static void set_log_level(enum LogLevel level) {
  g_log_level = level;
  g_logger.log_error = LOG_FUNC_FOR(LOG_LEVEL_ERROR, level);
  g_logger.log_warning = LOG_FUNC_FOR(LOG_LEVEL_WARN, level);
  g_logger.log_info = LOG_FUNC_FOR(LOG_LEVEL_INFO, level);
  g_logger.log_debug = LOG_FUNC_FOR(LOG_LEVEL_DEBUG, level);
  g_logger.log_verbose = LOG_FUNC_FOR(LOG_LEVEL_DEBUG_VERBOSE, level);
}

struct Logger g_logger = {
    .log_error = LOG_FUNC_FOR(LOG_LEVEL_ERROR, DEFAULT_LOG_LEVEL),
    .log_warning = LOG_FUNC_FOR(LOG_LEVEL_WARN, DEFAULT_LOG_LEVEL),
    .log_info = LOG_FUNC_FOR(LOG_LEVEL_INFO, DEFAULT_LOG_LEVEL),
    .log_debug = LOG_FUNC_FOR(LOG_LEVEL_DEBUG, DEFAULT_LOG_LEVEL),
    .log_verbose = LOG_FUNC_FOR(LOG_LEVEL_DEBUG_VERBOSE, DEFAULT_LOG_LEVEL),
    .log_level = log_level,
    .set_log_level = set_log_level,
};

char const* log_level_to_string(enum LogLevel level) {
  switch (level) {
    case LOG_LEVEL_OFF:
      return "OFF";
    case LOG_LEVEL_ERROR:
      return "ERROR";
    case LOG_LEVEL_WARN:
      return "WARN";
    case LOG_LEVEL_INFO:
      return "INFO";
    case LOG_LEVEL_DEBUG:
      return "DEBUG";
    case LOG_LEVEL_DEBUG_VERBOSE:
      return "DEBUG_VERBOSE";
  }
  return "OFF";
}
