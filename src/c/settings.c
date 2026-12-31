/**
 * @file settings.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The global settings of settings.h.
 * @date 12026-12-26
 *
 */

#include "settings.h"

#include "constants.h"

#include <stddef.h>
#include <stdio.h>

/// @brief Sizes of this file.
enum {
  /// @brief Size of the dump_settings_to_string() buffer: the longest dump and its terminating NUL.
  DUMP_BUFFER_SIZE = 512,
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
};

char const* first_day_of_week_to_string(enum FirstDayOfWeek day) {
  switch (day) {
    case FIRST_DAY_OF_WEEK_SUNDAY:
      return "SUNDAY";
    case FIRST_DAY_OF_WEEK_MONDAY:
      return "MONDAY";
  }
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
           "\"vibrate_chime_interval\": %d, \"weather_update_interval\": %d}",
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
           settings->weather_update_interval);
  return buffer;
}
