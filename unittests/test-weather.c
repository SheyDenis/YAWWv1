/**
 * @file test-weather.c
 * @author SheyDenis@users.noreply.github.com
 * @brief Tests of weather.h and weather.c.
 * @date 12026-12-31
 *
 */

#include "keys.h"
#include "settings.h"
#include "utils/attributes.h"
#include "weather.h"

#include <pebble.h>

#include <cmocka.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

/// @brief Ignores the SDK's logging.
void app_log(uint8_t log_level, char const* src_filename, int src_line_number, char const* fmt, ...) {
  MAYBE_UNUSED(log_level);
  MAYBE_UNUSED(src_filename);
  MAYBE_UNUSED(src_line_number);
  MAYBE_UNUSED(fmt);
}

/// @brief Sends a number as the phone would.
static bool set_number(uint32_t key, int32_t number) {
  uint8_t buffer[32];
  DictionaryIterator message;
  dict_write_begin(&message, buffer, sizeof(buffer));
  dict_write_int32(&message, key, number);
  dict_write_end(&message);
  return weather_set_field(dict_read_first(&message));
}

/// @brief Sends a condition as the phone would.
static bool set_condition(char const* condition) {
  uint8_t buffer[32];
  DictionaryIterator message;
  dict_write_begin(&message, buffer, sizeof(buffer));
  dict_write_cstring(&message, KEY_CONDITION, condition);
  dict_write_end(&message);
  return weather_set_field(dict_read_first(&message));
}

/// @brief Until something is received, the weather has failed and shows the defaults.
static void test_defaults(void** state) {
  MAYBE_UNUSED(state);
  weather_load();
  assert_string_equal(weather_condition(), "Nothing yet");
  assert_string_equal(weather_updated_text(), "Never.");
  assert_true(weather_has_failed());
}

/// @brief Each key sets its field, and other keys are refused.
static void test_set_fields(void** state) {
  MAYBE_UNUSED(state);
  uint32_t const keys[] = {KEY_SUNRISE, KEY_SUNSET, KEY_TEMPERATURE, KEY_MAX, KEY_MIN, KEY_WIND, KEY_HUMIDITY, KEY_CLOUDS};
  for (size_t i = 0; i < sizeof(keys) / sizeof(keys[0]); ++i) {
    assert_true(set_number(keys[i], (int32_t)i - 3));
  }
  struct WeatherData const* weather = weather_data();
  assert_int_equal(weather->sunrise, -3);
  assert_int_equal(weather->sunset, -2);
  assert_int_equal(weather->temperature, -1);
  assert_int_equal(weather->max, 0);
  assert_int_equal(weather->min, 1);
  assert_int_equal(weather->wind, 2);
  assert_int_equal(weather->humidity, 3);
  assert_int_equal(weather->clouds, 4);
  assert_false(set_number(KEY_API_KEY, 1));
  assert_true(set_condition("Thunderstorm"));
  assert_string_equal(weather_condition(), "Thunderstorm");
}

/// @brief Failures limit the retries, and receiving the weather clears them.
static void test_failures_and_staleness(void** state) {
  MAYBE_UNUSED(state);
  time_t const now = 3600;
  weather_mark_updated(now);
  assert_false(weather_has_failed());
  assert_string_equal(weather_updated_text(), "01:00");
  time_t const interval = (time_t)g_settings.weather_update_interval * SECONDS_PER_MINUTE;
  assert_false(weather_is_stale(now + interval - 1));
  assert_true(weather_is_stale(now + interval));

  weather_mark_pending();
  assert_true(weather_is_stale(now));
  for (int i = 1; i < 10; ++i) {
    weather_add_failure();
  }
  assert_true(weather_can_retry());
  weather_add_failure();
  assert_false(weather_can_retry());
}

/// @brief After a failure the weather is due every minute, until the retries are used up.
static void test_due(void** state) {
  MAYBE_UNUSED(state);
  int const off_interval = g_settings.weather_update_interval + 1;
  weather_mark_updated(3600);
  assert_false(weather_is_due(off_interval));
  assert_true(weather_is_due(g_settings.weather_update_interval));
  weather_mark_pending();
  assert_true(weather_is_due(off_interval));
  for (int i = 0; i < g_settings.weather_max_retries; ++i) {
    weather_add_failure();
  }
  assert_false(weather_is_due(off_interval));
  assert_true(weather_is_due(0));
}

/// @brief What was saved is loaded again.
static void test_save_and_load(void** state) {
  MAYBE_UNUSED(state);
  set_number(KEY_TEMPERATURE, 21);
  set_condition("Clouds");
  g_settings.wind_unit = WIND_UNIT_MILES_PER_HOUR;
  g_settings.temperature_unit = TEMPERATURE_UNIT_FAHRENHEIT;
  weather_mark_updated(3600);
  g_settings.temperature_unit = TEMPERATURE_UNIT_CELSIUS;
  g_settings.wind_unit = WIND_UNIT_METERS_PER_SECOND;
  weather_save();

  set_number(KEY_TEMPERATURE, 0);
  set_condition("Rain");
  weather_mark_updated(7200);
  weather_load();

  assert_int_equal(weather_data()->temperature, 21);
  assert_int_equal(weather_data()->updated_time, 3600);
  assert_int_equal(weather_data()->wind_unit, WIND_UNIT_MILES_PER_HOUR);
  assert_int_equal(weather_data()->temperature_unit, TEMPERATURE_UNIT_FAHRENHEIT);
  assert_string_equal(weather_condition(), "Clouds");
  assert_string_equal(weather_updated_text(), "01:00");
}

/// @brief Runs the tests.
int main(void) {
  setenv("TZ", "UTC", 1);
  fake_reset();
  struct CMUnitTest const tests[] = {
      cmocka_unit_test(test_defaults),  // First, before anything sets the weather.
      cmocka_unit_test(test_set_fields),
      cmocka_unit_test(test_failures_and_staleness),
      cmocka_unit_test(test_due),
      cmocka_unit_test(test_save_and_load),
  };
  return cmocka_run_group_tests(tests, NULL, NULL);
}
