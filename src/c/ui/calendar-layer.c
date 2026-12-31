/**
 * @file calendar-layer.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The element of calendar-layer.h.
 * @date 12026-12-31
 *
 */

#include "ui/calendar-layer.h"

/// @brief Sizes and text positions of this file.
enum {
  DAYS_PER_WEEK = 7,            ///< @brief Days in a week.
  DECIMAL_BASE = 10,            ///< @brief Base of the day numbers.
  FIRST_DAY_X = 9,              ///< @brief Left edge of the first column.
  DAY_WIDTH = 18,               ///< @brief Width of a column.
  CALENDAR_BUFFER_SIZE = 9,     ///< @brief "Su\\n01\\n08" and its NUL.
  CALENDAR_SECOND_NEWLINE = 5,  ///< @brief Index of the second newline in a day's text.
  CALENDAR_SECOND_TENS = 6,     ///< @brief Index of the second week's tens digit.
  CALENDAR_SECOND_ONES = 7,     ///< @brief Index of the second week's ones digit.
};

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
  time_t temp_time = now;
  struct tm* today = localtime(&temp_time);

  for (int i = 0; i < DAYS_PER_WEEK; ++i) {
    if (i == today->tm_wday) {
      text_layer_set_background_color(s_day_layers[i], GColorBlack);
      text_layer_set_text_color(s_day_layers[i], GColorWhite);
    } else {
      text_layer_set_background_color(s_day_layers[i], GColorClear);
      text_layer_set_text_color(s_day_layers[i], GColorBlack);
    }
  }

  temp_time -= today->tm_wday * SECONDS_PER_DAY;
  today = localtime(&temp_time);
  static char buffer_cal[DAYS_PER_WEEK][CALENDAR_BUFFER_SIZE];
  // NOLINTBEGIN(readability-magic-numbers): the indexes are the weekdays.
  {
    buffer_cal[0][0] = 'S';
    buffer_cal[0][1] = 'u';
    buffer_cal[1][0] = 'M';
    buffer_cal[1][1] = 'o';
    buffer_cal[2][0] = 'T';
    buffer_cal[2][1] = 'u';
    buffer_cal[3][0] = 'W';
    buffer_cal[3][1] = 'e';
    buffer_cal[4][0] = 'T';
    buffer_cal[4][1] = 'h';
    buffer_cal[5][0] = 'F';
    buffer_cal[5][1] = 'r';
    buffer_cal[6][0] = 'S';
    buffer_cal[6][1] = 'a';
  }
  // NOLINTEND(readability-magic-numbers)
  for (int i = 0; i < DAYS_PER_WEEK; ++i) {
    buffer_cal[i][2] = '\n';
    buffer_cal[i][CALENDAR_SECOND_NEWLINE] = '\n';
    int day = today->tm_mday;
    if (day >= DECIMAL_BASE) {
      buffer_cal[i][3] = (char)((day / DECIMAL_BASE) + '0');
    } else {
      buffer_cal[i][3] = '0';
    }
    buffer_cal[i][4] = (char)((day % DECIMAL_BASE) + '0');
    temp_time += (DAYS_PER_WEEK * SECONDS_PER_DAY);
    today = localtime(&temp_time);
    day = today->tm_mday;
    if (day >= DECIMAL_BASE) {
      buffer_cal[i][CALENDAR_SECOND_TENS] = (char)((day / DECIMAL_BASE) + '0');
    } else {
      buffer_cal[i][CALENDAR_SECOND_TENS] = '0';
    }
    buffer_cal[i][CALENDAR_SECOND_ONES] = (char)((day % DECIMAL_BASE) + '0');
    text_layer_set_text(s_day_layers[i], buffer_cal[i]);

    temp_time -= ((DAYS_PER_WEEK - 1) * SECONDS_PER_DAY);
    today = localtime(&temp_time);
  }
}
