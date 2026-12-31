/**
 * @file weather-layer.h
 * @author SheyDenis@users.noreply.github.com
 * @brief The weather of weather.h, as shown.
 * @date 12026-12-31
 *
 */

#ifndef YAWW_WEATHER_LAYER_H_
#define YAWW_WEATHER_LAYER_H_

#include "ui/ui-layer.h"

/// @brief The element of the main window.
extern struct UiLayer const g_weather_layer;

/// @brief Shows the current values of weather.h, highlighting the update time if the weather is old.
void weather_layer_update(void);

#endif  // YAWW_WEATHER_LAYER_H_
