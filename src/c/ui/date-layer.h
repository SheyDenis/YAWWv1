/**
 * @file date-layer.h
 * @author SheyDenis@users.noreply.github.com
 * @brief Today's date, underlined.
 * @date 12026-12-31
 *
 */

#ifndef YAWW_DATE_LAYER_H_
#define YAWW_DATE_LAYER_H_

#include "ui/ui-layer.h"

/// @brief The element of the main window.
extern struct UiLayer const g_date_layer;

/// @brief Shows the date of `now`.
void date_layer_update(time_t now);

#endif  // YAWW_DATE_LAYER_H_
