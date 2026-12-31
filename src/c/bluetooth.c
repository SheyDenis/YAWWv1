/**
 * @file bluetooth.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The Bluetooth state of bluetooth.h.
 * @date 12026-12-31
 *
 */

#include "bluetooth.h"

#include "keys.h"
#include "messaging.h"
#include "settings.h"
#include "ui/title-bar-layer.h"
#include "weather.h"

#include <pebble.h>

/// @brief Bluetooth connection state the last time it was checked.
static bool s_connection_status = true;

void bluetooth_load(void) {
  if (persist_exists(KEY_CONNECTION_STATUS)) {
    s_connection_status = persist_read_bool(KEY_CONNECTION_STATUS);
  }
}

void bluetooth_save(void) {
  persist_write_bool(KEY_CONNECTION_STATUS, s_connection_status);
}

void bluetooth_update(bool connected) {
  title_bar_layer_update_bluetooth(connected);
  if (connected) {
    if (!s_connection_status) {
      if (g_settings.vibrate_on_connect) {
        vibes_short_pulse();
      }
      //			s_fail_retry = 0;  // Doesn't compile: s_fail_retry is disabled, see messaging.c.
      if (weather_has_failed()) {
        weather_add_failure();
        // Not used: the next tick fetches the weather anyway, as it has failed.
        if (false) {
          messaging_request_weather();
        }
      }
    }
  } else if (g_settings.vibrate_on_disconnect && s_connection_status) {
    vibes_double_pulse();
  }
  s_connection_status = connected;
}

bool bluetooth_check(void) {
  bluetooth_update(bluetooth_connection_service_peek());
  return s_connection_status;
}
