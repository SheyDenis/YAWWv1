/**
 * @file messaging.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The messages of messaging.h.
 * @date 12026-12-31
 *
 */

#include "messaging.h"

#include "keys.h"
#include "logging.h"
#include "settings.h"
#include "ui/calendar-layer.h"
#include "ui/weather-layer.h"
#include "utils/attributes.h"
#include "utils/pebble-strings.h"
#include "weather.h"

#include <pebble.h>

/// @brief Sizes of the message buffers, with room to spare. The SDK's maximum for both doesn't fit in aplite's memory.
enum {
  INBOX_SIZE = 256,   ///< @brief For the weather.
  OUTBOX_SIZE = 256,  ///< @brief For the weather request.
};

/**
 * @brief Logs each tuple of a message at debug level, with the API key masked.
 *
 * Takes a copy of the iterator, so the caller's read position stays put.
 */
static void log_message(char const* label, DictionaryIterator iterator) {
  for (Tuple const* tuple = dict_read_first(&iterator); tuple != NULL; tuple = dict_read_next(&iterator)) {
    char const* name = message_key_to_string((enum MessageKey)tuple->key);
    if (tuple->type != TUPLE_CSTRING) {
      LOG_DEBUG("%s: %d (%s) = %d", label, (int)tuple->key, name, (int)tuple->value->int32);
      continue;
    }
    char const* value = tuple->key == KEY_API_KEY ? mask_api_key(tuple->value->cstring) : tuple->value->cstring;
    LOG_DEBUG("%s: %d (%s) = %s", label, (int)tuple->key, name, value);
  }
}

/// @brief Whether there is no API key, which is logged: no weather is requested then.
static bool lacks_api_key(void) {
  if (settings_has_api_key()) {
    return false;
  }
  LOG_DEBUG("No API key: no weather request");
  return true;
}

/// @brief Writes the settings the phone needs into a weather request.
static void build_weather_request(DictionaryIterator* iterator) {
  dict_write_cstring(iterator, KEY_API_KEY, g_settings.api_key);
  dict_write_cstring(iterator, KEY_TEMPERATURE_UNIT, temperature_unit_to_string(g_settings.temperature_unit));
  dict_write_cstring(iterator, KEY_WIND_UNIT, wind_unit_to_string(g_settings.wind_unit));
  dict_write_cstring(iterator, KEY_LOG_LEVEL, log_level_to_string(g_logger.log_level()));
}

void messaging_request_weather(void) {
  if (lacks_api_key()) {
    return;
  }
  DictionaryIterator* iter;
  AppMessageResult const result = app_message_outbox_begin(&iter);
  if (result != APP_MSG_OK) {
    LOG_ERROR("Outbox begin failed: %s", app_message_result_to_string(result));
    return;
  }
  build_weather_request(iter);
  DictionaryIterator written = *iter;
  dict_write_end(&written);
  log_message("Sending", written);
  app_message_outbox_send();
}

void messaging_weather_failed(void) {
  if (lacks_api_key()) {
    return;
  }
  bool const could_retry = weather_can_retry();
  weather_add_failure();
  if (could_retry && !weather_can_retry() && g_settings.vibrate_on_error) {
    vibes_long_pulse();
  }
  weather_layer_update();
  if (weather_can_retry() && bluetooth_connection_service_peek()) {
    messaging_request_weather();
  }
}

/// @brief Saves and shows new settings, and requests the weather with them.
static void apply_settings(void) {
  settings_save();
  calendar_layer_update(time(NULL));
  // Before the weather is marked as pending, which would delay the highlighting of old weather.
  weather_layer_update();
  weather_mark_pending();
  messaging_request_weather();
}

/// @brief Applies the settings or shows the weather sent by the phone, or retries on KEY_TIMEOUT.
static void inbox_received_callback(DictionaryIterator* iterator, void* context) {
  MAYBE_UNUSED(context);
  LOG_INFO("Received callback.");
  log_message("Received", *iterator);
  // Read first item
  Tuple* tuple = dict_read_first(iterator);
  if (tuple == NULL) {
    LOG_WARNING("Received an empty message");
    return;
  }
  if (tuple->key == KEY_TIMEOUT) {
    messaging_weather_failed();
    return;
  }
  // For all items
  bool has_settings = false;
  while (tuple != NULL) {
    if (settings_set_field(tuple)) {
      has_settings = true;
    } else if (!weather_set_field(tuple)) {
      LOG_ERROR("Key [%d][type=%s] not recognized!", (int)tuple->key, tuple_type_to_string(tuple->type));
    }
    tuple = dict_read_next(iterator);
  }
  // Settings come in a message of their own, without weather.
  if (has_settings) {
    apply_settings();
    return;
  }
  weather_mark_updated(time(NULL));
  weather_layer_update();
  weather_save();
}

/// @brief Retries the weather update after a dropped message.
static void inbox_dropped_callback(AppMessageResult reason, void* context) {
  MAYBE_UNUSED(context);
  LOG_ERROR("Message dropped: %s", app_message_result_to_string(reason));
  messaging_weather_failed();
}

/// @brief Retries the weather update after a failed send.
static void outbox_failed_callback(DictionaryIterator* iterator, AppMessageResult reason, void* context) {
  MAYBE_UNUSED(iterator);
  MAYBE_UNUSED(context);
  LOG_ERROR("Outbox send failed: %s", app_message_result_to_string(reason));
  messaging_weather_failed();
}

/// @brief Logs that the request was sent.
static void outbox_sent_callback(DictionaryIterator* iterator, void* context) {
  MAYBE_UNUSED(iterator);
  MAYBE_UNUSED(context);
  LOG_INFO("Outbox send success!");
}

void messaging_open(void) {
  app_message_register_inbox_received(inbox_received_callback);
  app_message_register_inbox_dropped(inbox_dropped_callback);
  app_message_register_outbox_failed(outbox_failed_callback);
  app_message_register_outbox_sent(outbox_sent_callback);
  app_message_open(INBOX_SIZE, OUTBOX_SIZE);
}
