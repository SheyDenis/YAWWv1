/**
 * @file calendar-layer.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The element of calendar-layer.h.
 * @date 12026-12-31
 *
 */

#include "ui/calendar-layer.h"

#include "settings.h"

#include <stdio.h>

/// @brief Sizes and text positions of this file.
enum {
  DAYS_PER_WEEK = 7,          ///< @brief Days in a week.
  FIRST_DAY_X = 9,            ///< @brief Left edge of the first column.
  DAY_WIDTH = 18,             ///< @brief Width of a column.
  CALENDAR_BUFFER_SIZE = 16,  ///< @brief Fits "Su\\n01\\n08", with room to spare for the compiler's format check.
  NOON_HOUR = 12,             ///< @brief Hour the dates are counted at.
};

/// @brief The weekdays' names, from Sunday as in tm_wday.
static char const* const DAY_NAMES[DAYS_PER_WEEK] = {"Su", "Mo", "Tu", "We", "Th", "Fr", "Sa"};

/// @brief Background of the calendar.
static TextLayer* s_back_layer;
/// @brief A column per weekday.
static TextLayer* s_day_layers[DAYS_PER_WEEK];

/// @brief Implements UiLayer's create.
static void create(GRect frame) {
  s_back_layer = text_layer_create(frame);
  text_layer_set_background_color(s_back_layer, GColorWhite);
  for (int i = 0; i < DAYS_PER_WEEK; ++i) {
    s_day_layers[i] = text_layer_create(GRect((int16_t)(FIRST_DAY_X + (DAY_WIDTH * i)), 0, DAY_WIDTH, frame.size.h));
    text_layer_set_font(s_day_layers[i], fonts_get_system_font(FONT_KEY_GOTHIC_14));
    text_layer_set_text_alignment(s_day_layers[i], GTextAlignmentCenter);
    layer_add_child(text_layer_get_layer(s_back_layer), text_layer_get_layer(s_day_layers[i]));
  }
}

/// @brief Implements UiLayer's destroy.
static void destroy(void) {
  for (int i = DAYS_PER_WEEK - 1; i >= 0; --i) {
    text_layer_destroy(s_day_layers[i]);
  }
  text_layer_destroy(s_back_layer);
}

/// @brief Implements UiLayer's get_layer.
static Layer* get_layer(void) {
  return text_layer_get_layer(s_back_layer);
}

struct UiLayer const g_calendar_layer = {.create = create, .destroy = destroy, .get_layer = get_layer};

void calendar_layer_update(time_t now) {
  static char buffer[DAYS_PER_WEEK][CALENDAR_BUFFER_SIZE];
  struct tm const* today = localtime(&now);
  // The values of enum FirstDayOfWeek are those of tm_wday.
  int const first_day = (int)g_settings.first_day_of_week;
  int const today_column = (today->tm_wday - first_day + DAYS_PER_WEEK) % DAYS_PER_WEEK;
  // Counted from about noon, so that the 23 and 25 hour days of daylight saving don't move a date.
  time_t const first_date = now + ((NOON_HOUR - today->tm_hour) * SECONDS_PER_HOUR) - (today_column * SECONDS_PER_DAY);

  for (int i = 0; i < DAYS_PER_WEEK; ++i) {
    time_t date = first_date + (i * SECONDS_PER_DAY);
    int const this_week = localtime(&date)->tm_mday;
    date += DAYS_PER_WEEK * SECONDS_PER_DAY;
    int const next_week = localtime(&date)->tm_mday;
    snprintf(buffer[i], sizeof(buffer[i]), "%s\n%02d\n%02d", DAY_NAMES[(first_day + i) % DAYS_PER_WEEK], this_week, next_week);
    text_layer_set_text(s_day_layers[i], buffer[i]);
    text_layer_set_background_color(s_day_layers[i], i == today_column ? GColorBlack : GColorClear);
    text_layer_set_text_color(s_day_layers[i], i == today_column ? GColorWhite : GColorBlack);
  }
}
