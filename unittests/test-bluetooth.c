/**
 * @file test-bluetooth.c
 * @author SheyDenis@users.noreply.github.com
 * @brief Tests of bluetooth.h and bluetooth.c.
 * @date 12026-12-31
 *
 */

#include "bluetooth.h"
#include "messaging.h"
#include "settings.h"
#include "ui/title-bar-layer.h"
#include "ui/ui-layer.h"
#include "utils/attributes.h"
#include "weather.h"

#include <pebble.h>

#include <cmocka.h>
#include <setjmp.h>
#include <stdarg.h>

/// @brief Ignores the SDK's logging.
void app_log(uint8_t log_level, char const* src_filename, int src_line_number, char const* fmt, ...) {
  MAYBE_UNUSED(log_level);
  MAYBE_UNUSED(src_filename);
  MAYBE_UNUSED(src_line_number);
  MAYBE_UNUSED(fmt);
}

/// @brief bluetooth.c only calls it from disabled code, which the compiler may still emit.
void messaging_request_weather(void) {
  fail();
}

/// @brief Test setup: connected, with the default settings.
static int reset(void** state) {
  MAYBE_UNUSED(state);
  bluetooth_update(true);
  g_settings.vibrate_on_connect = true;
  g_settings.vibrate_on_disconnect = true;
  fake_reset();
  return 0;
}

/// @brief Vibrates once per change.
static void test_vibrates_on_change(void** state) {
  MAYBE_UNUSED(state);
  bluetooth_update(true);
  assert_int_equal(fake_short_pulses, 0);
  bluetooth_update(false);
  bluetooth_update(false);
  assert_int_equal(fake_double_pulses, 1);
  bluetooth_update(true);
  bluetooth_update(true);
  assert_int_equal(fake_short_pulses, 1);
}

/// @brief The vibrations can be turned off.
static void test_vibrations_off(void** state) {
  MAYBE_UNUSED(state);
  g_settings.vibrate_on_connect = false;
  g_settings.vibrate_on_disconnect = false;
  bluetooth_update(false);
  bluetooth_update(true);
  assert_int_equal(fake_short_pulses, 0);
  assert_int_equal(fake_double_pulses, 0);
}

/// @brief Reconnecting with failed weather counts one more failure.
static void test_reconnect_counts_failure(void** state) {
  MAYBE_UNUSED(state);
  weather_mark_pending();
  for (int i = 1; i < 9; ++i) {
    weather_add_failure();
  }
  bluetooth_update(false);
  bluetooth_update(true);  // The 10th failure, the last that can retry.
  assert_true(weather_can_retry());
  bluetooth_update(false);
  bluetooth_update(true);
  assert_false(weather_can_retry());
}

/// @brief The state survives a restart, so a disconnect isn't reported twice.
static void test_persisted(void** state) {
  MAYBE_UNUSED(state);
  bluetooth_update(false);
  bluetooth_save();
  bluetooth_update(true);
  bluetooth_load();
  fake_connected = false;
  fake_double_pulses = 0;
  assert_false(bluetooth_check());
  assert_int_equal(fake_double_pulses, 0);
}

/// @brief Runs the tests.
int main(void) {
  g_title_bar_layer.create(GRect(0, 0, PBL_DISPLAY_WIDTH, SCALE_Y(15)));
  struct CMUnitTest const tests[] = {
      cmocka_unit_test_setup(test_vibrates_on_change, reset),
      cmocka_unit_test_setup(test_vibrations_off, reset),
      cmocka_unit_test_setup(test_reconnect_counts_failure, reset),
      cmocka_unit_test_setup(test_persisted, reset),
  };
  int const failed = cmocka_run_group_tests(tests, NULL, NULL);
  g_title_bar_layer.destroy();
  return failed;
}
