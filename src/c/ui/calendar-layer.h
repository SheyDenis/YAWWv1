/**
 * @file calendar-layer.h
 * @author SheyDenis@users.noreply.github.com
 * @brief This week's and next week's dates.
 * @date 12026-12-31
 *
 */

#ifndef YAWW_CALENDAR_LAYER_H_
#define YAWW_CALENDAR_LAYER_H_

#include "ui/ui-layer.h"

/// @brief The element of the main window.
extern struct UiLayer const g_calendar_layer;

/// @brief Shows the two weeks around `now`, highlighting today. The weeks start on g_settings.first_day_of_week.
void calendar_layer_update(time_t now);

#endif  // YAWW_CALENDAR_LAYER_H_
