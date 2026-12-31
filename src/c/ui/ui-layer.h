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

/// @brief The display size that the elements' positions are written for.
enum {
  LAYOUT_WIDTH = 144,   ///< @brief Its width.
  LAYOUT_HEIGHT = 168,  ///< @brief Its height.
};

/// @brief A horizontal position or size of the layout, scaled to this display.
#define SCALE_X(x) ((x) * PBL_DISPLAY_WIDTH / LAYOUT_WIDTH)
/// @brief A vertical position or size of the layout, scaled to this display.
#define SCALE_Y(y) ((y) * PBL_DISPLAY_HEIGHT / LAYOUT_HEIGHT)

// The system fonts come in fixed sizes, so large displays use the next one up.
#if PBL_DISPLAY_WIDTH >= 200
/// @brief The small font.
#define FONT_SMALL FONT_KEY_GOTHIC_18
/// @brief The bold small font.
#define FONT_SMALL_BOLD FONT_KEY_GOTHIC_18_BOLD
/// @brief The font of the time.
#define FONT_TIME FONT_KEY_BITHAM_42_BOLD
/// @brief The font of the temperature.
#define FONT_TEMPERATURE FONT_KEY_BITHAM_42_BOLD
/// @brief `large` on large displays, else `normal`: for where the scaled layout doesn't fit.
#define BY_SIZE(normal, large) (large)
#else
/// @brief The small font.
#define FONT_SMALL FONT_KEY_GOTHIC_14
/// @brief The bold small font.
#define FONT_SMALL_BOLD FONT_KEY_GOTHIC_14_BOLD
/// @brief The font of the time.
#define FONT_TIME FONT_KEY_BITHAM_30_BLACK
/// @brief The font of the temperature.
#define FONT_TEMPERATURE FONT_KEY_GOTHIC_28_BOLD
/// @brief `large` on large displays, else `normal`: for where the scaled layout doesn't fit.
#define BY_SIZE(normal, large) (normal)
#endif  // PBL_DISPLAY_WIDTH >= 200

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
