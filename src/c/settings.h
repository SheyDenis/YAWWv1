/**
 * @file settings.h
 * @author SheyDenis@users.noreply.github.com
 * @brief The watchface's settings, in the g_settings singleton.
 * @date 12026-12-26
 *
 */

#ifndef YAWW_SETTINGS_H_
#define YAWW_SETTINGS_H_

#include "units.h"

#include <stdbool.h>

/// @brief The day the calendar starts on.
enum FirstDayOfWeek {
  FIRST_DAY_OF_WEEK_SUNDAY,  ///< @brief Sunday.
  FIRST_DAY_OF_WEEK_MONDAY,  ///< @brief Monday.
};

/// @brief The watchface's settings.
typedef struct Settings {
  /// @brief The OpenWeatherMap API key. Mask it with mask_api_key() before logging it.
  char const* api_key;
  /// @brief The unit temperatures are shown in.
  enum TemperatureUnit temperature_unit;
  /// @brief The unit wind speeds are shown in.
  enum WindUnit wind_unit;
  /// @brief The calendar's first day.
  enum FirstDayOfWeek first_day_of_week;
  /// @brief Vibrate when Bluetooth connects.
  bool vibrate_on_connect;
  /// @brief Vibrate when Bluetooth disconnects.
  bool vibrate_on_disconnect;
  /// @brief Vibrate once the retries of a failed weather update are used up.
  bool vibrate_on_error;
  /// @brief Turn the backlight on when the watchface starts.
  bool light_on_start;
  /// @brief Highlight the update time once the retries of a failed update are used up.
  bool highlight_old_weather;
  /// @brief Failed updates after which there are no immediate retries.
  int weather_max_retries;
  /// @brief Vibrate every this many minutes, 0 to never.
  int vibrate_chime_interval;
  /// @brief How often to update the weather, in minutes.
  int weather_update_interval;
} Settings;

/// @brief The global settings, each field starting at its DEFAULT_* of constants.h.
extern Settings g_settings;

/// @brief The day's name, e.g. "SUNDAY", for logging. A value outside the enum gives "SUNDAY", the default.
char const* first_day_of_week_to_string(enum FirstDayOfWeek day);

/**
 * @brief What to log instead of `api_key`: "****", or "" if there is no key, so that a missing one shows. NULL counts as no
 * key. Never returns any part of the key.
 */
char const* mask_api_key(char const* api_key);

/**
 * @brief The settings as pseudo JSON, with the key masked, for logging.
 *
 * The result is one static buffer, which the next call overwrites. Strings aren't escaped: none of them can hold a quote,
 * as the API key is masked and the rest are fixed names.
 */
char const* dump_settings_to_string(Settings const* settings);

#endif  // YAWW_SETTINGS_H_
