/**
 * @file main-window.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The window of main-window.h: which element goes where.
 * @date 12026-12-31
 *
 */

#include "ui/main-window.h"

#include "ui/calendar-layer.h"
#include "ui/date-layer.h"
#include "ui/time-layer.h"
#include "ui/title-bar-layer.h"
#include "ui/weather-layer.h"
#include "utils/attributes.h"

#include <pebble.h>

/// @brief An element and its place in the window.
struct Element {
  struct UiLayer const* layer;  ///< @brief The element.
  GRect frame;                  ///< @brief Where it goes.
};

/// @brief Top of the calendar. Lower on large displays, where its three lines need less than the scaled height.
#define CALENDAR_Y BY_SIZE(SCALE_Y(121), 170)

/// @brief The window's elements, in drawing order.
static struct Element const ELEMENTS[] = {
    {&g_title_bar_layer, {{0, 0}, {PBL_DISPLAY_WIDTH, SCALE_Y(15)}}},
    {&g_time_layer, {{0, SCALE_Y(15)}, {SCALE_X(100), BY_SIZE(SCALE_Y(30), 46)}}},
    {&g_date_layer, {{0, BY_SIZE(SCALE_Y(45), 66)}, {SCALE_X(110), SCALE_Y(20)}}},
    {&g_weather_layer, {{0, SCALE_Y(15)}, {PBL_DISPLAY_WIDTH, SCALE_Y(105)}}},
    // Down to the bottom edge, which rounding could miss.
    {&g_calendar_layer, {{0, CALENDAR_Y}, {PBL_DISPLAY_WIDTH, PBL_DISPLAY_HEIGHT - CALENDAR_Y}}},
};

/// @brief The number of ELEMENTS.
#define ELEMENT_COUNT (sizeof(ELEMENTS) / sizeof(ELEMENTS[0]))

/// @brief Main window.
static Window* s_main_window;

/// @brief Creates the elements.
static void load(Window* window) {
  for (size_t i = 0; i < ELEMENT_COUNT; ++i) {
    ELEMENTS[i].layer->create(ELEMENTS[i].frame);
    layer_add_child(window_get_root_layer(window), ELEMENTS[i].layer->get_layer());
  }
}

/// @brief Destroys the elements.
static void unload(Window* window) {
  MAYBE_UNUSED(window);
  for (size_t i = ELEMENT_COUNT; i > 0; --i) {
    ELEMENTS[i - 1].layer->destroy();
  }
}

void main_window_create(void) {
  s_main_window = window_create();
  window_set_background_color(s_main_window, GColorBlack);
  // Set handlers to manage the elements inside the Window
  window_set_window_handlers(s_main_window, (WindowHandlers){.load = load, .unload = unload});
  // Show the Window on the watch, with animated=false
  window_stack_push(s_main_window, false);
}

void main_window_destroy(void) {
  window_destroy(s_main_window);
}
