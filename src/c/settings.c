/**
 * @file settings.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The global settings of settings.h.
 * @date 12026-12-26
 *
 */

#include "settings.h"

#include "constants.h"
#include "keys.h"

#include <stddef.h>
#include <stdio.h>

/// @brief Sizes of this file.
enum {
  /// @brief Size of the dump_settings_to_string() buffer: the longest dump and its terminating NUL.
  DUMP_BUFFER_SIZE = 512,
  MAX_WEATHER_MAX_RETRIES = 50,      ///< @brief Most retries.
  MAX_VIBRATE_CHIME_INTERVAL = 60,   ///< @brief Longest chime interval: hourly.
  MAX_WEATHER_UPDATE_INTERVAL = 60,  ///< @brief Longest update interval: hourly.
};

Settings g_settings = {
    .api_key = DEFAULT_OPEN_WEATHER_MAP_API_KEY,
    .temperature_unit = DEFAULT_TEMPERATURE_UNIT,
    .wind_unit = DEFAULT_WIND_UNIT,
    .first_day_of_week = DEFAULT_FIRST_DAY_OF_WEEK,
    .vibrate_on_connect = DEFAULT_VIBRATE_ON_CONNECT,
    .vibrate_on_disconnect = DEFAULT_VIBRATE_ON_DISCONNECT,
    .vibrate_on_error = DEFAULT_VIBRATE_ON_ERROR,
    .light_on_start = DEFAULT_LIGHT_ON_START,
    .highlight_old_weather = DEFAULT_HIGHLIGHT_OLD_WEATHER,
    .weather_max_retries = DEFAULT_WEATHER_MAX_RETRIES,
    .vibrate_chime_interval = DEFAULT_VIBRATE_CHIME_INTERVAL,
    .weather_update_interval = DEFAULT_WEATHER_UPDATE_INTERVAL,
    .log_level = DEFAULT_LOG_LEVEL,
};

bool settings_has_api_key(void) {
  return g_settings.api_key[0] != '\0';
}

/// @brief The number of `tuple` if it is one from 0 to `max`, else `current`, logging the rejected key.
static int read_number(Tuple const* tuple, int max, int current) {
  int const value = ((tuple->type == TUPLE_INT) || (tuple->type == TUPLE_UINT)) ? (int)tuple->value->int32 : -1;
  if ((value < 0) || (value > max)) {
    LOG_WARNING("Invalid value of setting %d", (int)tuple->key);
    return current;
  }
  return value;
}

/// @brief Whether `value` is one of enum LogLevel's, which aren't contiguous.
static bool is_log_level(int value) {
  switch (value) {
    case LOG_LEVEL_OFF:
    case LOG_LEVEL_ERROR:
    case LOG_LEVEL_WARN:
    case LOG_LEVEL_INFO:
    case LOG_LEVEL_DEBUG:
    case LOG_LEVEL_DEBUG_VERBOSE:
      return true;
    default:
      return false;
  }
}

/// @brief Stores the log level of `tuple` if it is one, and applies it.
static void read_log_level(Tuple const* tuple) {
  int const value = read_number(tuple, LOG_LEVEL_DEBUG_VERBOSE, (int)g_settings.log_level);
  if (!is_log_level(value)) {
    LOG_WARNING("Invalid value of setting %d", (int)tuple->key);
    return;
  }
  g_settings.log_level = (enum LogLevel)value;
  g_logger.set_log_level(g_settings.log_level);
}

/// @brief Stores the API key of `tuple` if it is a string that fits.
static void read_api_key(Tuple const* tuple) {
  if ((tuple->type != TUPLE_CSTRING) || (tuple->length > API_KEY_SIZE)) {
    LOG_WARNING("Invalid value of setting %d", (int)tuple->key);
    return;
  }
  snprintf(g_settings.api_key, sizeof(g_settings.api_key), "%s", tuple->value->cstring);
}

/// @brief settings_set_field() of the on and off settings.
static bool set_flag(Tuple const* tuple) {
  bool* flag = NULL;
  switch (tuple->key) {
    case KEY_VIBRATE_ON_CONNECT:
      flag = &g_settings.vibrate_on_connect;
      break;
    case KEY_VIBRATE_ON_DISCONNECT:
      flag = &g_settings.vibrate_on_disconnect;
      break;
    case KEY_VIBRATE_ON_ERROR:
      flag = &g_settings.vibrate_on_error;
      break;
    case KEY_LIGHT_ON_START:
      flag = &g_settings.light_on_start;
      break;
    case KEY_HIGHLIGHT_OLD_WEATHER:
      flag = &g_settings.highlight_old_weather;
      break;
    default:
      return false;
  }
  *flag = read_number(tuple, 1, (int)*flag) != 0;
  return true;
}

bool settings_set_field(Tuple const* tuple) {
  switch (tuple->key) {
    case KEY_API_KEY:
      read_api_key(tuple);
      break;
    case KEY_LOG_LEVEL:
      read_log_level(tuple);
      break;
    case KEY_TEMPERATURE_UNIT:
      g_settings.temperature_unit = (enum TemperatureUnit)read_number(tuple, TEMPERATURE_UNIT_FAHRENHEIT, (int)g_settings.temperature_unit);
      break;
    case KEY_WIND_UNIT:
      g_settings.wind_unit = (enum WindUnit)read_number(tuple, WIND_UNIT_MILES_PER_HOUR, (int)g_settings.wind_unit);
      break;
    case KEY_FIRST_DAY_OF_WEEK:
      g_settings.first_day_of_week = (enum FirstDayOfWeek)read_number(tuple, FIRST_DAY_OF_WEEK_MONDAY, (int)g_settings.first_day_of_week);
      break;
    case KEY_WEATHER_MAX_RETRIES:
      g_settings.weather_max_retries = read_number(tuple, MAX_WEATHER_MAX_RETRIES, g_settings.weather_max_retries);
      break;
    case KEY_VIBRATE_CHIME_INTERVAL:
      g_settings.vibrate_chime_interval = read_number(tuple, MAX_VIBRATE_CHIME_INTERVAL, g_settings.vibrate_chime_interval);
      break;
    case KEY_WEATHER_UPDATE_INTERVAL:
      g_settings.weather_update_interval = read_number(tuple, MAX_WEATHER_UPDATE_INTERVAL, g_settings.weather_update_interval);
      break;
    default:
      return set_flag(tuple);
  }
  return true;
}

/// @brief `stored` if it is from 0 to `max`, else `fallback`.
static int stored_or(int stored, int max, int fallback) {
  return ((stored < 0) || (stored > max)) ? fallback : stored;
}

void settings_load(void) {
  LOG_DEBUG("Loading the settings");
  if (!persist_exists(KEY_SETTINGS)) {
    LOG_DEBUG("No stored settings");
    return;
  }
  persist_read_data(KEY_SETTINGS, &g_settings, sizeof(g_settings));
  g_settings.api_key[API_KEY_SIZE - 1] = '\0';
  g_settings.temperature_unit =
      (enum TemperatureUnit)stored_or((int)g_settings.temperature_unit, TEMPERATURE_UNIT_FAHRENHEIT, DEFAULT_TEMPERATURE_UNIT);
  g_settings.wind_unit = (enum WindUnit)stored_or((int)g_settings.wind_unit, WIND_UNIT_MILES_PER_HOUR, DEFAULT_WIND_UNIT);
  g_settings.first_day_of_week =
      (enum FirstDayOfWeek)stored_or((int)g_settings.first_day_of_week, FIRST_DAY_OF_WEEK_MONDAY, DEFAULT_FIRST_DAY_OF_WEEK);
  g_settings.weather_max_retries = stored_or(g_settings.weather_max_retries, MAX_WEATHER_MAX_RETRIES, DEFAULT_WEATHER_MAX_RETRIES);
  g_settings.vibrate_chime_interval =
      stored_or(g_settings.vibrate_chime_interval, MAX_VIBRATE_CHIME_INTERVAL, DEFAULT_VIBRATE_CHIME_INTERVAL);
  g_settings.weather_update_interval =
      stored_or(g_settings.weather_update_interval, MAX_WEATHER_UPDATE_INTERVAL, DEFAULT_WEATHER_UPDATE_INTERVAL);
  if (!is_log_level((int)g_settings.log_level)) {
    g_settings.log_level = DEFAULT_LOG_LEVEL;
  }
  g_logger.set_log_level(g_settings.log_level);
  LOG_DEBUG("Loaded the settings");
}

void settings_save(void) {
  persist_write_data(KEY_SETTINGS, &g_settings, sizeof(g_settings));
}

char const* first_day_of_week_to_string(enum FirstDayOfWeek day) {
  switch (day) {
    case FIRST_DAY_OF_WEEK_SUNDAY:
      return "SUNDAY";
    case FIRST_DAY_OF_WEEK_MONDAY:
      return "MONDAY";
  }
  LOG_ERROR("Unknown first day of week: %d", (int)day);
  return "SUNDAY";
}

char const* mask_api_key(char const* api_key) {
  return (api_key == NULL || api_key[0] == '\0') ? "" : "****";
}

/// @brief The JSON literal of `value`.
static char const* bool_to_string(bool value) {
  return value ? "true" : "false";
}

char const* dump_settings_to_string(Settings const* settings) {
  static char buffer[DUMP_BUFFER_SIZE];
  snprintf(buffer,
           sizeof(buffer),
           "{\"api_key\": \"%s\", \"temperature_unit\": \"%s\", \"wind_unit\": \"%s\", \"first_day_of_week\": \"%s\", "
           "\"vibrate_on_connect\": %s, \"vibrate_on_disconnect\": %s, \"vibrate_on_error\": %s, "
           "\"light_on_start\": %s, \"highlight_old_weather\": %s, \"weather_max_retries\": %d, "
           "\"vibrate_chime_interval\": %d, \"weather_update_interval\": %d, \"log_level\": \"%s\"}",
           mask_api_key(settings->api_key),
           temperature_unit_to_string(settings->temperature_unit),
           wind_unit_to_string(settings->wind_unit),
           first_day_of_week_to_string(settings->first_day_of_week),
           bool_to_string(settings->vibrate_on_connect),
           bool_to_string(settings->vibrate_on_disconnect),
           bool_to_string(settings->vibrate_on_error),
           bool_to_string(settings->light_on_start),
           bool_to_string(settings->highlight_old_weather),
           settings->weather_max_retries,
           settings->vibrate_chime_interval,
           settings->weather_update_interval,
           log_level_to_string(settings->log_level));
  return buffer;
}
