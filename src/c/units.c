/**
 * @file units.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The unit names of units.h.
 * @date 12026-12-26
 *
 */

#include "units.h"

char const* temperature_unit_to_string(enum TemperatureUnit unit) {
  switch (unit) {
    case TEMPERATURE_UNIT_CELSIUS:
      return "C";
    case TEMPERATURE_UNIT_FAHRENHEIT:
      return "F";
  }
  return "C";
}

char const* temperature_unit_to_display(enum TemperatureUnit unit) {
  switch (unit) {
    case TEMPERATURE_UNIT_CELSIUS:
    case TEMPERATURE_UNIT_FAHRENHEIT:
      return "°";
  }
  return "°";
}

char const* wind_unit_to_string(enum WindUnit unit) {
  switch (unit) {
    case WIND_UNIT_METERS_PER_SECOND:
      return "METERS_PER_SECOND";
    case WIND_UNIT_KILOMETERS_PER_HOUR:
      return "KILOMETERS_PER_HOUR";
    case WIND_UNIT_FEET_PER_SECOND:
      return "FEET_PER_SECOND";
    case WIND_UNIT_MILES_PER_HOUR:
      return "MILES_PER_HOUR";
  }
  return "METERS_PER_SECOND";
}

char const* wind_unit_to_display(enum WindUnit unit) {
  switch (unit) {
    case WIND_UNIT_METERS_PER_SECOND:
      return "m/s";
    case WIND_UNIT_KILOMETERS_PER_HOUR:
      return "km/h";
    case WIND_UNIT_FEET_PER_SECOND:
      return "ft/s";
    case WIND_UNIT_MILES_PER_HOUR:
      return "mph";
  }
  return "m/s";
}
