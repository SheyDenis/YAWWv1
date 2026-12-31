/**
 * @file date-layer.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The element of date-layer.h.
 * @date 12026-12-31
 *
 */

#include "ui/date-layer.h"

/// @brief Sizes of this file.
enum {
  TEXT_SIZE = 18,                   ///< @brief "Wednesday Sep 30." and its NUL.
  TEXT_HEIGHT = SCALE_Y(18),        ///< @brief Height of the date, the underscore is right below it.
  UNDERSCORE_WIDTH = SCALE_X(100),  ///< @brief Width of the underscore.
  UNDERSCORE_HEIGHT = 2,            ///< @brief Height of the underscore.
};

/// @brief Holds the two layers below.
static Layer* s_layer;
/// @brief The date.
static TextLayer* s_text_layer;
/// @brief Underscore below the date.
static TextLayer* s_underscore_layer;

/// @brief Implements UiLayer's create.
static void create(GRect frame) {
  s_layer = layer_create(frame);
  s_text_layer = create_text_layer(GRect(0, 0, frame.size.w, TEXT_HEIGHT), FONT_SMALL, GTextAlignmentLeft);
  layer_add_child(s_layer, text_layer_get_layer(s_text_layer));
  s_underscore_layer = text_layer_create(GRect(0, TEXT_HEIGHT, UNDERSCORE_WIDTH, UNDERSCORE_HEIGHT));
  text_layer_set_background_color(s_underscore_layer, GColorWhite);
  layer_add_child(s_layer, text_layer_get_layer(s_underscore_layer));
}

/// @brief Implements UiLayer's destroy.
static void destroy(void) {
  text_layer_destroy(s_underscore_layer);
  text_layer_destroy(s_text_layer);
  layer_destroy(s_layer);
}

/// @brief Implements UiLayer's get_layer.
static Layer* get_layer(void) {
  return s_layer;
}

struct UiLayer const g_date_layer = {.create = create, .destroy = destroy, .get_layer = get_layer};

void date_layer_update(time_t now) {
  static char buffer[TEXT_SIZE];
  strftime(buffer, sizeof(buffer), "%A %b %d.", localtime(&now));
  text_layer_set_text(s_text_layer, buffer);
}
