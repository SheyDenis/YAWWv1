/**
 * @file title-bar-layer.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The element of title-bar-layer.h.
 * @date 12026-12-31
 *
 */

#include "ui/title-bar-layer.h"

#include <stdio.h>

/// @brief Sizes of this file.
enum {
  BATTERY_TEXT_SIZE = 6,          ///< @brief "+100%" and its NUL.
  BLUETOOTH_WIDTH = SCALE_X(50),  ///< @brief Width of the Bluetooth status, on the left.
  BATTERY_WIDTH = SCALE_X(44),    ///< @brief Width of the battery status, on the right.
};

/// @brief Holds the two layers below.
static Layer* s_layer;
/// @brief Bluetooth status.
static TextLayer* s_bluetooth_layer;
/// @brief Battery status.
static TextLayer* s_battery_layer;

/// @brief Implements UiLayer's create.
static void create(GRect frame) {
  s_layer = layer_create(frame);
  s_bluetooth_layer = add_text_layer(s_layer, GRect(0, 0, BLUETOOTH_WIDTH, frame.size.h), FONT_SMALL_BOLD, GTextAlignmentLeft);
  s_battery_layer = add_text_layer(
      s_layer, GRect((int16_t)(frame.size.w - BATTERY_WIDTH), 0, BATTERY_WIDTH, frame.size.h), FONT_SMALL, GTextAlignmentRight);
}

/// @brief Implements UiLayer's destroy.
static void destroy(void) {
  text_layer_destroy(s_battery_layer);
  text_layer_destroy(s_bluetooth_layer);
  layer_destroy(s_layer);
}

/// @brief Implements UiLayer's get_layer.
static Layer* get_layer(void) {
  return s_layer;
}

struct UiLayer const g_title_bar_layer = {.create = create, .destroy = destroy, .get_layer = get_layer};

void title_bar_layer_update_bluetooth(bool connected) {
  text_layer_set_background_color(s_bluetooth_layer, connected ? GColorClear : GColorWhite);
  text_layer_set_text_color(s_bluetooth_layer, connected ? GColorWhite : GColorBlack);
  text_layer_set_text(s_bluetooth_layer, connected ? "BT" : "NO-BT");
}

void title_bar_layer_update_battery(BatteryChargeState charge_state) {
  static char buffer[BATTERY_TEXT_SIZE];
  snprintf(buffer, sizeof(buffer), "%s%d%%", charge_state.is_charging ? "+" : "", charge_state.charge_percent);
  text_layer_set_text(s_battery_layer, buffer);
}
