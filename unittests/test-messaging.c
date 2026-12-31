/**
 * @file test-messaging.c
 * @author SheyDenis@users.noreply.github.com
 * @brief Tests of messaging.h and messaging.c.
 * @date 12026-12-31
 *
 */

#include "keys.h"
#include "messaging.h"
#include "settings.h"
#include "ui/calendar-layer.h"
#include "ui/ui-layer.h"
#include "ui/weather-layer.h"
#include "utils/attributes.h"
#include "utils/pebble-strings.h"
#include "weather.h"

#include <pebble.h>

#include <cmocka.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

/// @brief Fails the test if the API key is logged.
void app_log(uint8_t log_level, char const* src_filename, int src_line_number, char const* fmt, ...) {
  MAYBE_UNUSED(log_level);
  MAYBE_UNUSED(src_filename);
  MAYBE_UNUSED(src_line_number);
  char message[256];
  va_list args;
  va_start(args, fmt);
  vsnprintf(message, sizeof(message), fmt, args);
  va_end(args);
  if (settings_has_api_key()) {
    assert_null(strstr(message, g_settings.api_key));
  }
}

/// @brief Test setup: the fakes' defaults, and weather that was just updated.
static int reset(void** state) {
  MAYBE_UNUSED(state);
  fake_reset();
  snprintf(g_settings.api_key, sizeof(g_settings.api_key), "%s", "not-a-real-key");
  weather_mark_updated(0);
  return 0;
}

/// @brief Starts a message as the phone would send it. Only one at a time: they share their storage.
static void begin_message(DictionaryIterator* message) {
  static uint8_t buffer[64];  // Fits the settings the tests send.
  dict_write_begin(message, buffer, sizeof(buffer));
}

/// @brief A request carries the settings the phone needs.
static void test_request(void** state) {
  MAYBE_UNUSED(state);
  messaging_request_weather();

  assert_int_equal(fake_sends, 1);

  struct {
    uint32_t key;      ///< @brief The message key.
    char const* text;  ///< @brief Its value.
  } const expected[] = {{.key = KEY_API_KEY, .text = g_settings.api_key},
                        {.key = KEY_TEMPERATURE_UNIT, .text = "C"},
                        {.key = KEY_WIND_UNIT, .text = "METERS_PER_SECOND"},
                        {.key = KEY_LOG_LEVEL, .text = "INFO"}};

  Tuple const* tuple = dict_read_first(&fake_outbox);
  for (size_t i = 0; i < sizeof(expected) / sizeof(expected[0]); ++i) {
    assert_non_null(tuple);
    assert_int_equal(tuple->key, expected[i].key);
    assert_int_equal(tuple->type, TUPLE_CSTRING);
    assert_string_equal(tuple->value->cstring, expected[i].text);
    tuple = dict_read_next(&fake_outbox);
  }
  assert_null(tuple);
}

/// @brief Nothing is sent while the outbox can't be used.
static void test_request_busy(void** state) {
  MAYBE_UNUSED(state);
  fake_outbox_result = APP_MSG_BUSY;
  messaging_request_weather();
  assert_int_equal(fake_sends, 0);
}

/// @brief Received weather is stored, saved and clears the failures, despite an unknown key among it.
static void test_receive_weather(void** state) {
  MAYBE_UNUSED(state);
  weather_mark_pending();
  DictionaryIterator message;
  begin_message(&message);
  dict_write_int32(&message, KEY_TEMPERATURE, 21);
  dict_write_int32(&message, 1234, 1);
  dict_write_int32(&message, KEY_HUMIDITY, 40);
  dict_write_end(&message);

  fake_inbox_received(&message, NULL);

  assert_int_equal(weather_data()->temperature, 21);
  assert_int_equal(weather_data()->humidity, 40);
  assert_false(weather_has_failed());
  assert_true(persist_exists(KEY_DATA));
}

/// @brief An empty message changes nothing.
static void test_receive_empty(void** state) {
  MAYBE_UNUSED(state);
  DictionaryIterator message;
  begin_message(&message);
  dict_write_end(&message);
  fake_inbox_received(&message, NULL);
  assert_false(persist_exists(KEY_DATA));
  assert_int_equal(fake_sends, 0);
}

/// @brief The phone's timeout is retried at once, until there were too many failures.
static void test_timeout_retries(void** state) {
  MAYBE_UNUSED(state);
  DictionaryIterator message;
  begin_message(&message);
  dict_write_int32(&message, KEY_TIMEOUT, 0);
  dict_write_end(&message);
  for (int i = 1; i <= 10; ++i) {
    fake_inbox_received(&message, NULL);
    assert_int_equal(fake_sends, i);
  }
  fake_inbox_received(&message, NULL);
  assert_int_equal(fake_sends, 10);
}

/// @brief Dropped and unsent messages are retried too, and a sent one isn't.
static void test_message_failures(void** state) {
  MAYBE_UNUSED(state);
  fake_outbox_sent(&fake_outbox, NULL);
  assert_int_equal(fake_sends, 0);
  assert_false(weather_has_failed());
  fake_inbox_dropped(APP_MSG_BUFFER_OVERFLOW, NULL);
  assert_int_equal(fake_sends, 1);
  fake_outbox_failed(&fake_outbox, APP_MSG_SEND_TIMEOUT, NULL);
  assert_int_equal(fake_sends, 2);
  assert_int_equal(weather_data()->failed_count, 2);
}

/// @brief Using up the retries vibrates once, if set to.
static void test_vibrates_on_error(void** state) {
  MAYBE_UNUSED(state);
  g_settings.vibrate_on_error = true;
  for (int i = 0; i < g_settings.weather_max_retries + 2; ++i) {
    messaging_weather_failed();
  }
  g_settings.vibrate_on_error = false;
  assert_int_equal(fake_long_pulses, 1);
}

/// @brief Nothing is retried while disconnected.
static void test_no_retry_disconnected(void** state) {
  MAYBE_UNUSED(state);
  fake_connected = false;
  messaging_weather_failed();
  assert_int_equal(fake_sends, 0);
  assert_true(weather_has_failed());
}

/// @brief New settings are stored, saved and used in a request, without counting as received weather.
static void test_receive_settings(void** state) {
  MAYBE_UNUSED(state);
  DictionaryIterator message;
  begin_message(&message);
  dict_write_cstring(&message, KEY_API_KEY, "new-mock-key");
  dict_write_int32(&message, KEY_WIND_UNIT, WIND_UNIT_MILES_PER_HOUR);
  dict_write_end(&message);

  fake_inbox_received(&message, NULL);

  assert_string_equal(g_settings.api_key, "new-mock-key");
  assert_int_equal(g_settings.wind_unit, WIND_UNIT_MILES_PER_HOUR);
  assert_true(persist_exists(KEY_SETTINGS));
  assert_false(persist_exists(KEY_DATA));
  assert_true(weather_has_failed());
  assert_int_equal(fake_sends, 1);
  g_settings.wind_unit = WIND_UNIT_METERS_PER_SECOND;
}

/// @brief Without an API key nothing is requested, and no failure is counted.
static void test_no_api_key(void** state) {
  MAYBE_UNUSED(state);
  g_settings.api_key[0] = '\0';
  messaging_request_weather();
  messaging_weather_failed();
  assert_int_equal(fake_sends, 0);
  assert_false(weather_has_failed());
}

/// @brief A value outside the SDK's enums has no name.
static void test_unknown_names(void** state) {
  MAYBE_UNUSED(state);
  assert_string_equal(app_message_result_to_string(APP_MSG_BUSY), "APP_MSG_BUSY");
  assert_string_equal(app_message_result_to_string((AppMessageResult)3), "UNKNOWN");
  assert_string_equal(tuple_type_to_string(TUPLE_INT), "TUPLE_INT");
  assert_string_equal(tuple_type_to_string((TupleType)42), "UNKNOWN");
}

/// @brief Runs the tests.
int main(void) {
  setenv("TZ", "UTC", 1);
  messaging_open();
  g_weather_layer.create(GRect(0, SCALE_Y(15), PBL_DISPLAY_WIDTH, SCALE_Y(105)));
  g_calendar_layer.create(GRect(0, SCALE_Y(121), PBL_DISPLAY_WIDTH, PBL_DISPLAY_HEIGHT - SCALE_Y(121)));
  struct CMUnitTest const tests[] = {
      cmocka_unit_test_setup(test_unknown_names, reset),
      cmocka_unit_test_setup(test_request, reset),
      cmocka_unit_test_setup(test_request_busy, reset),
      cmocka_unit_test_setup(test_receive_weather, reset),
      cmocka_unit_test_setup(test_receive_empty, reset),
      cmocka_unit_test_setup(test_receive_settings, reset),
      cmocka_unit_test_setup(test_no_api_key, reset),
      cmocka_unit_test_setup(test_timeout_retries, reset),
      cmocka_unit_test_setup(test_message_failures, reset),
      cmocka_unit_test_setup(test_vibrates_on_error, reset),
      cmocka_unit_test_setup(test_no_retry_disconnected, reset),
  };
  int const failed = cmocka_run_group_tests(tests, NULL, NULL);
  g_calendar_layer.destroy();
  g_weather_layer.destroy();
  return failed;
}
