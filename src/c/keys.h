/**
 * @file keys.h
 * @author SheyDenis@users.noreply.github.com
 * @brief The AppMessage and persistent storage keys.
 * @date 12026-12-31
 *
 */

#ifndef YAWW_KEYS_H_
#define YAWW_KEYS_H_

/// @brief The keys of the messages with the phone. Keep them in sync with `messageKeys` of package.json.
enum MessageKey {
  KEY_SUNRISE = 0,                   ///< @brief Sunrise time.
  KEY_SUNSET = 1,                    ///< @brief Sunset time.
  KEY_TEMPERATURE = 2,               ///< @brief Current temperature.
  KEY_MAX = 3,                       ///< @brief High temperature.
  KEY_MIN = 4,                       ///< @brief Low temperature.
  KEY_WIND = 5,                      ///< @brief Wind speed.
  KEY_HUMIDITY = 6,                  ///< @brief Humidity, in percent.
  KEY_CLOUDS = 7,                    ///< @brief Cloudiness, in percent.
  KEY_CONDITION = 10,                ///< @brief Weather condition.
  KEY_API_KEY = 11,                  ///< @brief OpenWeatherMap API key.
  KEY_TEMPERATURE_UNIT = 12,         ///< @brief Temperature unit: its name to the phone, its enum value from it.
  KEY_WIND_UNIT = 13,                ///< @brief Wind unit: its name to the phone, its enum value from it.
  KEY_LOG_LEVEL = 14,                ///< @brief Log level's name.
  KEY_FIRST_DAY_OF_WEEK = 15,        ///< @brief Calendar's first day, an enum FirstDayOfWeek.
  KEY_VIBRATE_ON_CONNECT = 16,       ///< @brief Setting vibrate_on_connect.
  KEY_VIBRATE_ON_DISCONNECT = 17,    ///< @brief Setting vibrate_on_disconnect.
  KEY_VIBRATE_ON_ERROR = 18,         ///< @brief Setting vibrate_on_error.
  KEY_LIGHT_ON_START = 19,           ///< @brief Setting light_on_start.
  KEY_HIGHLIGHT_OLD_WEATHER = 20,    ///< @brief Setting highlight_old_weather.
  KEY_WEATHER_MAX_RETRIES = 21,      ///< @brief Setting weather_max_retries.
  KEY_VIBRATE_CHIME_INTERVAL = 22,   ///< @brief Setting vibrate_chime_interval.
  KEY_WEATHER_UPDATE_INTERVAL = 23,  ///< @brief Setting weather_update_interval.
  KEY_TIMEOUT = 99,                  ///< @brief The phone failed to get the location or the weather.
};

/// @brief The enumerator's name, e.g. "KEY_WIND". A value outside the enum is logged and gives "UNKNOWN".
char const* message_key_to_string(enum MessageKey key);

/// @brief The keys of the persistent storage. Don't change the numbers: stored data would no longer be found.
enum PersistKey {
  PERSIST_KEY_CONDITION = KEY_CONDITION,  ///< @brief Weather condition.
  KEY_WUPDATED_TIME_STRING = 20,          ///< @brief Last weather update's time.
  KEY_CONNECTION_STATUS = 21,             ///< @brief Bluetooth connection state.
  KEY_DATA = 30,                          ///< @brief struct WeatherData.
  KEY_SETTINGS = 31,                      ///< @brief Settings.
};

#endif  // YAWW_KEYS_H_
