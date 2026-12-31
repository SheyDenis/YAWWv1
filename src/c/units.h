/**
 * @file units.h
 * @author SheyDenis@users.noreply.github.com
 * @brief The temperature and wind units, and their names.
 * @date 12026-12-26
 *
 */

#ifndef YAWW_UNITS_H_
#define YAWW_UNITS_H_

/// @brief The unit temperatures are shown in.
enum TemperatureUnit {
  TEMPERATURE_UNIT_CELSIUS,     ///< @brief Degrees Celsius.
  TEMPERATURE_UNIT_FAHRENHEIT,  ///< @brief Degrees Fahrenheit.
};

/// @brief The unit wind speeds are shown in.
enum WindUnit {
  WIND_UNIT_METERS_PER_SECOND,    ///< @brief m/s.
  WIND_UNIT_KILOMETERS_PER_HOUR,  ///< @brief km/h.
  WIND_UNIT_FEET_PER_SECOND,      ///< @brief ft/s.
  WIND_UNIT_MILES_PER_HOUR,       ///< @brief mph.
};

/// @brief The unit's letter, e.g. "C", for logging.
char const* temperature_unit_to_string(enum TemperatureUnit unit);

/// @brief What the watchface shows after a temperature: the degree sign for both units.
char const* temperature_unit_to_display(enum TemperatureUnit unit);

/// @brief `value`, a temperature in `source`, in `target`, rounded.
long temperature_convert(long value, enum TemperatureUnit source, enum TemperatureUnit target);

/// @brief The unit's name, e.g. "METERS_PER_SECOND", for logging.
char const* wind_unit_to_string(enum WindUnit unit);

/// @brief What the watchface shows after a wind speed, e.g. "m/s", at most 4 characters.
char const* wind_unit_to_display(enum WindUnit unit);

#endif  // YAWW_UNITS_H_
