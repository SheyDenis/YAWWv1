/**
 * @file test-units.c
 * @author SheyDenis@users.noreply.github.com
 * @brief Tests of units.h and units.c.
 * @date 12026-12-26
 *
 */

#include "constants.h"
#include "units.h"
#include "utils/attributes.h"

#include <cmocka.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>

/// @brief The default units.
static void test_defaults(void** state) {
  MAYBE_UNUSED(state);
  assert_int_equal(DEFAULT_TEMPERATURE_UNIT, TEMPERATURE_UNIT_CELSIUS);
  assert_int_equal(DEFAULT_WIND_UNIT, WIND_UNIT_METERS_PER_SECOND);
}

/// @brief The temperature unit texts.
static void test_temperature_unit(void** state) {
  MAYBE_UNUSED(state);
  assert_string_equal(temperature_unit_to_string(TEMPERATURE_UNIT_CELSIUS), "C");
  assert_string_equal(temperature_unit_to_string(TEMPERATURE_UNIT_FAHRENHEIT), "F");
  assert_string_equal(temperature_unit_to_string((enum TemperatureUnit)42), "C");
  assert_string_equal(temperature_unit_to_display(TEMPERATURE_UNIT_CELSIUS), "°");
  assert_string_equal(temperature_unit_to_display(TEMPERATURE_UNIT_FAHRENHEIT), "°");
  assert_string_equal(temperature_unit_to_display((enum TemperatureUnit)42), "°");
}

/// @brief Temperatures convert both ways, rounded, also below zero.
static void test_temperature_convert(void** state) {
  MAYBE_UNUSED(state);
  enum TemperatureUnit const c = TEMPERATURE_UNIT_CELSIUS;
  enum TemperatureUnit const f = TEMPERATURE_UNIT_FAHRENHEIT;
  assert_int_equal(temperature_convert(21, c, c), 21);
  assert_int_equal(temperature_convert(11, c, f), 52);
  assert_int_equal(temperature_convert(-23, c, f), -9);
  assert_int_equal(temperature_convert(51, f, c), 11);
  assert_int_equal(temperature_convert(-9, f, c), -23);
}

/// @brief The wind unit texts.
static void test_wind_unit(void** state) {
  MAYBE_UNUSED(state);
  assert_string_equal(wind_unit_to_string(WIND_UNIT_METERS_PER_SECOND), "METERS_PER_SECOND");
  assert_string_equal(wind_unit_to_string(WIND_UNIT_KILOMETERS_PER_HOUR), "KILOMETERS_PER_HOUR");
  assert_string_equal(wind_unit_to_string(WIND_UNIT_FEET_PER_SECOND), "FEET_PER_SECOND");
  assert_string_equal(wind_unit_to_string(WIND_UNIT_MILES_PER_HOUR), "MILES_PER_HOUR");
  assert_string_equal(wind_unit_to_string((enum WindUnit)42), "METERS_PER_SECOND");
  assert_string_equal(wind_unit_to_display(WIND_UNIT_METERS_PER_SECOND), "m/s");
  assert_string_equal(wind_unit_to_display(WIND_UNIT_KILOMETERS_PER_HOUR), "km/h");
  assert_string_equal(wind_unit_to_display(WIND_UNIT_FEET_PER_SECOND), "ft/s");
  assert_string_equal(wind_unit_to_display(WIND_UNIT_MILES_PER_HOUR), "mph");
  assert_string_equal(wind_unit_to_display((enum WindUnit)42), "m/s");
}

/// @brief Runs the tests.
int main(void) {
  struct CMUnitTest const tests[] = {
      cmocka_unit_test(test_defaults),
      cmocka_unit_test(test_temperature_unit),
      cmocka_unit_test(test_temperature_convert),
      cmocka_unit_test(test_wind_unit),
  };
  return cmocka_run_group_tests(tests, NULL, NULL);
}
