/**
 * @file test-main-window.c
 * @author SheyDenis@users.noreply.github.com
 * @brief Tests of src/c/ui/main-window.c.
 * @date 12026-12-31
 *
 */

#include "ui/calendar-layer.h"
#include "ui/date-layer.h"
#include "ui/main-window.h"
#include "ui/time-layer.h"
#include "ui/title-bar-layer.h"
#include "ui/ui-layer.h"
#include "ui/weather-layer.h"
#include "utils/attributes.h"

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

/// @brief The elements are added in drawing order, inside a black window, and destroyed with it.
static void test_layer_order(void** state) {
  MAYBE_UNUSED(state);
  struct UiLayer const* const elements[] = {&g_title_bar_layer, &g_time_layer, &g_date_layer, &g_weather_layer, &g_calendar_layer};
  size_t const count = sizeof(elements) / sizeof(elements[0]);

  main_window_create();

  assert_int_equal(fake_window->background.argb, GColorBlack.argb);
  Layer const* root = fake_window->root;
  assert_int_equal(root->child_count, count);
  for (size_t i = 0; i < count; ++i) {
    Layer const* child = root->children[i];
    assert_ptr_equal(child, elements[i]->get_layer());
    assert_true(child->frame.origin.x >= 0 && child->frame.origin.x + child->frame.size.w <= PBL_DISPLAY_WIDTH);
    assert_true(child->frame.origin.y >= 0 && child->frame.origin.y + child->frame.size.h <= PBL_DISPLAY_HEIGHT);
  }
  // The title bar is at the top, the time and date follow it, and the calendar fills the rest below the weather.
  GRect const title = root->children[0]->frame;
  GRect const time = root->children[1]->frame;
  GRect const date = root->children[2]->frame;
  GRect const weather = root->children[3]->frame;
  GRect const calendar = root->children[4]->frame;
  assert_int_equal(title.origin.y, 0);
  assert_int_equal(time.origin.y, title.size.h);
  assert_true(date.origin.y >= time.origin.y + SCALE_Y(30) - 1);  // The time's frame reaches below, for its large font.
  assert_true(weather.origin.y + weather.size.h <= calendar.origin.y + 1);
  assert_int_equal(calendar.origin.y + calendar.size.h, PBL_DISPLAY_HEIGHT);

  main_window_destroy();
  assert_int_equal(fake_live_layers, 0);
}

/// @brief Runs the tests.
int main(void) {
  struct CMUnitTest const tests[] = {
      cmocka_unit_test(test_layer_order),
  };
  return cmocka_run_group_tests(tests, NULL, NULL);
}
