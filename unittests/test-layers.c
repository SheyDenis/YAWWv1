/**
 * @file test-layers.c
 * @author SheyDenis@users.noreply.github.com
 * @brief Tests of the elements in src/c/ui/.
 * @date 12026-12-31
 *
 */

#include "keys.h"
#include "settings.h"
#include "ui/date-layer.h"
#include "ui/time-layer.h"
#include "ui/title-bar-layer.h"
#include "ui/ui-layer.h"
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

/// @brief Ignores the SDK's logging.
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
  g_title_bar_layer.create(GRect(0, 0, PBL_DISPLAY_WIDTH, SCALE_Y(15)));
  TextLayer const* bluetooth = child(&g_title_bar_layer, 0);
  TextLayer const* battery = child(&g_title_bar_layer, 1);
  assert_int_equal(battery->layer.frame.origin.x + battery->layer.frame.size.w, PBL_DISPLAY_WIDTH);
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
  g_time_layer.create(GRect(0, SCALE_Y(15), SCALE_X(100), SCALE_Y(30)));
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
  g_date_layer.create(GRect(0, SCALE_Y(45), SCALE_X(110), SCALE_Y(20)));
  Layer const* root = g_date_layer.get_layer();
  date_layer_update(NOW);
  assert_int_equal(root->child_count, 2);
  assert_string_equal(((TextLayer const*)(void const*)root->children[0])->text, "Wednesday Sep 30.");
  assert_int_equal(root->children[1]->frame.origin.y, SCALE_Y(18));
  g_date_layer.destroy();
}

/// @brief Sends a number as the phone would.
static void set_number(uint32_t key, int32_t number) {
  uint8_t buffer[32];
  DictionaryIterator message;
  dict_write_begin(&message, buffer, sizeof(buffer));
  dict_write_int32(&message, key, number);
  dict_write_end(&message);
  weather_set_field(dict_read_first(&message));
}

/// @brief The longest weather texts fit, the columns do not overlap, and the temperature keeps its font.
static void test_weather(void** state) {
  MAYBE_UNUSED(state);
  g_weather_layer.create(GRect(0, SCALE_Y(15), PBL_DISPLAY_WIDTH, SCALE_Y(105)));
  TextLayer const* sun_times = child(&g_weather_layer, 0);
  TextLayer const* updated = child(&g_weather_layer, 1);
  TextLayer const* temperature = child(&g_weather_layer, 2);
  TextLayer const* high_low = child(&g_weather_layer, 3);
  TextLayer const* wind = child(&g_weather_layer, 4);
  TextLayer const* condition = child(&g_weather_layer, 5);
  Layer const* root = g_weather_layer.get_layer();
  Layer* icons = root->children[6];
  assert_true(temperature->layer.frame.origin.x + temperature->layer.frame.size.w <= icons->frame.origin.x);
  assert_true(icons->frame.origin.x + icons->frame.size.w < high_low->layer.frame.origin.x);
  assert_true(high_low->layer.frame.origin.x + high_low->layer.frame.size.w <= wind->layer.frame.origin.x);
  icons->update_proc(icons, NULL);
  assert_true(fake_filled_rects > 0);
  for (size_t i = 0; i < root->child_count; ++i) {
    GRect const part = root->children[i]->frame;
    assert_true(part.origin.x + part.size.w <= root->frame.size.w);
    assert_true(part.origin.y + part.size.h <= root->frame.size.h);
  }
  set_number(KEY_SUNRISE, (int32_t)NOW);
  set_number(KEY_SUNSET, (int32_t)NOW + 3600);
  set_number(KEY_TEMPERATURE, -100);
  set_number(KEY_MAX, -100);
  set_number(KEY_MIN, -100);
  set_number(KEY_WIND, 1000);
  set_number(KEY_HUMIDITY, 100);
  set_number(KEY_CLOUDS, 100);
  uint8_t buffer[32];
  DictionaryIterator message;
  dict_write_begin(&message, buffer, sizeof(buffer));
  dict_write_cstring(&message, KEY_CONDITION, "Thunderstorm");
  dict_write_end(&message);
  weather_set_field(dict_read_first(&message));
  g_settings.wind_unit = WIND_UNIT_KILOMETERS_PER_HOUR;
  weather_mark_updated(NOW);
  // Keeps the unit it was received in.
  g_settings.wind_unit = WIND_UNIT_METERS_PER_SECOND;

  weather_layer_update();
  assert_string_equal(condition->text, "No API key.");
  g_settings.api_key[0] = 'k';
  weather_layer_update();

  assert_string_equal(sun_times->text, "R:13:05\nS:14:05");
  assert_string_equal(updated->text, "13:05");
  assert_string_equal(temperature->text, "-100°");
  assert_string_equal((char const*)(void const*)temperature->font, FONT_TEMPERATURE);
  assert_string_equal(high_low->text, "-100°\n-100°");
  assert_string_equal(wind->text, "1000km/h\nh:100%\nc:100%");
  assert_string_equal(condition->text, "Thunderstorm.");

  set_number(KEY_TEMPERATURE, 0);
  weather_layer_update();
  assert_string_equal((char const*)(void const*)temperature->font, FONT_TEMPERATURE);
  set_number(KEY_TEMPERATURE, -200);
  weather_layer_update();
  assert_string_equal((char const*)(void const*)temperature->font, FONT_TEMPERATURE);
  while (weather_can_retry()) {
    weather_add_failure();
  }
  weather_layer_update();
  assert_int_equal(updated->background.argb, GColorWhite.argb);
  weather_mark_pending();  // Still old: stays highlighted.
  weather_layer_update();
  assert_int_equal(updated->background.argb, GColorWhite.argb);
  weather_mark_updated(NOW);
  weather_layer_update();
  assert_int_equal(updated->background.argb, GColorClear.argb);
  g_settings.api_key[0] = '\0';
  g_weather_layer.destroy();
}

/// @brief Runs the tests.
int main(void) {
  setenv("TZ", "UTC", 1);
  struct CMUnitTest const tests[] = {
      cmocka_unit_test_setup(test_title_bar, reset),
      cmocka_unit_test_setup(test_time, reset),
      cmocka_unit_test_setup(test_date, reset),
      cmocka_unit_test_setup(test_weather, reset),
  };
  int const failed = cmocka_run_group_tests(tests, NULL, NULL);
  // Every element destroys all the layers it created.
  return failed != 0 || fake_live_layers != 0;
}
