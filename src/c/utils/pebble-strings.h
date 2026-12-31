/**
 * @file pebble-strings.h
 * @author SheyDenis@users.noreply.github.com
 * @brief The names of pebble.h's enums, for logging.
 * @date 12026-12-31
 *
 */

#ifndef YAWW_PEBBLE_STRINGS_H_
#define YAWW_PEBBLE_STRINGS_H_

#include <pebble.h>

/// @brief The enumerator's name, e.g. "APP_MSG_BUSY".
char const* app_message_result_to_string(AppMessageResult result);

/// @brief The enumerator's name, e.g. "TUPLE_CSTRING".
char const* tuple_type_to_string(TupleType type);

#endif  // YAWW_PEBBLE_STRINGS_H_
