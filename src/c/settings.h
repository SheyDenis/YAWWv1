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

enum FirstDayOfWeek {
  FIRST_DAY_OF_WEEK_SUNDAY,
  FIRST_DAY_OF_WEEK_MONDAY,
};

typedef struct Settings {
  /** The OpenWeatherMap API key. Mask it with mask_api_key() before logging it. */
  char const* api_key;
  enum TemperatureUnit temperature_unit;
  enum WindUnit wind_unit;
  /** The calendar's first day. */
  enum FirstDayOfWeek first_day_of_week;
  bool vibrate_on_connect;
  bool vibrate_on_disconnect;
  /** Vibrate when fetching the weather fails. */
  bool vibrate_on_error;
  /** Vibrate every this many minutes, 0 to never. */
  int vibrate_chime_interval;
  /** How often to update the weather, in minutes. */
  int weather_update_interval;
} Settings;

/** The global settings, starting at the defaults of constants.h. */
extern Settings g_settings;

/** The day's name, e.g. "SUNDAY", for logging. */
char const* first_day_of_week_to_string(enum FirstDayOfWeek day);

/** What to log instead of `api_key`: "****", or "" if there is no key, so that a missing one shows. */
char const* mask_api_key(char const* api_key);

/** The settings as pseudo JSON, with the key masked, for logging. Valid until the next call. */
char const* dump_settings_to_string(Settings const* settings);

#endif  // YAWW_SETTINGS_H_
