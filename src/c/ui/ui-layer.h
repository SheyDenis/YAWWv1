/**
 * @file ui-layer.h
 * @author SheyDenis@users.noreply.github.com
 * @brief What every element of the main window implements.
 * @date 12026-12-31
 *
 */

#ifndef YAWW_UI_LAYER_H_
#define YAWW_UI_LAYER_H_

#include <pebble.h>

/// @brief What the main window needs from each element. The element keeps its instance to itself.
struct UiLayer {
  /// @brief Creates the element in `frame`, GRect(x, y, width, height), relative to the window.
  void (*create)(GRect frame);
  /// @brief Destroys the element.
  void (*destroy)(void);
  /// @brief The element's root layer, for the window to attach.
  Layer* (*get_layer)(void);
};

/// @brief A text layer with the watchface's default colors: white on a clear background.
TextLayer* create_text_layer(GRect frame, char const* font_key, GTextAlignment alignment);

/// @brief create_text_layer(), added to `parent`, with `frame` relative to it.
TextLayer* add_text_layer(Layer* parent, GRect frame, char const* font_key, GTextAlignment alignment);

#endif  // YAWW_UI_LAYER_H_
