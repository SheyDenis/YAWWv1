/**
 * @file weather-layer.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The element of weather-layer.h.
 * @date 12026-12-31
 *
 */

#include "ui/weather-layer.h"

#include "settings.h"
#include "utils/clock.h"
#include "weather.h"

#include <stdio.h>

/// @brief Buffer sizes.
enum {
  SUN_TIMES_SIZE = 16,    ///< @brief "R:23:59\nS:23:59" and its NUL.
  TEMPERATURE_SIZE = 11,  ///< @brief Fits "-100°", where the degree sign takes 2 bytes, and its NUL.
  HIGH_LOW_SIZE = 26,     ///< @brief Fits "max:-100°\nmin:-100°" and its NUL.
  WIND_SIZE = 24,         ///< @brief Fits "1000km/h\nh:100%\nc:100%" and its NUL.
  CONDITION_SIZE = 14,    ///< @brief "Thunderstorm.", the longest condition shown, and its NUL.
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

/// @brief Implements UiLayer's create. The parts have fixed places within `frame`.
static void create(GRect frame) {
  s_layer = layer_create(frame);
  s_sun_times_layer = add_text_layer(s_layer, GRect(SCALE_X(100), SCALE_Y(0), SCALE_X(44), SCALE_Y(30)), FONT_SMALL, GTextAlignmentLeft);
  s_updated_layer = add_text_layer(s_layer, GRect(SCALE_X(115), SCALE_Y(35), SCALE_X(29), SCALE_Y(15)), FONT_SMALL, GTextAlignmentRight);
  s_temperature_layer =
      add_text_layer(s_layer, GRect(SCALE_X(0), SCALE_Y(50), SCALE_X(44), SCALE_Y(30)), FONT_KEY_GOTHIC_28_BOLD, GTextAlignmentLeft);
  s_high_low_layer = add_text_layer(s_layer, GRect(SCALE_X(45), SCALE_Y(50), SCALE_X(54), SCALE_Y(30)), FONT_SMALL, GTextAlignmentLeft);
  s_wind_layer = add_text_layer(s_layer, GRect(SCALE_X(96), SCALE_Y(50), SCALE_X(48), SCALE_Y(45)), FONT_SMALL, GTextAlignmentLeft);
  s_condition_layer =
      add_text_layer(s_layer, GRect(SCALE_X(5), SCALE_Y(85), SCALE_X(95), SCALE_Y(20)), FONT_SMALL_BOLD, GTextAlignmentLeft);
}

/// @brief Implements UiLayer's destroy.
static void destroy(void) {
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

/// @brief Shows the temperature, thinner below zero so that the minus fits, and the high and low ones.
static void update_temperatures(long temperature, long high, long low) {
  static char temperature_buffer[TEMPERATURE_SIZE];
  static char high_low_buffer[HIGH_LOW_SIZE];
  // shortcut: cached weather keeps the units it was fetched in until the next update. Store them once they can change at run time.
  char const* unit = temperature_unit_to_display(g_settings.temperature_unit);
  text_layer_set_font(s_temperature_layer, fonts_get_system_font(temperature < 0 ? FONT_KEY_GOTHIC_28 : FONT_KEY_GOTHIC_28_BOLD));
  snprintf(temperature_buffer, sizeof(temperature_buffer), "%ld%s", temperature, unit);
  text_layer_set_text(s_temperature_layer, temperature_buffer);
  snprintf(high_low_buffer, sizeof(high_low_buffer), "max:%ld%s\nmin:%ld%s", high, unit, low, unit);
  text_layer_set_text(s_high_low_layer, high_low_buffer);
}

/// @brief Shows the wind speed, humidity and cloudiness.
static void update_wind(long wind, long humidity, long clouds) {
  static char buffer[WIND_SIZE];
  char const* unit = wind_unit_to_display(g_settings.wind_unit);
  snprintf(buffer, sizeof(buffer), "%ld%s\nh:%ld%%\nc:%ld%%", wind, unit, humidity, clouds);
  text_layer_set_text(s_wind_layer, buffer);
}

/// @brief Shows the condition, with a period after it.
static void update_condition(char const* condition) {
  static char buffer[CONDITION_SIZE];
  snprintf(buffer, sizeof(buffer), "%s.", condition);
  text_layer_set_text(s_condition_layer, buffer);
}

void weather_layer_update(void) {
  struct WeatherData const* weather = weather_data();
  update_sun_times(weather->sunrise, weather->sunset);
  update_temperatures(weather->temperature, weather->max, weather->min);
  update_wind(weather->wind, weather->humidity, weather->clouds);
  update_condition(weather_condition());
  // Not copied: it is weather.c's buffer.
  text_layer_set_text(s_updated_layer, weather_updated_text());
}

void weather_layer_set_highlighted(bool highlighted) {
  text_layer_set_background_color(s_updated_layer, highlighted ? GColorWhite : GColorClear);
  text_layer_set_text_color(s_updated_layer, highlighted ? GColorBlack : GColorWhite);
}
