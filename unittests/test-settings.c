/**
 * @file test-settings.c
 * @author SheyDenis@users.noreply.github.com
 * @brief Tests of settings.h and settings.c.
 * @date 12026-12-26
 *
 */

#include "keys.h"
#include "settings.h"
#include "utils/attributes.h"

#include <pebble.h>

#include <cmocka.h>
#include <limits.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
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
  return settings_set_field(dict_read_first(&message));
}

/// @brief Sends a text as the phone would.
static bool set_text(uint32_t key, char const* text) {
  uint8_t buffer[128];
  DictionaryIterator message;
  dict_write_begin(&message, buffer, sizeof(buffer));
  dict_write_cstring(&message, key, text);
  dict_write_end(&message);
  return settings_set_field(dict_read_first(&message));
}

/// @brief The settings start at their defaults.
static void test_defaults(void** state) {
  MAYBE_UNUSED(state);
  assert_string_equal(g_settings.api_key, "");
  assert_false(settings_has_api_key());
  assert_string_equal(
      dump_settings_to_string(&g_settings),
      "{\"api_key\": \"\", \"temperature_unit\": \"C\", \"wind_unit\": \"METERS_PER_SECOND\", "
      "\"first_day_of_week\": \"SUNDAY\", \"vibrate_on_connect\": true, \"vibrate_on_disconnect\": true, "
      "\"vibrate_on_error\": false, \"light_on_start\": true, "
      "\"highlight_old_weather\": true, \"weather_max_retries\": 10, \"vibrate_chime_interval\": 0, \"weather_update_interval\": 30, "
      "\"log_level\": \"INFO\"}");
}

/// @brief Each key sets its setting, and other keys are refused.
static void test_set_fields(void** state) {
  MAYBE_UNUSED(state);
  Settings const defaults = g_settings;
  assert_true(set_text(KEY_API_KEY, "not-a-real-key"));
  assert_true(set_number(KEY_TEMPERATURE_UNIT, TEMPERATURE_UNIT_FAHRENHEIT));
  assert_true(set_number(KEY_WIND_UNIT, WIND_UNIT_MILES_PER_HOUR));
  assert_true(set_number(KEY_FIRST_DAY_OF_WEEK, FIRST_DAY_OF_WEEK_MONDAY));
  uint32_t const flags[] = {
      KEY_VIBRATE_ON_CONNECT, KEY_VIBRATE_ON_DISCONNECT, KEY_VIBRATE_ON_ERROR, KEY_LIGHT_ON_START, KEY_HIGHLIGHT_OLD_WEATHER};
  for (size_t i = 0; i < sizeof(flags) / sizeof(flags[0]); ++i) {
    assert_true(set_number(flags[i], 0));
  }
  assert_true(set_number(KEY_WEATHER_MAX_RETRIES, 50));
  assert_true(set_number(KEY_VIBRATE_CHIME_INTERVAL, 60));
  assert_true(set_number(KEY_WEATHER_UPDATE_INTERVAL, 0));
  assert_true(set_number(KEY_LOG_LEVEL, LOG_LEVEL_DEBUG));
  assert_int_equal(g_logger.log_level(), LOG_LEVEL_DEBUG);
  assert_false(set_number(KEY_TEMPERATURE, 1));

  assert_true(settings_has_api_key());
  assert_string_equal(
      dump_settings_to_string(&g_settings),
      "{\"api_key\": \"****\", \"temperature_unit\": \"F\", \"wind_unit\": \"MILES_PER_HOUR\", "
      "\"first_day_of_week\": \"MONDAY\", \"vibrate_on_connect\": false, \"vibrate_on_disconnect\": false, "
      "\"vibrate_on_error\": false, \"light_on_start\": false, "
      "\"highlight_old_weather\": false, \"weather_max_retries\": 50, \"vibrate_chime_interval\": 60, \"weather_update_interval\": 0, "
      "\"log_level\": \"DEBUG\"}");
  g_settings = defaults;
  g_logger.set_log_level(defaults.log_level);
}

/// @brief Values out of range or of the wrong type change nothing, and the longest API key fits.
static void test_invalid_values(void** state) {
  MAYBE_UNUSED(state);
  Settings const defaults = g_settings;
  set_number(KEY_TEMPERATURE_UNIT, 2);
  set_number(KEY_WIND_UNIT, -1);
  set_number(KEY_FIRST_DAY_OF_WEEK, 7);
  set_number(KEY_LIGHT_ON_START, 2);
  set_number(KEY_WEATHER_MAX_RETRIES, 51);
  set_number(KEY_VIBRATE_CHIME_INTERVAL, 61);
  set_text(KEY_WEATHER_UPDATE_INTERVAL, "15");
  set_number(KEY_API_KEY, 1);
  set_number(KEY_LOG_LEVEL, 2);  // Between two levels.
  set_number(KEY_LOG_LEVEL, 256);
  char key[API_KEY_SIZE + 1];
  memset(key, 'k', API_KEY_SIZE);
  key[API_KEY_SIZE] = '\0';
  set_text(KEY_API_KEY, key);
  assert_memory_equal(&g_settings, &defaults, sizeof(g_settings));

  key[API_KEY_SIZE - 1] = '\0';
  set_text(KEY_API_KEY, key);
  assert_string_equal(g_settings.api_key, key);
  g_settings = defaults;
}

/// @brief What was saved is loaded again, and bad stored values get their defaults.
static void test_save_and_load(void** state) {
  MAYBE_UNUSED(state);
  fake_reset();
  Settings const defaults = g_settings;
  settings_load();  // Nothing stored yet.
  assert_memory_equal(&g_settings, &defaults, sizeof(g_settings));

  set_text(KEY_API_KEY, "not-a-real-key");
  set_number(KEY_WIND_UNIT, WIND_UNIT_FEET_PER_SECOND);
  set_number(KEY_WEATHER_UPDATE_INTERVAL, 15);
  set_number(KEY_LOG_LEVEL, LOG_LEVEL_ERROR);
  settings_save();
  g_settings = defaults;
  g_logger.set_log_level(defaults.log_level);
  settings_load();
  assert_string_equal(g_settings.api_key, "not-a-real-key");
  assert_int_equal(g_settings.wind_unit, WIND_UNIT_FEET_PER_SECOND);
  assert_int_equal(g_settings.weather_update_interval, 15);
  assert_int_equal(g_logger.log_level(), LOG_LEVEL_ERROR);

  Settings bad = defaults;
  memset(bad.api_key, 'k', sizeof(bad.api_key));
  bad.temperature_unit = (enum TemperatureUnit)9;
  bad.wind_unit = (enum WindUnit)9;
  bad.first_day_of_week = (enum FirstDayOfWeek)9;
  bad.weather_max_retries = -1;
  bad.vibrate_chime_interval = 61;
  bad.weather_update_interval = -1;
  bad.log_level = (enum LogLevel)2;
  persist_write_data(KEY_SETTINGS, &bad, sizeof(bad));
  settings_load();
  assert_int_equal(strlen(g_settings.api_key), API_KEY_SIZE - 1);
  assert_int_equal(g_settings.temperature_unit, defaults.temperature_unit);
  assert_int_equal(g_settings.wind_unit, defaults.wind_unit);
  assert_int_equal(g_settings.first_day_of_week, defaults.first_day_of_week);
  assert_int_equal(g_settings.weather_max_retries, defaults.weather_max_retries);
  assert_int_equal(g_settings.vibrate_chime_interval, defaults.vibrate_chime_interval);
  assert_int_equal(g_settings.weather_update_interval, defaults.weather_update_interval);
  assert_int_equal(g_settings.log_level, defaults.log_level);

  // Stored by a version with fewer settings: the others keep their values.
  g_settings = defaults;
  persist_write_data(KEY_SETTINGS, "old-key", sizeof("old-key"));
  settings_load();
  assert_string_equal(g_settings.api_key, "old-key");
  assert_int_equal(g_settings.weather_update_interval, defaults.weather_update_interval);
  g_settings = defaults;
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
      .log_level = LOG_LEVEL_DEBUG_VERBOSE,
  };
  char const* dump = dump_settings_to_string(&settings);
  assert_null(strstr(dump, settings.api_key));
  assert_non_null(strstr(dump, "\"log_level\": \"DEBUG_VERBOSE\"}"));
}

/// @brief Runs the tests.
int main(void) {
  struct CMUnitTest const tests[] = {
      cmocka_unit_test(test_defaults),
      cmocka_unit_test(test_set_fields),
      cmocka_unit_test(test_invalid_values),
      cmocka_unit_test(test_save_and_load),
      cmocka_unit_test(test_first_day_of_week),
      cmocka_unit_test(test_mask_api_key),
      cmocka_unit_test(test_dump_longest),
  };
  return cmocka_run_group_tests(tests, NULL, NULL);
}
