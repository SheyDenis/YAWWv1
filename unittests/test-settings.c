/**
 * @file test-settings.c
 * @author SheyDenis@users.noreply.github.com
 * @brief Tests of settings.h and settings.c.
 * @date 12026-12-26
 *
 */

#include "settings.h"
#include "utils/attributes.h"

#include <cmocka.h>
#include <limits.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <string.h>

/// @brief The settings start at their defaults.
static void test_defaults(void** state) {
  MAYBE_UNUSED(state);
  assert_string_equal(g_settings.api_key, "YOURKEYHERE");
  assert_string_equal(
      dump_settings_to_string(&g_settings),
      "{\"api_key\": \"****\", \"temperature_unit\": \"C\", \"wind_unit\": \"METERS_PER_SECOND\", "
      "\"first_day_of_week\": \"SUNDAY\", \"vibrate_on_connect\": true, \"vibrate_on_disconnect\": true, "
      "\"vibrate_on_error\": false, \"light_on_start\": true, "
      "\"highlight_old_weather\": true, \"weather_max_retries\": 10, \"vibrate_chime_interval\": 0, \"weather_update_interval\": 30}");
}

/// @brief Every day has its name.
static void test_first_day_of_week(void** state) {
  MAYBE_UNUSED(state);
  assert_string_equal(first_day_of_week_to_string(FIRST_DAY_OF_WEEK_SUNDAY), "SUNDAY");
  assert_string_equal(first_day_of_week_to_string(FIRST_DAY_OF_WEEK_MONDAY), "MONDAY");
  assert_string_equal(first_day_of_week_to_string((enum FirstDayOfWeek)42), "SUNDAY");
}

/// @brief The key is never shown.
static void test_mask_api_key(void** state) {
  MAYBE_UNUSED(state);
  assert_string_equal(mask_api_key("not-a-real-key"), "****");
  assert_string_equal(mask_api_key(""), "");
  assert_string_equal(mask_api_key(NULL), "");
}

/// @brief The longest value of every field fits the dump's buffer.
static void test_dump_longest(void** state) {
  MAYBE_UNUSED(state);
  Settings const settings = {
      .api_key = "not-a-real-key",
      .temperature_unit = TEMPERATURE_UNIT_FAHRENHEIT,
      .wind_unit = WIND_UNIT_KILOMETERS_PER_HOUR,
      .first_day_of_week = FIRST_DAY_OF_WEEK_MONDAY,
      .weather_max_retries = INT_MIN,
      .vibrate_chime_interval = INT_MIN,
      .weather_update_interval = INT_MIN,
  };
  char const* dump = dump_settings_to_string(&settings);
  assert_null(strstr(dump, settings.api_key));
  assert_non_null(strstr(dump, "\"weather_update_interval\": -2147483648}"));
}

/// @brief Runs the tests.
int main(void) {
  struct CMUnitTest const tests[] = {
      cmocka_unit_test(test_defaults),
      cmocka_unit_test(test_first_day_of_week),
      cmocka_unit_test(test_mask_api_key),
      cmocka_unit_test(test_dump_longest),
  };
  return cmocka_run_group_tests(tests, NULL, NULL);
}
