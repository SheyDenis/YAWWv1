/**
 * @file weather-layer.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The element of weather-layer.h.
 * @date 12026-12-31
 *
 */

#include "ui/weather-layer.h"

#include "settings.h"
#include "utils/attributes.h"
#include "utils/clock.h"
#include "weather.h"

#include <stdio.h>

/// @brief Buffer sizes.
enum {
  SUN_TIMES_SIZE = 16,    ///< @brief "R:23:59\nS:23:59" and its NUL.
  TEMPERATURE_SIZE = 11,  ///< @brief Fits "-200°", where the degree sign takes 2 bytes, and its NUL.
  HIGH_LOW_SIZE = 16,     ///< @brief Fits "-200°\n-200°" and its NUL.
  WIND_SIZE = 24,         ///< @brief Fits "1000km/h\nh:100%\nc:100%" and its NUL.
  CONDITION_SIZE = 14,    ///< @brief "Thunderstorm.", the longest condition shown, and its NUL.
};

/// @brief The columns below the sun times. The wind's fits "999km/h", the high and low one "-200°".
enum {
  WIND_X = SCALE_X(98),                  ///< @brief Left edge of the wind and the sun times.
  HIGH_LOW_WIDTH = SCALE_X(30),          ///< @brief Width of the high and low temperatures.
  HIGH_LOW_X = WIND_X - HIGH_LOW_WIDTH,  ///< @brief Their left edge.
  ICON_HEIGHT = SCALE_Y(4),              ///< @brief Height of the triangles that mark high and low.
  ICON_WIDTH = (2 * ICON_HEIGHT) - 1,    ///< @brief Their width.
  ICON_X = HIGH_LOW_X - ICON_WIDTH - 1,  ///< @brief Their left edge, and the right one of the temperature.
  ICON_TOP = SCALE_Y(7),                 ///< @brief Top of the high triangle, level with its number.
};

/// @brief Holds the layers below.
static Layer* s_layer;
/// @brief Sunrise and sunset.
static TextLayer* s_sun_times_layer;
/// @brief When the weather was last updated.
static TextLayer* s_updated_layer;
/// @brief Temperature.
static TextLayer* s_temperature_layer;
/// @brief High and low temperature.
static TextLayer* s_high_low_layer;
/// @brief Wind, humidity and cloudiness.
static TextLayer* s_wind_layer;
/// @brief Weather condition.
static TextLayer* s_condition_layer;
/// @brief The triangles that mark the high and low temperatures.
static Layer* s_icon_layer;

/// @brief Draws a triangle pointing up beside the high temperature, and one pointing down beside the low one.
static void draw_high_low_icons(Layer* layer, GContext* ctx) {
  MAYBE_UNUSED(layer);
  graphics_context_set_fill_color(ctx, GColorWhite);
  for (int row = 0; row < ICON_HEIGHT; ++row) {
    int const narrowing = ICON_HEIGHT - 1 - row;
    graphics_fill_rect(ctx, GRect((int16_t)narrowing, (int16_t)row, (int16_t)((2 * row) + 1), 1), 0, GCornerNone);
    graphics_fill_rect(ctx, GRect((int16_t)row, (int16_t)(FONT_SMALL_LINE + row), (int16_t)((2 * narrowing) + 1), 1), 0, GCornerNone);
  }
}

/// @brief Implements UiLayer's create. The parts have fixed places within `frame`.
static void create(GRect frame) {
  s_layer = layer_create(frame);
  s_sun_times_layer = add_text_layer(s_layer, GRect(WIND_X, 0, PBL_DISPLAY_WIDTH - WIND_X, SCALE_Y(30)), FONT_SMALL, GTextAlignmentLeft);
  s_updated_layer = add_text_layer(s_layer, GRect(SCALE_X(115), SCALE_Y(35), SCALE_X(29), SCALE_Y(15)), FONT_SMALL, GTextAlignmentRight);
  s_temperature_layer = add_text_layer(s_layer, GRect(0, SCALE_Y(50), ICON_X, SCALE_Y(30)), FONT_TEMPERATURE, GTextAlignmentLeft);
  s_high_low_layer = add_text_layer(s_layer, GRect(HIGH_LOW_X, SCALE_Y(50), HIGH_LOW_WIDTH, SCALE_Y(30)), FONT_SMALL, GTextAlignmentLeft);
  s_wind_layer =
      add_text_layer(s_layer, GRect(WIND_X, SCALE_Y(50), PBL_DISPLAY_WIDTH - WIND_X, SCALE_Y(45)), FONT_SMALL, GTextAlignmentLeft);
  s_condition_layer =
      add_text_layer(s_layer, GRect(SCALE_X(5), SCALE_Y(85), SCALE_X(95), SCALE_Y(20)), FONT_SMALL_BOLD, GTextAlignmentLeft);
  s_icon_layer = layer_create(GRect(ICON_X, SCALE_Y(50) + ICON_TOP, ICON_WIDTH, FONT_SMALL_LINE + ICON_HEIGHT));
  layer_set_update_proc(s_icon_layer, draw_high_low_icons);
  layer_add_child(s_layer, s_icon_layer);
}

/// @brief Implements UiLayer's destroy.
static void destroy(void) {
  layer_destroy(s_icon_layer);
  text_layer_destroy(s_condition_layer);
  text_layer_destroy(s_wind_layer);
  text_layer_destroy(s_high_low_layer);
  text_layer_destroy(s_temperature_layer);
  text_layer_destroy(s_updated_layer);
  text_layer_destroy(s_sun_times_layer);
  layer_destroy(s_layer);
}

/// @brief Implements UiLayer's get_layer.
static Layer* get_layer(void) {
  return s_layer;
}

struct UiLayer const g_weather_layer = {.create = create, .destroy = destroy, .get_layer = get_layer};

/// @brief Shows the sunrise and sunset times, both already in local time.
static void update_sun_times(long sunrise, long sunset) {
  static char buffer[SUN_TIMES_SIZE];
  char rise_text[CLOCK_TEXT_SIZE];
  char set_text[CLOCK_TEXT_SIZE];
  time_t when = sunrise;
  format_clock(rise_text, sizeof(rise_text), gmtime(&when));
  when = sunset;
  format_clock(set_text, sizeof(set_text), gmtime(&when));
  snprintf(buffer, sizeof(buffer), "R:%s\nS:%s", rise_text, set_text);
  text_layer_set_text(s_sun_times_layer, buffer);
}

/// @brief Shows the temperature, and the high and low ones.
static void update_temperatures(long temperature, long high, long low) {
  static char temperature_buffer[TEMPERATURE_SIZE];
  static char high_low_buffer[HIGH_LOW_SIZE];
  char const* unit = temperature_unit_to_display(g_settings.temperature_unit);
  snprintf(temperature_buffer, sizeof(temperature_buffer), "%ld%s", temperature, unit);
  text_layer_set_text(s_temperature_layer, temperature_buffer);
  snprintf(high_low_buffer, sizeof(high_low_buffer), "%ld%s\n%ld%s", high, unit, low, unit);
  text_layer_set_text(s_high_low_layer, high_low_buffer);
}

/// @brief Shows the wind speed, humidity and cloudiness.
static void update_wind(long wind, enum WindUnit wind_unit, long humidity, long clouds) {
  static char buffer[WIND_SIZE];
  char const* unit = wind_unit_to_display(wind_unit);
  snprintf(buffer, sizeof(buffer), "%ld%s\nh:%ld%%\nc:%ld%%", wind, unit, humidity, clouds);
  text_layer_set_text(s_wind_layer, buffer);
}

/// @brief Shows the condition, with a period after it.
static void update_condition(char const* condition) {
  static char buffer[CONDITION_SIZE];
  snprintf(buffer, sizeof(buffer), "%s.", condition);
  text_layer_set_text(s_condition_layer, buffer);
}

/// @brief Shows the update time black on white while highlighted, to mark old weather.
static void set_highlighted(bool highlighted) {
  text_layer_set_background_color(s_updated_layer, highlighted ? GColorWhite : GColorClear);
  text_layer_set_text_color(s_updated_layer, highlighted ? GColorBlack : GColorWhite);
}

void weather_layer_update(void) {
  struct WeatherData const* weather = weather_data();
  update_sun_times(weather->sunrise, weather->sunset);
  // Values keep the unit they were received in. Until then, the set one is shown.
  enum TemperatureUnit const set_unit = g_settings.temperature_unit;
  enum TemperatureUnit const received = weather->updated_time == 0 ? set_unit : (enum TemperatureUnit)weather->temperature_unit;
  update_temperatures(temperature_convert(weather->temperature, received, set_unit),
                      temperature_convert(weather->max, received, set_unit),
                      temperature_convert(weather->min, received, set_unit));
  enum WindUnit const wind_unit = weather->updated_time == 0 ? g_settings.wind_unit : (enum WindUnit)weather->wind_unit;
  update_wind(weather->wind, wind_unit, weather->humidity, weather->clouds);
  update_condition(settings_has_api_key() ? weather_condition() : "No API key");
  // Not copied: it is weather.c's buffer.
  text_layer_set_text(s_updated_layer, weather_updated_text());
  // Stays highlighted until the weather is received, even once the retries are allowed again.
  if (!g_settings.highlight_old_weather || !weather_has_failed()) {
    set_highlighted(false);
  } else if (!weather_can_retry()) {
    set_highlighted(true);
  }
}
