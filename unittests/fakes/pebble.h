/**
 * @file pebble.h
 * @author SheyDenis@users.noreply.github.com
 * @brief The SDK's pebble.h, made to build on the host, and the state of the mocks in fakes/pebble.c. Each test implements
 * app_log().
 *
 */

#ifndef YAWW_FAKE_PEBBLE_H_
#define YAWW_FAKE_PEBBLE_H_

#pragma GCC system_header

#include <time.h>

// The SDK declares its own struct tm and time functions, which clash with the host's. Renamed, the sources and the tests use
// the host's: the SDK's struct tm is smaller, so the host's mktime() would write past it.
/// @brief Renames the SDK's tm.
#define tm sdk_tm
/// @brief Renames the SDK's strftime.
#define strftime sdk_strftime
/// @brief Renames the SDK's localtime.
#define localtime sdk_localtime
/// @brief Renames the SDK's gmtime.
#define gmtime sdk_gmtime
/// @brief Renames the SDK's mktime.
#define mktime sdk_mktime
#include_next <pebble.h>
#undef tm
#undef strftime
#undef localtime
#undef gmtime
#undef mktime
// The SDK turns it into an error, but the tests' app_log() needs it.
#undef vsnprintf

/// @brief The most children a fake layer holds.
#define FAKE_MAX_CHILDREN 8

/// @brief A layer, which tests may look into.
struct Layer {
  GRect frame;                                ///< @brief Its place in the parent.
  struct Layer* children[FAKE_MAX_CHILDREN];  ///< @brief Its children, in the order added.
  size_t child_count;                         ///< @brief How many children there are.
  LayerUpdateProc update_proc;                ///< @brief Draws it.
};

/// @brief A text layer. Its Layer comes first, so a test can cast that back to the TextLayer.
struct TextLayer {
  Layer layer;               ///< @brief The layer itself.
  char const* text;          ///< @brief The text, not copied, as in the SDK.
  GColor background;         ///< @brief Background color.
  GColor color;              ///< @brief Text color.
  GFont font;                ///< @brief Font, here its key.
  GTextAlignment alignment;  ///< @brief Alignment.
};

/// @brief The fake window.
struct Window {
  Layer* root;              ///< @brief The layer of the whole display.
  GColor background;        ///< @brief Background color.
  WindowHandlers handlers;  ///< @brief Its handlers.
};

extern bool fake_24h_style;     ///< @brief What clock_is_24h_style() returns.
extern bool fake_connected;     ///< @brief What bluetooth_connection_service_peek() returns.
extern int fake_short_pulses;   ///< @brief Short vibrations so far.
extern int fake_double_pulses;  ///< @brief Double vibrations so far.
extern int fake_long_pulses;    ///< @brief Long vibrations so far.
extern int fake_live_layers;    ///< @brief Layers created and not destroyed.
extern int fake_filled_rects;   ///< @brief Rectangles drawn so far.

extern AppMessageInboxReceived fake_inbox_received;  ///< @brief The registered callback.
extern AppMessageInboxDropped fake_inbox_dropped;    ///< @brief The registered callback.
extern AppMessageOutboxSent fake_outbox_sent;        ///< @brief The registered callback.
extern AppMessageOutboxFailed fake_outbox_failed;    ///< @brief The registered callback.
extern DictionaryIterator fake_outbox;               ///< @brief The last message begun.
extern AppMessageResult fake_outbox_result;          ///< @brief What app_message_outbox_begin() returns.
extern int fake_sends;                               ///< @brief Messages sent so far.
extern Window* fake_window;                          ///< @brief The last window created.

/// @brief Empties the persistent storage and resets the fake_* variables, apart from fake_live_layers.
void fake_reset(void);

#endif  // YAWW_FAKE_PEBBLE_H_
