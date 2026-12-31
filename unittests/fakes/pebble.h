/**
 * @file pebble.h
 * @author SheyDenis@users.noreply.github.com
 * @brief The parts of the SDK's pebble.h that the unit tested sources use. fakes/pebble.c implements them, apart from app_log(),
 * which each test does.
 *
 */

#ifndef YAWW_FAKE_PEBBLE_H_
#define YAWW_FAKE_PEBBLE_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

/// @brief The SDK's log levels.
typedef enum {
  APP_LOG_LEVEL_ERROR = 1,            ///< @brief Errors.
  APP_LOG_LEVEL_WARNING = 50,         ///< @brief Warnings.
  APP_LOG_LEVEL_INFO = 100,           ///< @brief Info.
  APP_LOG_LEVEL_DEBUG = 200,          ///< @brief Debug.
  APP_LOG_LEVEL_DEBUG_VERBOSE = 255,  ///< @brief Verbose debug.
} AppLogLevel;

/// @brief The SDK's printf style logging, implemented by each test.
void app_log(uint8_t log_level, char const* src_filename, int src_line_number, char const* fmt, ...);

/// @brief Seconds in a minute.
#define SECONDS_PER_MINUTE 60
/// @brief Seconds in an hour.
#define SECONDS_PER_HOUR 3600
/// @brief Seconds in a day.
#define SECONDS_PER_DAY 86400

/// @brief A position.
typedef struct {
  int16_t x;  ///< @brief Left edge.
  int16_t y;  ///< @brief Top edge.
} GPoint;

/// @brief A size.
typedef struct {
  int16_t w;  ///< @brief Width.
  int16_t h;  ///< @brief Height.
} GSize;

/// @brief A rectangle.
typedef struct {
  GPoint origin;  ///< @brief Top left corner.
  GSize size;     ///< @brief Size.
} GRect;

/// @brief A GRect from its position and size.
#define GRect(x, y, w, h) ((GRect){{(x), (y)}, {(w), (h)}})

/// @brief A color.
typedef struct {
  uint8_t argb;  ///< @brief The SDK's encoding.
} GColor;

/// @brief Black.
#define GColorBlack ((GColor){0xC0})
/// @brief White.
#define GColorWhite ((GColor){0xFF})
/// @brief Transparent.
#define GColorClear ((GColor){0x00})

/// @brief A font, here its key.
typedef char const* GFont;

/// @brief Font of the Bluetooth status and the condition.
#define FONT_KEY_GOTHIC_14_BOLD "GOTHIC_14_BOLD"
/// @brief The small font.
#define FONT_KEY_GOTHIC_14 "GOTHIC_14"
/// @brief The small font of large displays.
#define FONT_KEY_GOTHIC_18 "GOTHIC_18"
/// @brief The bold small font of large displays.
#define FONT_KEY_GOTHIC_18_BOLD "GOTHIC_18_BOLD"
/// @brief Font of the time on large displays.
#define FONT_KEY_BITHAM_42_BOLD "BITHAM_42_BOLD"
/// @brief Font of the time.
#define FONT_KEY_BITHAM_30_BLACK "BITHAM_30_BLACK"
/// @brief Font of temperatures below zero.
#define FONT_KEY_GOTHIC_28 "GOTHIC_28"
/// @brief Font of the other temperatures.
#define FONT_KEY_GOTHIC_28_BOLD "GOTHIC_28_BOLD"

/// @brief Returns `key`.
GFont fonts_get_system_font(char const* key);

/// @brief Where text is aligned.
typedef enum {
  GTextAlignmentLeft,    ///< @brief Left.
  GTextAlignmentCenter,  ///< @brief Center.
  GTextAlignmentRight,   ///< @brief Right.
} GTextAlignment;

/// @brief The most children a fake layer holds.
#define FAKE_MAX_CHILDREN 8

/// @brief A layer, which tests may look into.
typedef struct Layer {
  GRect frame;                                ///< @brief Its place in the parent.
  struct Layer* children[FAKE_MAX_CHILDREN];  ///< @brief Its children, in the order added.
  size_t child_count;                         ///< @brief How many children there are.
} Layer;

/// @brief A text layer. Its Layer comes first, so a test can cast that back to the TextLayer.
typedef struct {
  Layer layer;               ///< @brief The layer itself.
  char const* text;          ///< @brief The text, not copied, as in the SDK.
  GColor background;         ///< @brief Background color.
  GColor color;              ///< @brief Text color.
  GFont font;                ///< @brief Font.
  GTextAlignment alignment;  ///< @brief Alignment.
} TextLayer;

/// @brief A new layer.
Layer* layer_create(GRect frame);
/// @brief Frees a layer.
void layer_destroy(Layer* layer);
/// @brief Adds `child` to `parent`.
void layer_add_child(Layer* parent, Layer* child);
/// @brief A new text layer.
TextLayer* text_layer_create(GRect frame);
/// @brief Frees a text layer.
void text_layer_destroy(TextLayer* text_layer);
/// @brief The text layer's Layer.
Layer* text_layer_get_layer(TextLayer* text_layer);
/// @brief Sets the text.
void text_layer_set_text(TextLayer* text_layer, char const* text);
/// @brief Sets the background color.
void text_layer_set_background_color(TextLayer* text_layer, GColor color);
/// @brief Sets the text color.
void text_layer_set_text_color(TextLayer* text_layer, GColor color);
/// @brief Sets the font.
void text_layer_set_font(TextLayer* text_layer, GFont font);
/// @brief Sets the alignment.
void text_layer_set_text_alignment(TextLayer* text_layer, GTextAlignment alignment);

/// @brief The battery's state.
typedef struct {
  uint8_t charge_percent;  ///< @brief Charge, in percent.
  bool is_charging;        ///< @brief Whether it is charging.
} BatteryChargeState;

/// @brief APP_LOG() of the SDK.
#define APP_LOG(level, ...) app_log((level), __FILE__, __LINE__, __VA_ARGS__)

/// @brief The type of a message's value.
typedef enum {
  TUPLE_BYTE_ARRAY,  ///< @brief Bytes.
  TUPLE_CSTRING,     ///< @brief A string.
  TUPLE_UINT,        ///< @brief An unsigned number.
  TUPLE_INT,         ///< @brief A signed number.
} TupleType;

/// @brief A value of a message.
typedef struct {
  uint32_t key;    ///< @brief The message key.
  TupleType type;  ///< @brief The value's type.

  /// @brief The value.
  union {
    char const* cstring;  ///< @brief As a string.
    int32_t int32;        ///< @brief As a number.
  } value[1];             ///< @brief An array, to be read with `->` as in the SDK.
} Tuple;

/// @brief The most values a fake message holds.
#define FAKE_MAX_TUPLES 8

/// @brief A message and the read position in it.
typedef struct {
  Tuple tuples[FAKE_MAX_TUPLES];  ///< @brief Its values.
  size_t count;                   ///< @brief How many values there are.
  size_t next;                    ///< @brief The value dict_read_next() returns.
} DictionaryIterator;

/// @brief The first value, or NULL.
Tuple* dict_read_first(DictionaryIterator* iterator);
/// @brief The next value, or NULL after the last one.
Tuple* dict_read_next(DictionaryIterator* iterator);
/// @brief Appends a string, not copied.
void dict_write_cstring(DictionaryIterator* iterator, uint32_t key, char const* text);
/// @brief Does nothing: fake messages need no ending.
void dict_write_end(DictionaryIterator* iterator);

/// @brief The SDK's AppMessage results.
typedef enum {
  APP_MSG_OK = 0,                                 ///< @brief Success.
  APP_MSG_SEND_TIMEOUT = 1 << 1,                  ///< @brief Not acknowledged in time.
  APP_MSG_SEND_REJECTED = 1 << 2,                 ///< @brief Rejected by the other end.
  APP_MSG_NOT_CONNECTED = 1 << 3,                 ///< @brief No connection.
  APP_MSG_APP_NOT_RUNNING = 1 << 4,               ///< @brief The other end isn't running.
  APP_MSG_INVALID_ARGS = 1 << 5,                  ///< @brief Invalid arguments.
  APP_MSG_BUSY = 1 << 6,                          ///< @brief A message is in flight.
  APP_MSG_BUFFER_OVERFLOW = 1 << 7,               ///< @brief The buffer is too small.
  APP_MSG_ALREADY_RELEASED = 1 << 9,              ///< @brief Already released.
  APP_MSG_CALLBACK_ALREADY_REGISTERED = 1 << 10,  ///< @brief Callback already registered.
  APP_MSG_CALLBACK_NOT_REGISTERED = 1 << 11,      ///< @brief Callback not registered.
  APP_MSG_OUT_OF_MEMORY = 1 << 12,                ///< @brief Out of memory.
  APP_MSG_CLOSED = 1 << 13,                       ///< @brief Not open.
  APP_MSG_INTERNAL_ERROR = 1 << 14,               ///< @brief Internal error.
  APP_MSG_INVALID_STATE = 1 << 15,                ///< @brief Wrong state.
} AppMessageResult;

/// @brief Called with a received message.
typedef void (*AppMessageInboxReceived)(DictionaryIterator* iterator, void* context);
/// @brief Called when a received message is dropped.
typedef void (*AppMessageInboxDropped)(AppMessageResult reason, void* context);
/// @brief Called when a message was sent.
typedef void (*AppMessageOutboxSent)(DictionaryIterator* iterator, void* context);
/// @brief Called when sending failed.
typedef void (*AppMessageOutboxFailed)(DictionaryIterator* iterator, AppMessageResult reason, void* context);

/// @brief Sets fake_inbox_received.
void app_message_register_inbox_received(AppMessageInboxReceived callback);
/// @brief Sets fake_inbox_dropped.
void app_message_register_inbox_dropped(AppMessageInboxDropped callback);
/// @brief Sets fake_outbox_sent.
void app_message_register_outbox_sent(AppMessageOutboxSent callback);
/// @brief Sets fake_outbox_failed.
void app_message_register_outbox_failed(AppMessageOutboxFailed callback);
/// @brief The largest inbox.
uint32_t app_message_inbox_size_maximum(void);
/// @brief The largest outbox.
uint32_t app_message_outbox_size_maximum(void);
/// @brief Does nothing.
void app_message_open(uint32_t inbox_size, uint32_t outbox_size);
/// @brief Empties fake_outbox and returns fake_outbox_result.
AppMessageResult app_message_outbox_begin(DictionaryIterator** iterator);
/// @brief Counts into fake_sends.
void app_message_outbox_send(void);

/// @brief A window.
typedef struct Window Window;

/// @brief What a window calls.
typedef struct {
  void (*load)(Window* window);    ///< @brief When it is shown first.
  void (*unload)(Window* window);  ///< @brief When it goes away.
} WindowHandlers;

/// @brief The fake window.
struct Window {
  Layer* root;              ///< @brief The layer of the whole display.
  GColor background;        ///< @brief Background color.
  WindowHandlers handlers;  ///< @brief Its handlers.
};

/// @brief A new window, also kept in fake_window.
Window* window_create(void);
/// @brief Unloads and frees a window.
void window_destroy(Window* window);
/// @brief The window's root layer.
Layer* window_get_root_layer(Window const* window);
/// @brief Sets the background color.
void window_set_background_color(Window* window, GColor color);
/// @brief Sets the handlers.
void window_set_window_handlers(Window* window, WindowHandlers handlers);
/// @brief Loads the window.
void window_stack_push(Window* window, bool animated);

/// @brief Whether `key` was written.
bool persist_exists(uint32_t key);
/// @brief Reads up to `size` bytes, returns how many.
int persist_read_data(uint32_t key, void* buffer, size_t size);
/// @brief Reads a string, truncated to `size`, returns its size.
int persist_read_string(uint32_t key, char* buffer, size_t size);
/// @brief Reads a bool.
bool persist_read_bool(uint32_t key);
/// @brief Writes bytes.
int persist_write_data(uint32_t key, void const* data, size_t size);
/// @brief Writes a string.
int persist_write_string(uint32_t key, char const* text);
/// @brief Writes a bool.
int persist_write_bool(uint32_t key, bool value);

/// @brief Whether the watch is set to the 24 hour clock: fake_24h_style.
bool clock_is_24h_style(void);
/// @brief Counts into fake_short_pulses.
void vibes_short_pulse(void);
/// @brief Counts into fake_double_pulses.
void vibes_double_pulse(void);
/// @brief Returns fake_connected.
bool bluetooth_connection_service_peek(void);

extern bool fake_24h_style;     ///< @brief What clock_is_24h_style() returns.
extern bool fake_connected;     ///< @brief What bluetooth_connection_service_peek() returns.
extern int fake_short_pulses;   ///< @brief Short vibrations so far.
extern int fake_double_pulses;  ///< @brief Double vibrations so far.
extern int fake_live_layers;    ///< @brief Layers created and not destroyed.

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
