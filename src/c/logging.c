/**
 * @file logging.c
 * @author SheyDenis
 * @brief The global logger of logging.h.
 * @date 12026-12-14
 *
 */

#include "logging.h"

struct Logger g_logger = {.level = DEFAULT_LOG_LEVEL};

bool logger_is_enabled(struct Logger const* logger, enum LogLevel level) {
  return level <= logger->level;
}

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
