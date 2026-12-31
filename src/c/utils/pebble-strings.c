/**
 * @file pebble-strings.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The names of pebble-strings.h.
 * @date 12026-12-31
 *
 */

#include "utils/pebble-strings.h"

#include "logging.h"

char const* app_message_result_to_string(AppMessageResult app_message_result) {
  switch (app_message_result) {
    case APP_MSG_OK:
      return "APP_MSG_OK";
    case APP_MSG_SEND_TIMEOUT:
      return "APP_MSG_SEND_TIMEOUT";
    case APP_MSG_SEND_REJECTED:
      return "APP_MSG_SEND_REJECTED";
    case APP_MSG_NOT_CONNECTED:
      return "APP_MSG_NOT_CONNECTED";
    case APP_MSG_APP_NOT_RUNNING:
      return "APP_MSG_APP_NOT_RUNNING";
    case APP_MSG_INVALID_ARGS:
      return "APP_MSG_INVALID_ARGS";
    case APP_MSG_BUSY:
      return "APP_MSG_BUSY";
    case APP_MSG_BUFFER_OVERFLOW:
      return "APP_MSG_BUFFER_OVERFLOW";
    case APP_MSG_ALREADY_RELEASED:
      return "APP_MSG_ALREADY_RELEASED";
    case APP_MSG_CALLBACK_ALREADY_REGISTERED:
      return "APP_MSG_CALLBACK_ALREADY_REGISTERED";
    case APP_MSG_CALLBACK_NOT_REGISTERED:
      return "APP_MSG_CALLBACK_NOT_REGISTERED";
    case APP_MSG_OUT_OF_MEMORY:
      return "APP_MSG_OUT_OF_MEMORY";
    case APP_MSG_CLOSED:
      return "APP_MSG_CLOSED";
    case APP_MSG_INTERNAL_ERROR:
      return "APP_MSG_INTERNAL_ERROR";
    case APP_MSG_INVALID_STATE:
      return "APP_MSG_INVALID_STATE";
  }
  LOG_ERROR("Unknown AppMessage result: %d", (int)app_message_result);
  return "UNKNOWN";
}

char const* tuple_type_to_string(TupleType type) {
  switch (type) {
    case TUPLE_BYTE_ARRAY:
      return "TUPLE_BYTE_ARRAY";
    case TUPLE_CSTRING:
      return "TUPLE_CSTRING";
    case TUPLE_UINT:
      return "TUPLE_UINT";
    case TUPLE_INT:
      return "TUPLE_INT";
  }
  LOG_ERROR("Unknown tuple type: %d", (int)type);
  return "UNKNOWN";
}
