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

// Not used: nothing limits the retries of a failed send or counts timeouts yet, MAX_RETRIES of weather.c covers both.
// NOLINTNEXTLINE(readability-avoid-unconditional-preprocessor-if): the rules ask for #if 0 here.
#if 0
/// @brief How many times the weather request was retried after it failed to send.
static int s_fail_retry = 0;
/// @brief How many timeouts happened while trying to get the current weather.
static int s_timeouts = 0;
#endif

/**
 * @brief Logs each tuple of a message at debug level, with the API key masked.
 *
 * Takes a copy of the iterator, so the caller's read position stays put.
 */
static void log_message(char const* label, DictionaryIterator iterator) {
  for (Tuple* tuple = dict_read_first(&iterator); tuple != NULL; tuple = dict_read_next(&iterator)) {
    if (tuple->type != TUPLE_CSTRING) {
      LOG_DEBUG("%s: %d = %d", label, (int)tuple->key, (int)tuple->value->int32);
      continue;
    }
    char const* value = tuple->key == KEY_API_KEY ? mask_api_key(tuple->value->cstring) : tuple->value->cstring;
    LOG_DEBUG("%s: %d = %s", label, (int)tuple->key, value);
  }
}

/// @brief Writes the settings the phone needs into a weather request.
static void build_weather_request(DictionaryIterator* iterator) {
  dict_write_cstring(iterator, KEY_API_KEY, g_settings.api_key);
  dict_write_cstring(iterator, KEY_TEMPERATURE_UNIT, temperature_unit_to_string(g_settings.temperature_unit));
  dict_write_cstring(iterator, KEY_WIND_UNIT, wind_unit_to_string(g_settings.wind_unit));
  dict_write_cstring(iterator, KEY_LOG_LEVEL, log_level_to_string(g_logger.log_level()));
}

void messaging_request_weather(void) {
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

/// @brief Counts a failed update, and retries at once unless there were too many.
static void handle_failure(void) {
  weather_add_failure();
  if (weather_can_retry()) {
    messaging_request_weather();
  }
}

/// @brief Stores and shows the weather sent by the phone, or retries on KEY_TIMEOUT.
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
    //		s_timeouts++;  // Doesn't compile: s_timeouts is disabled, see above.
    handle_failure();
    /*		Doesn't compile: s_timeouts is disabled, see above.
                if(s_timeouts < 10){
                        messaging_request_weather();
                } else if(s_timeouts == 10){
                        weather_layer_set_highlighted(true);
                }
    */
    return;
  }
  // For all items
  while (tuple != NULL) {
    if (!weather_set_field(tuple)) {
      LOG_ERROR("Key [%d][type=%s] not recognized!", (int)tuple->key, tuple_type_to_string(tuple->type));
    }
    tuple = dict_read_next(iterator);
  }
  weather_mark_updated(time(NULL));
  weather_layer_update();
  // Not used: highlighting old weather was turned off.
  if (false) {
    weather_layer_set_highlighted(false);
  }

  weather_save();

  //	s_fail_retry = 0;  // Doesn't compile: s_fail_retry and s_timeouts are disabled, see above.
  //	s_timeouts = 0;
}

/// @brief Retries the weather update after a dropped message.
static void inbox_dropped_callback(AppMessageResult reason, void* context) {
  MAYBE_UNUSED(context);
  LOG_ERROR("Message dropped: %s", app_message_result_to_string(reason));
  handle_failure();
}

/// @brief Retries the weather update after a failed send.
static void outbox_failed_callback(DictionaryIterator* iterator, AppMessageResult reason, void* context) {
  MAYBE_UNUSED(iterator);
  MAYBE_UNUSED(context);
  LOG_ERROR("Outbox send failed: %s", app_message_result_to_string(reason));
  handle_failure();
  /*	Doesn't compile: s_fail_retry is disabled, see above.
          if(bluetooth_check() && (s_fail_retry < 10)){
                  s_fail_retry++;
                  messaging_request_weather();
          }
  */
}

/// @brief Logs that the request was sent.
static void outbox_sent_callback(DictionaryIterator* iterator, void* context) {
  MAYBE_UNUSED(iterator);
  MAYBE_UNUSED(context);
  LOG_INFO("Outbox send success!");
  //	s_fail_retry = 0;  // Doesn't compile: s_fail_retry is disabled, see above.
}

void messaging_open(void) {
  app_message_register_inbox_received(inbox_received_callback);
  app_message_register_inbox_dropped(inbox_dropped_callback);
  app_message_register_outbox_failed(outbox_failed_callback);
  app_message_register_outbox_sent(outbox_sent_callback);
  app_message_open(INBOX_SIZE, OUTBOX_SIZE);
}
