/**
 * @file ui-layer.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The shared setup of ui-layer.h.
 * @date 12026-12-31
 *
 */

#include "ui/ui-layer.h"

TextLayer* create_text_layer(GRect frame, char const* font_key, GTextAlignment alignment) {
  TextLayer* layer = text_layer_create(frame);
  text_layer_set_background_color(layer, GColorClear);
  text_layer_set_text_color(layer, GColorWhite);
  text_layer_set_font(layer, fonts_get_system_font(font_key));
  text_layer_set_text_alignment(layer, alignment);
  return layer;
}

TextLayer* add_text_layer(Layer* parent, GRect frame, char const* font_key, GTextAlignment alignment) {
  TextLayer* layer = create_text_layer(frame, font_key, alignment);
  layer_add_child(parent, text_layer_get_layer(layer));
  return layer;
}
