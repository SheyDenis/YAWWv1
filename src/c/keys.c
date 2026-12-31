/**
 * @file keys.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The names of keys.h.
 * @date 12026-12-31
 *
 */

#include "keys.h"

#include "logging.h"

char const* message_key_to_string(enum MessageKey key) {
  switch (key) {
    case KEY_SUNRISE:
      return "KEY_SUNRISE";
    case KEY_SUNSET:
      return "KEY_SUNSET";
    case KEY_TEMPERATURE:
      return "KEY_TEMPERATURE";
    case KEY_MAX:
      return "KEY_MAX";
    case KEY_MIN:
      return "KEY_MIN";
    case KEY_WIND:
      return "KEY_WIND";
    case KEY_HUMIDITY:
      return "KEY_HUMIDITY";
    case KEY_CLOUDS:
      return "KEY_CLOUDS";
    case KEY_CONDITION:
      return "KEY_CONDITION";
    case KEY_API_KEY:
      return "KEY_API_KEY";
    case KEY_TEMPERATURE_UNIT:
      return "KEY_TEMPERATURE_UNIT";
    case KEY_WIND_UNIT:
      return "KEY_WIND_UNIT";
    case KEY_LOG_LEVEL:
      return "KEY_LOG_LEVEL";
    case KEY_FIRST_DAY_OF_WEEK:
      return "KEY_FIRST_DAY_OF_WEEK";
    case KEY_VIBRATE_ON_CONNECT:
      return "KEY_VIBRATE_ON_CONNECT";
    case KEY_VIBRATE_ON_DISCONNECT:
      return "KEY_VIBRATE_ON_DISCONNECT";
    case KEY_VIBRATE_ON_ERROR:
      return "KEY_VIBRATE_ON_ERROR";
    case KEY_LIGHT_ON_START:
      return "KEY_LIGHT_ON_START";
    case KEY_HIGHLIGHT_OLD_WEATHER:
      return "KEY_HIGHLIGHT_OLD_WEATHER";
    case KEY_WEATHER_MAX_RETRIES:
      return "KEY_WEATHER_MAX_RETRIES";
    case KEY_VIBRATE_CHIME_INTERVAL:
      return "KEY_VIBRATE_CHIME_INTERVAL";
    case KEY_WEATHER_UPDATE_INTERVAL:
      return "KEY_WEATHER_UPDATE_INTERVAL";
    case KEY_TIMEOUT:
      return "KEY_TIMEOUT";
  }
  LOG_ERROR("Unknown message key: %d", (int)key);
  return "UNKNOWN";
}
