/**
 * @file clock.h
 * @author SheyDenis@users.noreply.github.com
 * @brief Clock times as text, in the style the watch is set to.
 * @date 12026-12-31
 *
 */

#ifndef YAWW_CLOCK_H_
#define YAWW_CLOCK_H_

#include <pebble.h>

/// @brief Sizes of clock texts.
enum {
  CLOCK_TEXT_SIZE = 6,  ///< @brief "23:59" and its NUL.
};

/// @brief Writes the hour and minute of `when` as "HH:MM", on a 24 or 12 hour clock. CLOCK_TEXT_SIZE fits it.
void format_clock(char* buffer, size_t size, struct tm const* when);

#endif  // YAWW_CLOCK_H_
