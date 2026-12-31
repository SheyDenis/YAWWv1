/**
 * @file time-layer.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The element of time-layer.h.
 * @date 12026-12-31
 *
 */

#include "ui/time-layer.h"

#include "utils/clock.h"

/// @brief The element's layer.
static TextLayer* s_layer;

/// @brief Implements UiLayer's create.
static void create(GRect frame) {
  s_layer = create_text_layer(frame, FONT_KEY_BITHAM_30_BLACK, GTextAlignmentLeft);
}

/// @brief Implements UiLayer's destroy.
static void destroy(void) {
  text_layer_destroy(s_layer);
}

/// @brief Implements UiLayer's get_layer.
static Layer* get_layer(void) {
  return text_layer_get_layer(s_layer);
}

struct UiLayer const g_time_layer = {.create = create, .destroy = destroy, .get_layer = get_layer};

void time_layer_update(time_t now) {
  static char buffer[CLOCK_TEXT_SIZE];
  format_clock(buffer, sizeof(buffer), localtime(&now));
  text_layer_set_text(s_layer, buffer);
}
