/**
 * @file title-bar-layer.h
 * @author SheyDenis@users.noreply.github.com
 * @brief The title bar: the Bluetooth and battery status.
 * @date 12026-12-31
 *
 */

#ifndef YAWW_TITLE_BAR_LAYER_H_
#define YAWW_TITLE_BAR_LAYER_H_

#include "ui/ui-layer.h"

/// @brief The element of the main window.
extern struct UiLayer const g_title_bar_layer;

/// @brief Shows the connection state, inverted while disconnected.
void title_bar_layer_update_bluetooth(bool connected);

/// @brief Shows the battery level, with a "+" while charging.
void title_bar_layer_update_battery(BatteryChargeState charge_state);

#endif  // YAWW_TITLE_BAR_LAYER_H_
