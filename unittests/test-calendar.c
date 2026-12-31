/**
 * @file test-calendar.c
 * @author SheyDenis@users.noreply.github.com
 * @brief Tests of src/c/ui/calendar-layer.c.
 * @date 12026-12-31
 *
 * localtime() isn't mocked: the host's, with a POSIX TZ rule, gives each case a known time zone and daylight saving time.
 *
 */

#include "settings.h"
#include "ui/calendar-layer.h"
#include "ui/ui-layer.h"
#include "utils/attributes.h"

#include <pebble.h>

#include <cmocka.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

/// @brief UTC, without daylight saving.
#define UTC "UTC0"
/// @brief US Eastern: daylight saving from 2026-03-08 to 2026-11-01.
#define NEW_YORK "EST5EDT,M3.2.0,M11.1.0"
/// @brief Sydney, south of the equator: daylight saving from 2026-10-04 to 2027-04-04.
#define SYDNEY "AEST-10AEDT,M10.1.0,M4.1.0/3"

/// @brief Ignores the SDK's logging.
void app_log(uint8_t log_level, char const* src_filename, int src_line_number, char const* fmt, ...) {
  MAYBE_UNUSED(log_level);
  MAYBE_UNUSED(src_filename);
  MAYBE_UNUSED(src_line_number);
  MAYBE_UNUSED(fmt);
}

/// @brief A moment and the calendar it should give.
struct Case {
  char const* zone;               ///< @brief TZ rule.
  int year;                       ///< @brief Local year.
  int month;                      ///< @brief Local month, from 1.
  int day;                        ///< @brief Local day of the month.
  int hour;                       ///< @brief Local hour.
  int minute;                     ///< @brief Local minute.
  enum FirstDayOfWeek first_day;  ///< @brief The setting.
  int today;                      ///< @brief The highlighted column.
  int this_week[7];               ///< @brief Dates of the first row.
  int next_week[7];               ///< @brief Dates of the second row.
};

/// @brief Updates the calendar at the case's moment and checks every column.
static void check(struct Case const* expected) {
  setenv("TZ", expected->zone, 1);
  struct tm local = {.tm_year = expected->year - 1900,
                     .tm_mon = expected->month - 1,
                     .tm_mday = expected->day,
                     .tm_hour = expected->hour,
                     .tm_min = expected->minute,
                     .tm_isdst = -1};
  g_settings.first_day_of_week = expected->first_day;

  calendar_layer_update(mktime(&local));

  char const* const names[] = {"Su", "Mo", "Tu", "We", "Th", "Fr", "Sa"};
  Layer const* root = g_calendar_layer.get_layer();
  assert_int_equal(root->child_count, 7);
  for (int i = 0; i < 7; ++i) {
    TextLayer const* column = (TextLayer const*)(void const*)root->children[i];
    char text[32];
    snprintf(
        text, sizeof(text), "%s\n%02d\n%02d", names[(i + (int)expected->first_day) % 7], expected->this_week[i], expected->next_week[i]);
    assert_string_equal(column->text, text);
    assert_int_equal(column->background.argb, i == expected->today ? GColorBlack.argb : GColorClear.argb);
    assert_int_equal(column->color.argb, i == expected->today ? GColorWhite.argb : GColorBlack.argb);
  }
}

/// @brief Checks each of the `count` cases.
static void check_all(struct Case const* cases, size_t count) {
  for (size_t i = 0; i < count; ++i) {
    check(&cases[i]);
  }
}

/// @brief check_all() of a whole array.
#define CHECK_ALL(cases) check_all((cases), sizeof(cases) / sizeof((cases)[0]))

/// @brief Each day of a week is highlighted in its column, with either first day.
static void test_week_order(void** state) {
  MAYBE_UNUSED(state);
  // 2026-09-06 is a Sunday.
  for (int weekday = 0; weekday < 7; ++weekday) {
    check(&(struct Case){.zone = UTC,
                         .year = 2026,
                         .month = 9,
                         .day = 6 + weekday,
                         .hour = 13,
                         .first_day = FIRST_DAY_OF_WEEK_SUNDAY,
                         .today = weekday,
                         .this_week = {6, 7, 8, 9, 10, 11, 12},
                         .next_week = {13, 14, 15, 16, 17, 18, 19}});
  }
  for (int weekday = 0; weekday < 7; ++weekday) {
    check(&(struct Case){.zone = UTC,
                         .year = 2026,
                         .month = 9,
                         .day = 7 + weekday,
                         .hour = 13,
                         .first_day = FIRST_DAY_OF_WEEK_MONDAY,
                         .today = weekday,
                         .this_week = {7, 8, 9, 10, 11, 12, 13},
                         .next_week = {14, 15, 16, 17, 18, 19, 20}});
  }
}

/// @brief Weeks across a month and a year, including a Sunday, which ends a week that starts on Monday.
static void test_year_boundary(void** state) {
  MAYBE_UNUSED(state);
  struct Case const cases[] = {
      {.zone = UTC,
       .year = 2026,
       .month = 12,
       .day = 31,
       .hour = 23,
       .minute = 59,
       .first_day = FIRST_DAY_OF_WEEK_SUNDAY,
       .today = 4,
       .this_week = {27, 28, 29, 30, 31, 1, 2},
       .next_week = {3, 4, 5, 6, 7, 8, 9}},
      {.zone = UTC,
       .year = 2026,
       .month = 12,
       .day = 31,
       .first_day = FIRST_DAY_OF_WEEK_MONDAY,
       .today = 3,
       .this_week = {28, 29, 30, 31, 1, 2, 3},
       .next_week = {4, 5, 6, 7, 8, 9, 10}},
      {.zone = UTC,
       .year = 2027,
       .month = 1,
       .day = 3,
       .first_day = FIRST_DAY_OF_WEEK_MONDAY,
       .today = 6,
       .this_week = {28, 29, 30, 31, 1, 2, 3},
       .next_week = {4, 5, 6, 7, 8, 9, 10}},
      {.zone = UTC,
       .year = 2027,
       .month = 1,
       .day = 3,
       .first_day = FIRST_DAY_OF_WEEK_SUNDAY,
       .today = 0,
       .this_week = {3, 4, 5, 6, 7, 8, 9},
       .next_week = {10, 11, 12, 13, 14, 15, 16}},
  };
  CHECK_ALL(cases);
}

/// @brief February with and without the 29th.
static void test_leap_year(void** state) {
  MAYBE_UNUSED(state);
  struct Case const cases[] = {
      {.zone = UTC,
       .year = 2028,
       .month = 2,
       .day = 29,
       .first_day = FIRST_DAY_OF_WEEK_SUNDAY,
       .today = 2,
       .this_week = {27, 28, 29, 1, 2, 3, 4},
       .next_week = {5, 6, 7, 8, 9, 10, 11}},
      {.zone = UTC,
       .year = 2028,
       .month = 2,
       .day = 21,
       .first_day = FIRST_DAY_OF_WEEK_MONDAY,
       .today = 0,
       .this_week = {21, 22, 23, 24, 25, 26, 27},
       .next_week = {28, 29, 1, 2, 3, 4, 5}},
      {.zone = UTC,
       .year = 2027,
       .month = 2,
       .day = 28,
       .first_day = FIRST_DAY_OF_WEEK_SUNDAY,
       .today = 0,
       .this_week = {28, 1, 2, 3, 4, 5, 6},
       .next_week = {7, 8, 9, 10, 11, 12, 13}},
      {.zone = UTC,
       .year = 2027,
       .month = 2,
       .day = 28,
       .first_day = FIRST_DAY_OF_WEEK_MONDAY,
       .today = 6,
       .this_week = {22, 23, 24, 25, 26, 27, 28},
       .next_week = {1, 2, 3, 4, 5, 6, 7}},
  };
  CHECK_ALL(cases);
}

/// @brief Weeks with a 23 or 25 hour day, near midnight, where counting in 24 hour days would be a date off.
static void test_daylight_saving(void** state) {
  MAYBE_UNUSED(state);
  struct Case const cases[] = {
      {.zone = NEW_YORK,
       .year = 2026,
       .month = 3,
       .day = 10,
       .first_day = FIRST_DAY_OF_WEEK_SUNDAY,
       .today = 2,
       .this_week = {8, 9, 10, 11, 12, 13, 14},
       .next_week = {15, 16, 17, 18, 19, 20, 21}},
      {.zone = NEW_YORK,
       .year = 2026,
       .month = 3,
       .day = 7,
       .hour = 23,
       .minute = 30,
       .first_day = FIRST_DAY_OF_WEEK_SUNDAY,
       .today = 6,
       .this_week = {1, 2, 3, 4, 5, 6, 7},
       .next_week = {8, 9, 10, 11, 12, 13, 14}},
      {.zone = NEW_YORK,
       .year = 2026,
       .month = 3,
       .day = 9,
       .first_day = FIRST_DAY_OF_WEEK_MONDAY,
       .today = 0,
       .this_week = {9, 10, 11, 12, 13, 14, 15},
       .next_week = {16, 17, 18, 19, 20, 21, 22}},
      {.zone = NEW_YORK,
       .year = 2026,
       .month = 11,
       .day = 1,
       .first_day = FIRST_DAY_OF_WEEK_SUNDAY,
       .today = 0,
       .this_week = {1, 2, 3, 4, 5, 6, 7},
       .next_week = {8, 9, 10, 11, 12, 13, 14}},
      {.zone = NEW_YORK,
       .year = 2026,
       .month = 11,
       .day = 1,
       .hour = 23,
       .minute = 30,
       .first_day = FIRST_DAY_OF_WEEK_MONDAY,
       .today = 6,
       .this_week = {26, 27, 28, 29, 30, 31, 1},
       .next_week = {2, 3, 4, 5, 6, 7, 8}},
      {.zone = SYDNEY,
       .year = 2026,
       .month = 10,
       .day = 6,
       .first_day = FIRST_DAY_OF_WEEK_SUNDAY,
       .today = 2,
       .this_week = {4, 5, 6, 7, 8, 9, 10},
       .next_week = {11, 12, 13, 14, 15, 16, 17}},
      {.zone = SYDNEY,
       .year = 2027,
       .month = 4,
       .day = 3,
       .hour = 23,
       .minute = 30,
       .first_day = FIRST_DAY_OF_WEEK_MONDAY,
       .today = 5,
       .this_week = {29, 30, 31, 1, 2, 3, 4},
       .next_week = {5, 6, 7, 8, 9, 10, 11}},
  };
  CHECK_ALL(cases);
}

/// @brief Test setup: a calendar.
static int create(void** state) {
  MAYBE_UNUSED(state);
  g_calendar_layer.create(GRect(0, SCALE_Y(121), PBL_DISPLAY_WIDTH, PBL_DISPLAY_HEIGHT - SCALE_Y(121)));
  return 0;
}

/// @brief Test teardown: destroys the calendar.
static int destroy(void** state) {
  MAYBE_UNUSED(state);
  g_calendar_layer.destroy();
  return 0;
}

/// @brief Runs the tests.
int main(void) {
  struct CMUnitTest const tests[] = {
      cmocka_unit_test_setup_teardown(test_week_order, create, destroy),
      cmocka_unit_test_setup_teardown(test_year_boundary, create, destroy),
      cmocka_unit_test_setup_teardown(test_leap_year, create, destroy),
      cmocka_unit_test_setup_teardown(test_daylight_saving, create, destroy),
  };
  int const failed = cmocka_run_group_tests(tests, NULL, NULL);
  return failed != 0 || fake_live_layers != 0;
}
