/**
 * @file pebble.c
 * @author SheyDenis@users.noreply.github.com
 * @brief Mocks of the SDK's functions.
 * @date 12026-12-31
 *
 */

#include "utils/attributes.h"

#include <pebble.h>

#include <stdlib.h>

/// @brief Sizes of the fake storage.
enum {
  STORE_SIZE = 8,     ///< @brief The most keys.
  VALUE_SIZE = 128,   ///< @brief The longest value.
  OUTBOX_SIZE = 256,  ///< @brief The size of the outbox.
};

/// @brief The SDK's opaque dictionary, as serialized: the number of tuples, then the tuples.
struct Dictionary {
  uint8_t count;   ///< @brief How many tuples there are.
  uint8_t head[];  ///< @brief The tuples.
};

/// @brief A stored value.
struct Entry {
  uint32_t key;              ///< @brief Its key.
  size_t size;               ///< @brief Its size, 0 while the entry is free.
  uint8_t data[VALUE_SIZE];  ///< @brief The value.
};

/// @brief The persistent storage.
static struct Entry s_store[STORE_SIZE];
/// @brief The storage of fake_outbox.
static uint8_t s_outbox[OUTBOX_SIZE];

bool fake_24h_style = true;
bool fake_connected = true;
int fake_short_pulses = 0;
int fake_double_pulses = 0;
int fake_long_pulses = 0;
int fake_live_layers = 0;
int fake_filled_rects = 0;
AppMessageInboxReceived fake_inbox_received = NULL;
AppMessageInboxDropped fake_inbox_dropped = NULL;
AppMessageOutboxSent fake_outbox_sent = NULL;
AppMessageOutboxFailed fake_outbox_failed = NULL;
DictionaryIterator fake_outbox;
AppMessageResult fake_outbox_result = APP_MSG_OK;
int fake_sends = 0;
Window* fake_window = NULL;

void fake_reset(void) {
  memset(s_store, 0, sizeof(s_store));
  fake_24h_style = true;
  fake_connected = true;
  fake_short_pulses = 0;
  fake_double_pulses = 0;
  fake_long_pulses = 0;
  fake_filled_rects = 0;
  memset(&fake_outbox, 0, sizeof(fake_outbox));
  fake_outbox_result = APP_MSG_OK;
  fake_sends = 0;
}

/// @brief The entry of `key`, or else a free one. Aborts if there is neither.
static struct Entry* find_entry(uint32_t key) {
  for (size_t i = 0; i < STORE_SIZE; ++i) {
    if (s_store[i].size == 0 || s_store[i].key == key) {
      return &s_store[i];
    }
  }
  abort();
}

/// @brief Whether `key` was written.
bool persist_exists(uint32_t key) {
  return find_entry(key)->size != 0;
}

/// @brief Reads up to `size` bytes, returns how many.
int persist_read_data(uint32_t key, void* buffer, size_t size) {
  struct Entry const* entry = find_entry(key);
  size_t const length = entry->size < size ? entry->size : size;
  memcpy(buffer, entry->data, length);
  return (int)length;
}

/// @brief Reads a string, truncated to `size`, returns its size.
int persist_read_string(uint32_t key, char* buffer, size_t size) {
  int const length = persist_read_data(key, buffer, size);
  if (length > 0) {
    buffer[length - 1] = '\0';
  }
  return length;
}

/// @brief Reads a bool.
bool persist_read_bool(uint32_t key) {
  bool value = false;
  persist_read_data(key, &value, sizeof(value));
  return value;
}

/// @brief Writes bytes.
int persist_write_data(uint32_t key, void const* data, size_t size) {
  struct Entry* entry = find_entry(key);
  if (size > VALUE_SIZE) {
    abort();
  }
  entry->key = key;
  entry->size = size;
  memcpy(entry->data, data, size);
  return (int)size;
}

/// @brief Writes a string.
int persist_write_string(uint32_t key, char const* text) {
  return persist_write_data(key, text, strlen(text) + 1);
}

/// @brief Writes a bool.
status_t persist_write_bool(uint32_t key, bool value) {
  return persist_write_data(key, &value, sizeof(value));
}

/// @brief Returns `key`.
GFont fonts_get_system_font(char const* key) {
  return (GFont)(uintptr_t)key;
}

/// @brief A new layer.
Layer* layer_create(GRect frame) {
  Layer* layer = calloc(1, sizeof(*layer));
  layer->frame = frame;
  ++fake_live_layers;
  return layer;
}

/// @brief Frees a layer.
void layer_destroy(Layer* layer) {
  --fake_live_layers;
  free(layer);
}

/// @brief Adds `child` to `parent`.
void layer_add_child(Layer* parent, Layer* child) {
  if (parent->child_count == FAKE_MAX_CHILDREN) {
    abort();
  }
  parent->children[parent->child_count++] = child;
}

/// @brief Sets what draws the layer.
void layer_set_update_proc(Layer* layer, LayerUpdateProc update_proc) {
  layer->update_proc = update_proc;
}

/// @brief Does nothing: the fill color isn't recorded.
void graphics_context_set_fill_color(GContext* ctx, GColor color) {
  MAYBE_UNUSED(ctx);
  MAYBE_UNUSED(color);
}

/// @brief Counts into fake_filled_rects.
void graphics_fill_rect(GContext* ctx, GRect rect, uint16_t corner_radius, GCornerMask corner_mask) {
  MAYBE_UNUSED(ctx);
  MAYBE_UNUSED(rect);
  MAYBE_UNUSED(corner_radius);
  MAYBE_UNUSED(corner_mask);
  ++fake_filled_rects;
}

/// @brief A new text layer.
TextLayer* text_layer_create(GRect frame) {
  TextLayer* text_layer = calloc(1, sizeof(*text_layer));
  text_layer->layer.frame = frame;
  text_layer->background = GColorWhite;
  text_layer->color = GColorBlack;
  ++fake_live_layers;
  return text_layer;
}

/// @brief Frees a text layer.
void text_layer_destroy(TextLayer* text_layer) {
  --fake_live_layers;
  free(text_layer);
}

/// @brief The text layer's Layer.
Layer* text_layer_get_layer(TextLayer* text_layer) {
  return &text_layer->layer;
}

/// @brief Sets the text.
void text_layer_set_text(TextLayer* text_layer, char const* text) {
  text_layer->text = text;
}

/// @brief Sets the background color.
void text_layer_set_background_color(TextLayer* text_layer, GColor color) {
  text_layer->background = color;
}

/// @brief Sets the text color.
void text_layer_set_text_color(TextLayer* text_layer, GColor color) {
  text_layer->color = color;
}

/// @brief Sets the font.
void text_layer_set_font(TextLayer* text_layer, GFont font) {
  text_layer->font = font;
}

/// @brief Sets the alignment.
void text_layer_set_text_alignment(TextLayer* text_layer, GTextAlignment alignment) {
  text_layer->alignment = alignment;
}

/// @brief Whether the watch is set to the 24 hour clock: fake_24h_style.
bool clock_is_24h_style(void) {
  return fake_24h_style;
}

/// @brief Counts into fake_short_pulses.
void vibes_short_pulse(void) {
  ++fake_short_pulses;
}

/// @brief Counts into fake_double_pulses.
void vibes_double_pulse(void) {
  ++fake_double_pulses;
}

/// @brief Counts into fake_long_pulses.
void vibes_long_pulse(void) {
  ++fake_long_pulses;
}

/// @brief Returns fake_connected.
bool bluetooth_connection_service_peek(void) {
  return fake_connected;
}

/// @brief Starts an empty dictionary in `buffer`.
DictionaryResult dict_write_begin(DictionaryIterator* iterator, uint8_t* buffer, uint16_t size) {
  if (size < sizeof(struct Dictionary)) {
    return DICT_NOT_ENOUGH_STORAGE;
  }
  iterator->dictionary = (Dictionary*)(void*)buffer;
  iterator->dictionary->count = 0;
  iterator->cursor = (Tuple*)(void*)iterator->dictionary->head;
  iterator->end = buffer + size;
  return DICT_OK;
}

/// @brief Appends a copy of `length` bytes as a tuple.
static DictionaryResult write_tuple(DictionaryIterator* iterator, uint32_t key, TupleType type, void const* data, size_t length) {
  uint8_t* const next = (uint8_t*)iterator->cursor + sizeof(Tuple) + length;
  if (next > (uint8_t const*)iterator->end) {
    return DICT_NOT_ENOUGH_STORAGE;
  }
  Tuple* tuple = iterator->cursor;
  tuple->key = key;
  tuple->type = type;
  tuple->length = (uint16_t)length;
  memcpy(tuple->value->data, data, length);
  ++iterator->dictionary->count;
  iterator->cursor = (Tuple*)(void*)next;
  return DICT_OK;
}

/// @brief Appends a string.
DictionaryResult dict_write_cstring(DictionaryIterator* iterator, uint32_t key, char const* text) {
  return write_tuple(iterator, key, TUPLE_CSTRING, text, strlen(text) + 1);
}

/// @brief Appends a number.
DictionaryResult dict_write_int32(DictionaryIterator* iterator, uint32_t key, int32_t value) {
  return write_tuple(iterator, key, TUPLE_INT, &value, sizeof(value));
}

/// @brief Ends the dictionary, returns its size.
uint32_t dict_write_end(DictionaryIterator* iterator) {
  iterator->end = iterator->cursor;
  return (uint32_t)((uint8_t const*)iterator->end - (uint8_t const*)iterator->dictionary);
}

/// @brief The first value, or NULL.
Tuple* dict_read_first(DictionaryIterator* iterator) {
  iterator->cursor = (Tuple*)(void*)iterator->dictionary->head;
  return dict_read_next(iterator);
}

/// @brief The next value, or NULL after the last one.
Tuple* dict_read_next(DictionaryIterator* iterator) {
  Tuple* const tuple = iterator->cursor;
  if ((void const*)tuple >= iterator->end) {
    return NULL;
  }
  iterator->cursor = (Tuple*)(void*)((uint8_t*)tuple + sizeof(Tuple) + tuple->length);
  return tuple;
}

/// @brief Sets fake_inbox_received, returns the previous one.
AppMessageInboxReceived app_message_register_inbox_received(AppMessageInboxReceived callback) {
  AppMessageInboxReceived const previous = fake_inbox_received;
  fake_inbox_received = callback;
  return previous;
}

/// @brief Sets fake_inbox_dropped, returns the previous one.
AppMessageInboxDropped app_message_register_inbox_dropped(AppMessageInboxDropped callback) {
  AppMessageInboxDropped const previous = fake_inbox_dropped;
  fake_inbox_dropped = callback;
  return previous;
}

/// @brief Sets fake_outbox_sent, returns the previous one.
AppMessageOutboxSent app_message_register_outbox_sent(AppMessageOutboxSent callback) {
  AppMessageOutboxSent const previous = fake_outbox_sent;
  fake_outbox_sent = callback;
  return previous;
}

/// @brief Sets fake_outbox_failed, returns the previous one.
AppMessageOutboxFailed app_message_register_outbox_failed(AppMessageOutboxFailed callback) {
  AppMessageOutboxFailed const previous = fake_outbox_failed;
  fake_outbox_failed = callback;
  return previous;
}

/// @brief The largest inbox.
uint32_t app_message_inbox_size_maximum(void) {
  return 1;
}

/// @brief The largest outbox.
uint32_t app_message_outbox_size_maximum(void) {
  return 1;
}

/// @brief Does nothing.
AppMessageResult app_message_open(uint32_t inbox_size, uint32_t outbox_size) {
  MAYBE_UNUSED(inbox_size);
  MAYBE_UNUSED(outbox_size);
  return APP_MSG_OK;
}

/// @brief Starts an empty fake_outbox and returns fake_outbox_result.
AppMessageResult app_message_outbox_begin(DictionaryIterator** iterator) {
  dict_write_begin(&fake_outbox, s_outbox, sizeof(s_outbox));
  *iterator = &fake_outbox;
  return fake_outbox_result;
}

/// @brief Ends fake_outbox and counts into fake_sends.
AppMessageResult app_message_outbox_send(void) {
  dict_write_end(&fake_outbox);
  ++fake_sends;
  return APP_MSG_OK;
}

/// @brief A new window, also kept in fake_window.
Window* window_create(void) {
  fake_window = calloc(1, sizeof(*fake_window));
  fake_window->root = layer_create(GRect(0, 0, PBL_DISPLAY_WIDTH, PBL_DISPLAY_HEIGHT));
  return fake_window;
}

/// @brief Unloads and frees a window.
void window_destroy(Window* window) {
  window->handlers.unload(window);
  layer_destroy(window->root);
  free(window);
}

/// @brief The window's root layer.
Layer* window_get_root_layer(Window const* window) {
  return window->root;
}

/// @brief Sets the background color.
void window_set_background_color(Window* window, GColor color) {
  window->background = color;
}

/// @brief Sets the handlers.
void window_set_window_handlers(Window* window, WindowHandlers handlers) {
  window->handlers = handlers;
}

/// @brief Loads the window.
void window_stack_push(Window* window, bool animated) {
  MAYBE_UNUSED(animated);
  window->handlers.load(window);
}
