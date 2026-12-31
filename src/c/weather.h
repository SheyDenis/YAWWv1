/**
 * @file weather.h
 * @author SheyDenis@users.noreply.github.com
 * @brief The last received weather, its persistence and its failed updates.
 * @date 12026-12-31
 *
 */

#ifndef YAWW_WEATHER_H_
#define YAWW_WEATHER_H_

#include <pebble.h>

/**
 * @brief The weather.
 *
 * Persisted as is under KEY_DATA: keep the fields, all long, in this order so that already stored weather still loads.
 */
struct WeatherData {
  long sunrise;           ///< @brief Sunrise, in local time.
  long sunset;            ///< @brief Sunset, in local time.
  long temperature;       ///< @brief Current temperature.
  long max;               ///< @brief High temperature.
  long min;               ///< @brief Low temperature.
  long wind;              ///< @brief Wind speed.
  long humidity;          ///< @brief Humidity, in percent.
  long clouds;            ///< @brief Cloudiness, in percent.
  long failed_count;      ///< @brief Failed updates since the last successful one.
  long updated_time;      ///< @brief When the weather was last received.
  long wind_unit;         ///< @brief The enum WindUnit of `wind`.
  long temperature_unit;  ///< @brief The enum TemperatureUnit of the temperatures.
};

/// @brief The last received weather.
struct WeatherData const* weather_data(void);

/// @brief The weather condition, e.g. "Clouds".
char const* weather_condition(void);

/// @brief When the weather was last received, as shown. Always the same buffer.
char const* weather_updated_text(void);

/// @brief Stores a value sent by the phone. Returns false if its key is not a weather one.
bool weather_set_field(Tuple const* tuple);

/// @brief Records that the weather was received at `now`, which clears the failures.
void weather_mark_updated(time_t now);

/// @brief Counts the weather as failed exactly once, until it is received.
void weather_mark_pending(void);

/// @brief Counts a failed update.
void weather_add_failure(void);

/// @brief Whether there were failed updates since the last successful one, or none succeeded yet.
bool weather_has_failed(void);

/// @brief Whether the failures are few enough to retry at once.
bool weather_can_retry(void);

/// @brief Whether the weather failed, or is older than the update interval at `now`.
bool weather_is_stale(time_t now);

/// @brief Whether to request the weather at `minute` of the hour: at the update interval, and every minute after a failure
/// until the retries are used up. Never if the interval is 0.
bool weather_is_due(int minute);

/// @brief Restores the persisted weather, if there is any.
void weather_load(void);

/// @brief Persists the weather.
void weather_save(void);

#endif  // YAWW_WEATHER_H_
