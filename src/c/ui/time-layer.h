/**
 * @file time-layer.h
 * @author SheyDenis@users.noreply.github.com
 * @brief The time.
 * @date 12026-12-31
 *
 */

#ifndef YAWW_TIME_LAYER_H_
#define YAWW_TIME_LAYER_H_

#include "ui/ui-layer.h"

/// @brief The element of the main window.
extern struct UiLayer const g_time_layer;

/// @brief Shows the time of `now`.
void time_layer_update(time_t now);

#endif  // YAWW_TIME_LAYER_H_
