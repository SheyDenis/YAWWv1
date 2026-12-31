/**
 * @file pebble.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The fakes of fakes/pebble.h.
 * @date 12026-12-31
 *
 */

#include <pebble.h>

#include <stdlib.h>

/// @brief Sizes of the fake storage.
enum {
  STORE_SIZE = 8,    ///< @brief The most keys.
  VALUE_SIZE = 128,  ///< @brief The longest value.
};

/// @brief A stored value.
struct Entry {
  uint32_t key;              ///< @brief Its key.
  size_t size;               ///< @brief Its size, 0 while the entry is free.
  uint8_t data[VALUE_SIZE];  ///< @brief The value.
};

/// @brief The persistent storage.
static struct Entry s_store[STORE_SIZE];

bool fake_24h_style = true;
bool fake_connected = true;
int fake_short_pulses = 0;
int fake_double_pulses = 0;
int fake_live_layers = 0;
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

bool persist_exists(uint32_t key) {
  return find_entry(key)->size != 0;
}

int persist_read_data(uint32_t key, void* buffer, size_t size) {
  struct Entry const* entry = find_entry(key);
  size_t const length = entry->size < size ? entry->size : size;
  memcpy(buffer, entry->data, length);
  return (int)length;
}

int persist_read_string(uint32_t key, char* buffer, size_t size) {
  int const length = persist_read_data(key, buffer, size);
  if (length > 0) {
    buffer[length - 1] = '\0';
  }
  return length;
}

bool persist_read_bool(uint32_t key) {
  bool value = false;
  persist_read_data(key, &value, sizeof(value));
  return value;
}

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

int persist_write_string(uint32_t key, char const* text) {
  return persist_write_data(key, text, strlen(text) + 1);
}

int persist_write_bool(uint32_t key, bool value) {
  return persist_write_data(key, &value, sizeof(value));
}

GFont fonts_get_system_font(char const* key) {
  return key;
}

Layer* layer_create(GRect frame) {
  Layer* layer = calloc(1, sizeof(*layer));
  layer->frame = frame;
  ++fake_live_layers;
  return layer;
}

void layer_destroy(Layer* layer) {
  --fake_live_layers;
  free(layer);
}

void layer_add_child(Layer* parent, Layer* child) {
  if (parent->child_count == FAKE_MAX_CHILDREN) {
    abort();
  }
  parent->children[parent->child_count++] = child;
}

TextLayer* text_layer_create(GRect frame) {
  TextLayer* text_layer = calloc(1, sizeof(*text_layer));
  text_layer->layer.frame = frame;
  text_layer->background = GColorWhite;
  text_layer->color = GColorBlack;
  ++fake_live_layers;
  return text_layer;
}

void text_layer_destroy(TextLayer* text_layer) {
  --fake_live_layers;
  free(text_layer);
}

Layer* text_layer_get_layer(TextLayer* text_layer) {
  return &text_layer->layer;
}

void text_layer_set_text(TextLayer* text_layer, char const* text) {
  text_layer->text = text;
}

void text_layer_set_background_color(TextLayer* text_layer, GColor color) {
  text_layer->background = color;
}

void text_layer_set_text_color(TextLayer* text_layer, GColor color) {
  text_layer->color = color;
}

void text_layer_set_font(TextLayer* text_layer, GFont font) {
  text_layer->font = font;
}

void text_layer_set_text_alignment(TextLayer* text_layer, GTextAlignment alignment) {
  text_layer->alignment = alignment;
}

bool clock_is_24h_style(void) {
  return fake_24h_style;
}

void vibes_short_pulse(void) {
  ++fake_short_pulses;
}

void vibes_double_pulse(void) {
  ++fake_double_pulses;
}

bool bluetooth_connection_service_peek(void) {
  return fake_connected;
}

Tuple* dict_read_first(DictionaryIterator* iterator) {
  iterator->next = 0;
  return dict_read_next(iterator);
}

Tuple* dict_read_next(DictionaryIterator* iterator) {
  return iterator->next < iterator->count ? &iterator->tuples[iterator->next++] : NULL;
}

void dict_write_cstring(DictionaryIterator* iterator, uint32_t key, char const* text) {
  if (iterator->count == FAKE_MAX_TUPLES) {
    abort();
  }
  Tuple* tuple = &iterator->tuples[iterator->count++];
  tuple->key = key;
  tuple->type = TUPLE_CSTRING;
  tuple->value->cstring = text;
}

void dict_write_end(DictionaryIterator* iterator) {
  (void)iterator;
}

void app_message_register_inbox_received(AppMessageInboxReceived callback) {
  fake_inbox_received = callback;
}

void app_message_register_inbox_dropped(AppMessageInboxDropped callback) {
  fake_inbox_dropped = callback;
}

void app_message_register_outbox_sent(AppMessageOutboxSent callback) {
  fake_outbox_sent = callback;
}

void app_message_register_outbox_failed(AppMessageOutboxFailed callback) {
  fake_outbox_failed = callback;
}

uint32_t app_message_inbox_size_maximum(void) {
  return 1;
}

uint32_t app_message_outbox_size_maximum(void) {
  return 1;
}

void app_message_open(uint32_t inbox_size, uint32_t outbox_size) {
  (void)inbox_size;
  (void)outbox_size;
}

AppMessageResult app_message_outbox_begin(DictionaryIterator** iterator) {
  memset(&fake_outbox, 0, sizeof(fake_outbox));
  *iterator = &fake_outbox;
  return fake_outbox_result;
}

void app_message_outbox_send(void) {
  ++fake_sends;
}

Window* window_create(void) {
  fake_window = calloc(1, sizeof(*fake_window));
  fake_window->root = layer_create(GRect(0, 0, PBL_DISPLAY_WIDTH, PBL_DISPLAY_HEIGHT));
  return fake_window;
}

void window_destroy(Window* window) {
  window->handlers.unload(window);
  layer_destroy(window->root);
  free(window);
}

Layer* window_get_root_layer(Window const* window) {
  return window->root;
}

void window_set_background_color(Window* window, GColor color) {
  window->background = color;
}

void window_set_window_handlers(Window* window, WindowHandlers handlers) {
  window->handlers = handlers;
}

void window_stack_push(Window* window, bool animated) {
  (void)animated;
  window->handlers.load(window);
}
