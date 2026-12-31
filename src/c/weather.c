/**
 * @file weather.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The weather state of weather.h.
 * @date 12026-12-31
 *
 */

#include "weather.h"

#include "keys.h"
#include "settings.h"
#include "utils/clock.h"

#include <stdio.h>

/// @brief The condition until one is received. Shown with a period after it.
#define DEFAULT_CONDITION "Nothing yet"
/// @brief The update time until there is one.
#define DEFAULT_UPDATED_TEXT "Never."

/// @brief Sizes and limits of this file.
enum {
  CONDITION_SIZE = 13,    ///< @brief "Thunderstorm", the longest condition, and its NUL.
  UPDATED_TEXT_SIZE = 7,  ///< @brief DEFAULT_UPDATED_TEXT, the longest text, and its NUL.
};

/// @brief The last received weather. Counts as failed until there is one.
static struct WeatherData s_weather = {.failed_count = 1};
/// @brief Weather condition.
static char s_condition[CONDITION_SIZE] = DEFAULT_CONDITION;
/// @brief When the weather was last updated, as shown.
static char s_updated_text[UPDATED_TEXT_SIZE] = DEFAULT_UPDATED_TEXT;

struct WeatherData const* weather_data(void) {
  return &s_weather;
}

char const* weather_condition(void) {
  return s_condition;
}

char const* weather_updated_text(void) {
  return s_updated_text;
}

bool weather_set_field(Tuple const* tuple) {
  switch (tuple->key) {
    case KEY_SUNRISE:
      s_weather.sunrise = tuple->value->int32;
      break;
    case KEY_SUNSET:
      s_weather.sunset = tuple->value->int32;
      break;
    case KEY_TEMPERATURE:
      s_weather.temperature = tuple->value->int32;
      break;
    case KEY_MAX:
      s_weather.max = tuple->value->int32;
      break;
    case KEY_MIN:
      s_weather.min = tuple->value->int32;
      break;
    case KEY_WIND:
      s_weather.wind = tuple->value->int32;
      break;
    case KEY_HUMIDITY:
      s_weather.humidity = tuple->value->int32;
      break;
    case KEY_CLOUDS:
      s_weather.clouds = tuple->value->int32;
      break;
    case KEY_CONDITION:
      snprintf(s_condition, sizeof(s_condition), "%s", tuple->value->cstring);
      break;
    default:
      return false;
  }
  return true;
}

void weather_mark_updated(time_t now) {
  s_weather.updated_time = now;
  s_weather.wind_unit = (long)g_settings.wind_unit;
  format_clock(s_updated_text, sizeof(s_updated_text), localtime(&now));
  s_weather.temperature_unit = (long)g_settings.temperature_unit;
  s_weather.failed_count = 0;
}

void weather_mark_pending(void) {
  s_weather.failed_count = 1;
}

void weather_add_failure(void) {
  ++s_weather.failed_count;
}

bool weather_has_failed(void) {
  return s_weather.failed_count != 0;
}

bool weather_can_retry(void) {
  return s_weather.failed_count <= g_settings.weather_max_retries;
}

bool weather_is_stale(time_t now) {
  if (weather_has_failed()) {
    return true;
  }
  return (now - s_weather.updated_time) >= (g_settings.weather_update_interval * SECONDS_PER_MINUTE);
}

bool weather_is_due(int minute) {
  int const interval = g_settings.weather_update_interval;
  return ((interval > 0) && ((minute % interval) == 0 || (weather_has_failed() && weather_can_retry()))) != 0;
}

void weather_load(void) {
  if (persist_exists(KEY_DATA)) {
    persist_read_data(KEY_DATA, &s_weather, sizeof(s_weather));
    persist_read_string(PERSIST_KEY_CONDITION, s_condition, sizeof(s_condition));
    persist_read_string(KEY_WUPDATED_TIME_STRING, s_updated_text, sizeof(s_updated_text));
  }
}

void weather_save(void) {
  persist_write_data(KEY_DATA, &s_weather, sizeof(s_weather));
  persist_write_string(PERSIST_KEY_CONDITION, s_condition);
  persist_write_string(KEY_WUPDATED_TIME_STRING, s_updated_text);
}
