/**
 * @file yaww.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The watchface: startup, shutdown and the clock ticks.
 * @date 12026-12-31
 *
 */

#include "bluetooth.h"
#include "logging.h"
#include "messaging.h"
#include "settings.h"
#include "ui/calendar-layer.h"
#include "ui/date-layer.h"
#include "ui/main-window.h"
#include "ui/time-layer.h"
#include "ui/title-bar-layer.h"
#include "ui/weather-layer.h"
#include "weather.h"

#include <pebble.h>

/// @brief Unused.
#define DEBUG 0

/// @brief Sizes of this file.
enum {
  LOG_CHUNK_SIZE = 80,  ///< @brief Longest piece of a message: app_log() truncates long ones.
};

/// @brief Logs the settings at debug level, in chunks of LOG_CHUNK_SIZE.
static void log_settings(void) {
  char const* dump = dump_settings_to_string(&g_settings);
  for (size_t i = 0; i < strlen(dump); i += LOG_CHUNK_SIZE) {
    LOG_DEBUG("%.*s", LOG_CHUNK_SIZE, dump + i);
  }
}

/// @brief Shows the time, and vibrates for the chime if it is due.
static void update_time(void) {
  time_t const now = time(NULL);
  time_layer_update(now);
  if ((g_settings.vibrate_chime_interval > 0) && (localtime(&now)->tm_min % g_settings.vibrate_chime_interval == 0)) {
    vibes_short_pulse();
  }
}

/// @brief Updates the time, and at its times the date, calendar and weather.
static void tick_handler(struct tm* tick_time, TimeUnits units_changed) {
  (void)units_changed;
  struct tm tick = *tick_time;
  update_time();

  // Check if it's midnight to update the date and calendar
  if ((tick.tm_hour == 0) && (tick.tm_min == 0)) {
    date_layer_update(time(NULL));
    calendar_layer_update(time(NULL));
  }

  // Check if needs to update weather
  if ((g_settings.weather_update_interval > 0) && (((tick.tm_min % g_settings.weather_update_interval) == 0) || weather_has_failed())) {
    // Check if we have a connection to update the weather
    if (bluetooth_check()) {
      messaging_request_weather();
    } else {
      weather_add_failure();
    }
  }
}

/// @brief Creates the window, subscribes to the services and requests the weather if it is stale.
static void init(void) {
  init_logger();
  LOG_INFO("Watchface started");
  log_settings();
  main_window_create();
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);
  bluetooth_connection_service_subscribe(bluetooth_update);
  battery_state_service_subscribe(title_bar_layer_update_battery);
  messaging_open();

  // Make sure everything is displayed from the start
  bluetooth_load();
  bluetooth_check();
  title_bar_layer_update_battery(battery_state_service_peek());
  update_time();
  date_layer_update(time(NULL));
  calendar_layer_update(time(NULL));

  weather_load();
  weather_layer_update();

  // Update the weather if it failed in a previous instance or if it is older than the update interval
  if (weather_is_stale(time(NULL))) {
    // Check if we have BT connection
    if (bluetooth_check()) {
      weather_mark_pending();
      messaging_request_weather();
    } else {
      weather_add_failure();
      // Not used: highlighting old weather was turned off.
      if (false) {
        weather_layer_set_highlighted(true);
      }
    }
  }
  light_enable_interaction();  // Turn on the light when the watchface is started
}

/// @brief Persists the connection state and releases the services and the window.
static void deinit(void) {
  bluetooth_save();
  battery_state_service_unsubscribe();
  bluetooth_connection_service_unsubscribe();
  tick_timer_service_unsubscribe();
  main_window_destroy();
}

/// @brief Runs the watchface.
int main(void) {
  init();
  app_event_loop();
  deinit();
}
