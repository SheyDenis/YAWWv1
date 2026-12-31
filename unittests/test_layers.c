/**
 * @file test_layers.c
 * @author SheyDenis@users.noreply.github.com
 * @brief Tests of the elements in src/c/ui/.
 * @date 12026-12-31
 *
 */

#include "keys.h"
#include "settings.h"
#include "ui/calendar-layer.h"
#include "ui/date-layer.h"
#include "ui/time-layer.h"
#include "ui/title-bar-layer.h"
#include "ui/weather-layer.h"
#include "utils/attributes.h"
#include "weather.h"

#include <pebble.h>

#include <cmocka.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stdlib.h>

/// @brief 2026-09-30 13:05 UTC, a Wednesday whose week and the next one cross into October.
#define NOW ((time_t)1790773500)

void app_log(uint8_t log_level, char const* src_filename, int src_line_number, char const* fmt, ...) {
  MAYBE_UNUSED(log_level);
  MAYBE_UNUSED(src_filename);
  MAYBE_UNUSED(src_line_number);
  MAYBE_UNUSED(fmt);
}

/// @brief The `index`th child of the element's root layer.
static TextLayer const* child(struct UiLayer const* element, size_t index) {
  return (TextLayer const*)(void const*)element->get_layer()->children[index];
}

/// @brief Test setup: the fakes' defaults.
static int reset(void** state) {
  MAYBE_UNUSED(state);
  fake_reset();
  return 0;
}

/// @brief The connection state is shown inverted while disconnected, and the longest battery text fits.
static void test_title_bar(void** state) {
  MAYBE_UNUSED(state);
  g_title_bar_layer.create(GRect(0, 0, 144, 15));
  TextLayer const* bluetooth = child(&g_title_bar_layer, 0);
  TextLayer const* battery = child(&g_title_bar_layer, 1);
  assert_int_equal(battery->layer.frame.origin.x, 100);
  title_bar_layer_update_bluetooth(false);
  assert_string_equal(bluetooth->text, "NO-BT");
  assert_int_equal(bluetooth->background.argb, GColorWhite.argb);
  title_bar_layer_update_bluetooth(true);
  assert_string_equal(bluetooth->text, "BT");
  assert_int_equal(bluetooth->color.argb, GColorWhite.argb);
  title_bar_layer_update_battery((BatteryChargeState){.charge_percent = 100, .is_charging = true});
  assert_string_equal(battery->text, "+100%");
  title_bar_layer_update_battery((BatteryChargeState){.charge_percent = 5});
  assert_string_equal(battery->text, "5%");
  g_title_bar_layer.destroy();
}

/// @brief The time follows the watch's clock style.
static void test_time(void** state) {
  MAYBE_UNUSED(state);
  g_time_layer.create(GRect(0, 15, 100, 30));
  TextLayer const* text = (TextLayer const*)(void const*)g_time_layer.get_layer();
  time_layer_update(NOW);
  assert_string_equal(text->text, "13:05");
  fake_24h_style = false;
  time_layer_update(NOW);
  assert_string_equal(text->text, "01:05");
  g_time_layer.destroy();
}

/// @brief The longest date fits, above its underscore.
static void test_date(void** state) {
  MAYBE_UNUSED(state);
  g_date_layer.create(GRect(0, 45, 110, 20));
  Layer const* root = g_date_layer.get_layer();
  date_layer_update(NOW);
  assert_int_equal(root->child_count, 2);
  assert_string_equal(((TextLayer const*)(void const*)root->children[0])->text, "Wednesday Sep 30.");
  assert_int_equal(root->children[1]->frame.origin.y, 18);
  g_date_layer.destroy();
}

/// @brief Sends a number as the phone would.
static void set_number(uint32_t key, int32_t number) {
  Tuple tuple = {.key = key};
  tuple.value->int32 = number;
  weather_set_field(&tuple);
}

/// @brief The longest weather texts fit, and negative temperatures use the thinner font.
static void test_weather(void** state) {
  MAYBE_UNUSED(state);
  g_weather_layer.create(GRect(0, 15, 144, 105));
  TextLayer const* sun_times = child(&g_weather_layer, 0);
  TextLayer const* updated = child(&g_weather_layer, 1);
  TextLayer const* temperature = child(&g_weather_layer, 2);
  TextLayer const* high_low = child(&g_weather_layer, 3);
  TextLayer const* wind = child(&g_weather_layer, 4);
  TextLayer const* condition = child(&g_weather_layer, 5);
  set_number(KEY_SUNRISE, (int32_t)NOW);
  set_number(KEY_SUNSET, (int32_t)NOW + 3600);
  set_number(KEY_TEMPERATURE, -100);
  set_number(KEY_MAX, -100);
  set_number(KEY_MIN, -100);
  set_number(KEY_WIND, 1000);
  set_number(KEY_HUMIDITY, 100);
  set_number(KEY_CLOUDS, 100);
  Tuple tuple = {.key = KEY_CONDITION};
  tuple.value->cstring = "Thunderstorm";
  weather_set_field(&tuple);
  weather_mark_updated(NOW);
  g_settings.wind_unit = WIND_UNIT_KILOMETERS_PER_HOUR;

  weather_layer_update();

  g_settings.wind_unit = WIND_UNIT_METERS_PER_SECOND;
  assert_string_equal(sun_times->text, "R:13:05\nS:14:05");
  assert_string_equal(updated->text, "13:05");
  assert_string_equal(temperature->text, "-100°");
  assert_string_equal(temperature->font, FONT_KEY_GOTHIC_28);
  assert_string_equal(high_low->text, "max:-100°\nmin:-100°");
  assert_string_equal(wind->text, "1000km/h\nh:100%\nc:100%");
  assert_string_equal(condition->text, "Thunderstorm.");

  set_number(KEY_TEMPERATURE, 0);
  weather_layer_update();
  assert_string_equal(temperature->font, FONT_KEY_GOTHIC_28_BOLD);
  weather_layer_set_highlighted(true);
  assert_int_equal(updated->background.argb, GColorWhite.argb);
  g_weather_layer.destroy();
}

/// @brief Two weeks across a month boundary, with today highlighted.
static void test_calendar(void** state) {
  MAYBE_UNUSED(state);
  g_calendar_layer.create(GRect(0, 121, 144, 47));
  Layer const* root = g_calendar_layer.get_layer();
  calendar_layer_update(NOW);
  char const* const expected[] = {"Su\n27\n04", "Mo\n28\n05", "Tu\n29\n06", "We\n30\n07", "Th\n01\n08", "Fr\n02\n09", "Sa\n03\n10"};
  assert_int_equal(root->child_count, 7);
  for (size_t i = 0; i < root->child_count; ++i) {
    TextLayer const* day = (TextLayer const*)(void const*)root->children[i];
    assert_string_equal(day->text, expected[i]);
    assert_int_equal(day->background.argb, i == 3 ? GColorBlack.argb : GColorClear.argb);
  }
  g_calendar_layer.destroy();
}

/// @brief Runs the tests.
int main(void) {
  setenv("TZ", "UTC", 1);
  struct CMUnitTest const tests[] = {
      cmocka_unit_test_setup(test_title_bar, reset),
      cmocka_unit_test_setup(test_time, reset),
      cmocka_unit_test_setup(test_date, reset),
      cmocka_unit_test_setup(test_weather, reset),
      cmocka_unit_test_setup(test_calendar, reset),
  };
  int const failed = cmocka_run_group_tests(tests, NULL, NULL);
  // Every element destroys all the layers it created.
  return failed != 0 || fake_live_layers != 0;
}
