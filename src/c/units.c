/**
 * @file units.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The unit names of units.h.
 * @date 12026-12-26
 *
 */

#include "units.h"

/// @brief The numbers of the temperature conversion.
enum {
  CELSIUS_STEPS = 5,         ///< @brief Degrees Celsius that equal FAHRENHEIT_STEPS degrees Fahrenheit.
  FAHRENHEIT_STEPS = 9,      ///< @brief Degrees Fahrenheit that equal CELSIUS_STEPS degrees Celsius.
  FAHRENHEIT_FREEZING = 32,  ///< @brief Water's freezing point in Fahrenheit.
};

/// @brief `dividend` over the positive `divisor`, rounded to the nearest integer.
static long divide_rounded(long dividend, long divisor) {
  long const half = divisor / 2;
  return (dividend + (dividend < 0 ? -half : half)) / divisor;
}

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

long temperature_convert(long value, enum TemperatureUnit source, enum TemperatureUnit target) {
  if (source == target) {
    return value;
  }
  if (target == TEMPERATURE_UNIT_FAHRENHEIT) {
    return divide_rounded(value * FAHRENHEIT_STEPS, CELSIUS_STEPS) + FAHRENHEIT_FREEZING;
  }
  return divide_rounded((value - FAHRENHEIT_FREEZING) * CELSIUS_STEPS, FAHRENHEIT_STEPS);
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
