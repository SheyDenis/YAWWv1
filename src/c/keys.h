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
  KEY_SUNRISE = 0,            ///< @brief Sunrise time.
  KEY_SUNSET = 1,             ///< @brief Sunset time.
  KEY_TEMPERATURE = 2,        ///< @brief Current temperature.
  KEY_MAX = 3,                ///< @brief High temperature.
  KEY_MIN = 4,                ///< @brief Low temperature.
  KEY_WIND = 5,               ///< @brief Wind speed.
  KEY_HUMIDITY = 6,           ///< @brief Humidity, in percent.
  KEY_CLOUDS = 7,             ///< @brief Cloudiness, in percent.
  KEY_CONDITION = 10,         ///< @brief Weather condition.
  KEY_API_KEY = 11,           ///< @brief OpenWeatherMap API key.
  KEY_TEMPERATURE_UNIT = 12,  ///< @brief Temperature unit's name.
  KEY_WIND_UNIT = 13,         ///< @brief Wind unit's name.
  KEY_LOG_LEVEL = 14,         ///< @brief Log level's name.
  KEY_TIMEOUT = 99,           ///< @brief The phone failed to get the location, or timed out.
};

/// @brief The keys of the persistent storage. Don't change the numbers: stored data would no longer be found.
enum PersistKey {
  PERSIST_KEY_CONDITION = KEY_CONDITION,  ///< @brief Weather condition.
  KEY_WUPDATED_TIME_STRING = 20,          ///< @brief Last weather update's time.
  KEY_CONNECTION_STATUS = 21,             ///< @brief Bluetooth connection state.
  KEY_DATA = 30,                          ///< @brief struct WeatherData.
};

#endif  // YAWW_KEYS_H_
