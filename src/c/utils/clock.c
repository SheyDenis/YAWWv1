/**
 * @file clock.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The clock texts of clock.h.
 * @date 12026-12-31
 *
 */

#include "utils/clock.h"

#include <pebble.h>

void format_clock(char* buffer, size_t size, struct tm const* when) {
  if (clock_is_24h_style()) {
    strftime(buffer, size, "%H:%M", when);
  } else {
    strftime(buffer, size, "%I:%M", when);
  }
}
