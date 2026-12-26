#include "logging.h"
#include "settings.h"
#include "utils/attributes.h"

#include <pebble.h>
#define DEBUG 0
#define KEY_SUNRISE 0
#define KEY_SUNSET 1
#define KEY_TEMPERATURE 2
#define KEY_MAX 3
#define KEY_MIN 4
#define KEY_WIND 5
#define KEY_HUMIDITY 6
#define KEY_CLOUDS 7
#define KEY_CONDITION 10
#define KEY_API_KEY 11
#define KEY_TEMPERATURE_UNIT 12
#define KEY_WIND_UNIT 13
#define KEY_LOG_LEVEL 14
#define KEY_WUPDATED_TIME_STRING 20
#define KEY_CONNECTION_STATUS 21
#define KEY_DATA 30
#define KEY_TIMEOUT 99

enum {
  DAYS_PER_WEEK = 7,
  DECIMAL_BASE = 10,
  MAX_RETRIES = 10,
  // Text buffer sizes
  BATTERY_BUFFER_SIZE = 6,
  TIME_BUFFER_SIZE = 6,
  SUN_TIME_BUFFER_SIZE = 8,
  SUN_TIMES_BUFFER_SIZE = 16,
  DATE_BUFFER_SIZE = 18,
  WHC_BUFFER_SIZE = 24,
  HIGH_LOW_BUFFER_SIZE = 26,
  CONDITION_BUFFER_SIZE = 15,
  CALENDAR_BUFFER_SIZE = 9,
  // Positions of the second week in a calendar day's text
  CALENDAR_SECOND_NEWLINE = 5,
  CALENDAR_SECOND_TENS = 6,
  CALENDAR_SECOND_ONES = 7,
  // app_log() truncates long messages
  LOG_CHUNK_SIZE = 80,
};

static Window* s_main_window;                            // Main window
static TextLayer* s_bt_status_layer;                     // BT status layer
static TextLayer* s_battery_status_layer;                // Battery status layer
static TextLayer* s_time_layer;                          // Time layer
static TextLayer* s_sun_times_layer;                     // Sunrise and sunset layer
static TextLayer* s_today_date_layer;                    // Date layer
static TextLayer* s_today_date_underscore_layer;         // Underscore below the date
static TextLayer* s_wupdated_layer;                      // When was the weather last updated
static TextLayer* s_temperature_layer;                   // Weather layer
static TextLayer* s_high_low_layer;                      // High-low temperature layer
static TextLayer* s_whc_layer;                           // Wind, Humidity, Cloudiness layer
static TextLayer* s_condition_layer;                     // Condition layer
static TextLayer* s_calendar_back_layer;                 // Calendar back layer
static TextLayer* s_calendar_days_layer[DAYS_PER_WEEK];  // Calendar days layer

// static int s_fail_retry = 0; // How many times retried get_weather() if it failed to send app_msg
// static int s_timeouts = 0; // How many timeouts happened while trying to get current weather
static char s_wupdated_time_string[] = "Never.   ";  // Time stamp (string) of when the weather was last updated
static bool s_connection_status = true;              // Connection status the last time it was checked
static char s_condition[] = "Nothing yet.";          // Weather condition string

// Persisted as is under KEY_DATA: keep the fields, all long, in this order so that already stored weather still loads
struct WeatherData {
  long sunrise;
  long sunset;
  long temperature;
  long max;
  long min;
  long wind;
  long humidity;
  long clouds;
  long failed_count;
  long updated_time;
};
static struct WeatherData s_weather = {.failed_count = 1};

void update_bt_status(bool status);  // Update bluetooth connection status
bool check_bt_status(void);          // Checks wheter we have a connection via update_bt_status and returns the status
void update_battery_status(BatteryChargeState charge_state);                                        // Update battery level and status
void update_time(void);                                                                             // Update the time
void update_sun_times(long sunrise, long sunset);                                                   // Update sunrise and sunset
void update_date(void);                                                                             // Update the date line
void inbox_received_callback(DictionaryIterator* iterator, void* context);                          // Self explanatory
void inbox_dropped_callback(AppMessageResult reason, void* context);                                // Self explanatory
void outbox_failed_callback(DictionaryIterator* iterator, AppMessageResult reason, void* context);  // Self explanatory
void outbox_sent_callback(DictionaryIterator* iterator, void* context);                             // Self explanatory
void update_weather(void);                                                                          // Request to update the weather
void update_temperature(int temp);                                                                  // Update the temperature
void update_high_low(int high, int low);                                                            // Update the high and low temperatures
void update_whc(int wind, int humidity, int clouds);               // Update wind speed, humidity %, clouds %
void update_condition(char condition[]);                           // Update weather condition
void update_calendar(void);                                        // Update the calendar
void tick_handler(struct tm* tick_time, TimeUnits units_changed);  // Handle minute ticks
void main_window_load(Window* window);                             // Load window with layers
void main_window_unload(Window* window);                           // Unload window of layers

static void load_weather(void) {
  if (persist_exists(KEY_DATA)) {
    persist_read_data(KEY_DATA, &s_weather, sizeof(s_weather));
    persist_read_string(KEY_CONDITION, s_condition, sizeof(s_condition));
    persist_read_string(KEY_WUPDATED_TIME_STRING, s_wupdated_time_string, sizeof(s_wupdated_time_string));
  }
}

static void save_weather(void) {
  persist_write_data(KEY_DATA, &s_weather, sizeof(s_weather));
  persist_write_string(KEY_CONDITION, s_condition);
  persist_write_string(KEY_WUPDATED_TIME_STRING, s_wupdated_time_string);
}

static void log_settings(void) {
  char const* dump = dump_settings_to_string(&g_settings);
  for (size_t i = 0; i < strlen(dump); i += LOG_CHUNK_SIZE) {
    LOG_DEBUG("%.*s", LOG_CHUNK_SIZE, dump + i);
  }
}

// Takes a copy of the iterator, so the caller's read position stays put.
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

static void build_weather_request(DictionaryIterator* iterator) {
  dict_write_cstring(iterator, KEY_API_KEY, g_settings.api_key);
  dict_write_cstring(iterator, KEY_TEMPERATURE_UNIT, temperature_unit_to_string(g_settings.temperature_unit));
  dict_write_cstring(iterator, KEY_WIND_UNIT, wind_unit_to_string(g_settings.wind_unit));
  dict_write_cstring(iterator, KEY_LOG_LEVEL, log_level_to_string(g_logger.log_level()));
}

static void init(void) {
  // Create main Window element and assign to pointer
  init_logger();
  LOG_INFO("Watchface started");
  log_settings();
  s_main_window = window_create();
  window_set_background_color(s_main_window, GColorBlack);
  // Set handlers to manage the elements inside the Window
  window_set_window_handlers(s_main_window, (WindowHandlers){.load = main_window_load, .unload = main_window_unload});
  // Show the Window on the watch, with animated=false
  window_stack_push(s_main_window, false);
  tick_timer_service_subscribe(MINUTE_UNIT, tick_handler);                                // Register with TickTimerService
  bluetooth_connection_service_subscribe(update_bt_status);                               // Register with BT Connection Service
  battery_state_service_subscribe(update_battery_status);                                 // Register with Battery State Service
  app_message_register_inbox_received(inbox_received_callback);                           // Self explanatory
  app_message_register_inbox_dropped(inbox_dropped_callback);                             // Self explanatory
  app_message_register_outbox_failed(outbox_failed_callback);                             // Self explanatory
  app_message_register_outbox_sent(outbox_sent_callback);                                 // Self explanatory
  app_message_open(app_message_inbox_size_maximum(), app_message_outbox_size_maximum());  // Self explanatory?

  if (persist_exists(KEY_CONNECTION_STATUS)) {  // Restore BT connection state if exists
    s_connection_status = persist_read_bool(KEY_CONNECTION_STATUS);
  }
  // Make sure everything is displayed from the start
  check_bt_status();
  update_battery_status(battery_state_service_peek());
  update_time();
  update_date();
  update_calendar();

  load_weather();

  update_sun_times(s_weather.sunrise, s_weather.sunset);
  update_temperature(s_weather.temperature);
  update_high_low(s_weather.max, s_weather.min);
  update_whc(s_weather.wind, s_weather.humidity, s_weather.clouds);
  update_condition(s_condition);
  text_layer_set_text(s_wupdated_layer, s_wupdated_time_string);

  long temp_time = time(NULL);  // Used to check how long since last weather update
  // If weather update failed 5 times in a previous instance or if it is longer than update interval
  if ((s_weather.failed_count != 0) ||
      ((temp_time - s_weather.updated_time) >= (g_settings.weather_update_interval * SECONDS_PER_MINUTE))) {
    // Check if we have BT connection
    if (check_bt_status()) {
      s_weather.failed_count = 1;
      update_weather();
    } else {
      s_weather.failed_count++;
      //			text_layer_set_background_color(s_wupdated_layer, GColorWhite);
      //			text_layer_set_text_color(s_wupdated_layer, GColorBlack);
    }
  }
  light_enable_interaction();  // Turn on the light when the watchface is started
}

static void deinit(void) {
  persist_write_bool(KEY_CONNECTION_STATUS, s_connection_status);
  battery_state_service_unsubscribe();
  bluetooth_connection_service_unsubscribe();
  tick_timer_service_unsubscribe();
  window_destroy(s_main_window);
}

int main(void) {
  init();
  app_event_loop();
  deinit();
}

void tick_handler(struct tm* tick_time, TimeUnits units_changed) {
  (void)units_changed;
  struct tm tick = *tick_time;
  update_time();

  // Check if it's midnight to update the date and calendar
  if ((tick.tm_hour == 0) && (tick.tm_min == 0)) {
    update_date();
    update_calendar();
  }

  // Check if needs to update weather
  if ((g_settings.weather_update_interval > 0) &&
      (((tick.tm_min % g_settings.weather_update_interval) == 0) || (s_weather.failed_count != 0))) {
    // Check if we have a connection to update the weather
    if (check_bt_status()) {
      update_weather();
    } else {
      s_weather.failed_count++;
    }
  }
}

void main_window_load(Window* window) {
  // BT status layer
  s_bt_status_layer = text_layer_create(GRect(0, 0, 50, 15));
  text_layer_set_background_color(s_bt_status_layer, GColorClear);
  text_layer_set_text_color(s_bt_status_layer, GColorWhite);
  text_layer_set_font(s_bt_status_layer, fonts_get_system_font(FONT_KEY_GOTHIC_14_BOLD));
  text_layer_set_text_alignment(s_bt_status_layer, GTextAlignmentLeft);
  layer_add_child(window_get_root_layer(window), text_layer_get_layer(s_bt_status_layer));

  // Battery status layer
  s_battery_status_layer = text_layer_create(GRect(100, 0, 44, 15));
  text_layer_set_background_color(s_battery_status_layer, GColorClear);
  text_layer_set_text_color(s_battery_status_layer, GColorWhite);
  text_layer_set_font(s_battery_status_layer, fonts_get_system_font(FONT_KEY_GOTHIC_14));
  text_layer_set_text_alignment(s_battery_status_layer, GTextAlignmentRight);
  layer_add_child(window_get_root_layer(window), text_layer_get_layer(s_battery_status_layer));

  // Time layer
  s_time_layer = text_layer_create(GRect(0, 15, 100, 30));
  text_layer_set_background_color(s_time_layer, GColorClear);
  text_layer_set_text_color(s_time_layer, GColorWhite);
  text_layer_set_font(s_time_layer, fonts_get_system_font(FONT_KEY_BITHAM_30_BLACK));
  text_layer_set_text_alignment(s_time_layer, GTextAlignmentLeft);
  layer_add_child(window_get_root_layer(window), text_layer_get_layer(s_time_layer));

  // Sun layer
  s_sun_times_layer = text_layer_create(GRect(100, 15, 44, 30));
  text_layer_set_background_color(s_sun_times_layer, GColorClear);
  text_layer_set_text_color(s_sun_times_layer, GColorWhite);
  text_layer_set_font(s_sun_times_layer, fonts_get_system_font(FONT_KEY_GOTHIC_14));
  text_layer_set_text_alignment(s_sun_times_layer, GTextAlignmentLeft);
  layer_add_child(window_get_root_layer(window), text_layer_get_layer(s_sun_times_layer));

  // Date layer
  s_today_date_layer = text_layer_create(GRect(0, 45, 110, 18));
  text_layer_set_background_color(s_today_date_layer, GColorClear);
  text_layer_set_text_color(s_today_date_layer, GColorWhite);
  text_layer_set_font(s_today_date_layer, fonts_get_system_font(FONT_KEY_GOTHIC_14));
  text_layer_set_text_alignment(s_today_date_layer, GTextAlignmentLeft);
  layer_add_child(window_get_root_layer(window), text_layer_get_layer(s_today_date_layer));

  // Underscore layer
  s_today_date_underscore_layer = text_layer_create(GRect(0, 63, 100, 2));
  text_layer_set_background_color(s_today_date_underscore_layer, GColorWhite);
  layer_add_child(window_get_root_layer(window), text_layer_get_layer(s_today_date_underscore_layer));

  // Weather updated layer
  s_wupdated_layer = text_layer_create(GRect(115, 50, 29, 15));
  text_layer_set_background_color(s_wupdated_layer, GColorClear);
  text_layer_set_text_color(s_wupdated_layer, GColorWhite);
  text_layer_set_font(s_wupdated_layer, fonts_get_system_font(FONT_KEY_GOTHIC_14));
  text_layer_set_text_alignment(s_wupdated_layer, GTextAlignmentRight);
  layer_add_child(window_get_root_layer(window), text_layer_get_layer(s_wupdated_layer));

  // Temperature layer
  s_temperature_layer = text_layer_create(GRect(0, 65, 44, 30));
  text_layer_set_background_color(s_temperature_layer, GColorClear);
  text_layer_set_text_color(s_temperature_layer, GColorWhite);
  text_layer_set_font(s_temperature_layer, fonts_get_system_font(FONT_KEY_GOTHIC_28_BOLD));
  text_layer_set_text_alignment(s_temperature_layer, GTextAlignmentLeft);
  layer_add_child(window_get_root_layer(window), text_layer_get_layer(s_temperature_layer));

  // High-low layer
  s_high_low_layer = text_layer_create(GRect(45, 65, 54, 30));
  text_layer_set_background_color(s_high_low_layer, GColorClear);
  text_layer_set_text_color(s_high_low_layer, GColorWhite);
  text_layer_set_font(s_high_low_layer, fonts_get_system_font(FONT_KEY_GOTHIC_14));
  text_layer_set_text_alignment(s_high_low_layer, GTextAlignmentLeft);
  layer_add_child(window_get_root_layer(window), text_layer_get_layer(s_high_low_layer));

  // whc layer
  s_whc_layer = text_layer_create(GRect(96, 65, 48, 45));
  text_layer_set_background_color(s_whc_layer, GColorClear);
  text_layer_set_text_color(s_whc_layer, GColorWhite);
  text_layer_set_font(s_whc_layer, fonts_get_system_font(FONT_KEY_GOTHIC_14));
  text_layer_set_text_alignment(s_whc_layer, GTextAlignmentLeft);
  layer_add_child(window_get_root_layer(window), text_layer_get_layer(s_whc_layer));

  // Condition layer
  s_condition_layer = text_layer_create(GRect(5, 100, 95, 20));
  text_layer_set_background_color(s_condition_layer, GColorClear);
  text_layer_set_text_color(s_condition_layer, GColorWhite);
  text_layer_set_font(s_condition_layer, fonts_get_system_font(FONT_KEY_GOTHIC_14_BOLD));
  text_layer_set_text_alignment(s_condition_layer, GTextAlignmentLeft);
  layer_add_child(window_get_root_layer(window), text_layer_get_layer(s_condition_layer));

  // Calendar back layer
  s_calendar_back_layer = text_layer_create(GRect(0, 121, 144, 47));
  text_layer_set_background_color(s_calendar_back_layer, GColorWhite);
  layer_add_child(window_get_root_layer(window), text_layer_get_layer(s_calendar_back_layer));

  // Calendar days layers
  for (int i = 0; i < DAYS_PER_WEEK; i++) {
    s_calendar_days_layer[i] = text_layer_create(GRect((int16_t)(9 + (18 * i)), 121, 18, 47));
    text_layer_set_font(s_calendar_days_layer[i], fonts_get_system_font(FONT_KEY_GOTHIC_14));
    text_layer_set_text_alignment(s_calendar_days_layer[i], GTextAlignmentCenter);
    layer_add_child(window_get_root_layer(window), text_layer_get_layer(s_calendar_days_layer[i]));
  }
}

void main_window_unload(Window* window) {
  MAYBE_UNUSED(window);
  for (int i = DAYS_PER_WEEK - 1; i >= 0; i--) {
    text_layer_destroy(s_calendar_days_layer[i]);
  }
  text_layer_destroy(s_calendar_back_layer);
  text_layer_destroy(s_condition_layer);
  text_layer_destroy(s_whc_layer);
  text_layer_destroy(s_high_low_layer);
  text_layer_destroy(s_temperature_layer);
  text_layer_destroy(s_wupdated_layer);
  text_layer_destroy(s_today_date_underscore_layer);
  text_layer_destroy(s_today_date_layer);
  text_layer_destroy(s_sun_times_layer);
  text_layer_destroy(s_time_layer);
  text_layer_destroy(s_battery_status_layer);
  text_layer_destroy(s_bt_status_layer);
}

void update_bt_status(bool status) {
  if (status) {
    text_layer_set_background_color(s_bt_status_layer, GColorClear);
    text_layer_set_text_color(s_bt_status_layer, GColorWhite);
    text_layer_set_text(s_bt_status_layer, "BT");
    if (!s_connection_status) {
      if (g_settings.vibrate_on_connect) {
        vibes_short_pulse();
      }
      //			s_fail_retry = 0;
      if (s_weather.failed_count != 0) {
        s_weather.failed_count++;
        //				update_weather();
      }
    }
    s_connection_status = true;
  } else {
    text_layer_set_background_color(s_bt_status_layer, GColorWhite);
    text_layer_set_text_color(s_bt_status_layer, GColorBlack);
    text_layer_set_text(s_bt_status_layer, "NO-BT");
    if (g_settings.vibrate_on_disconnect && s_connection_status) {
      vibes_double_pulse();
    }
    s_connection_status = false;
  }
}

bool check_bt_status(void) {
  update_bt_status(bluetooth_connection_service_peek());
  return s_connection_status;
}

void update_battery_status(BatteryChargeState charge_state) {
  static char buffer_battery[BATTERY_BUFFER_SIZE];
  if (charge_state.is_charging) {
    snprintf(buffer_battery, sizeof(buffer_battery), "+%d%%", charge_state.charge_percent);
  } else {
    snprintf(buffer_battery, sizeof(buffer_battery), "%d%%", charge_state.charge_percent);
  }
  text_layer_set_text(s_battery_status_layer, buffer_battery);
}

void update_time(void) {
  time_t temp_time = time(NULL);
  struct tm* tick = localtime(&temp_time);
  static char buffer_time[TIME_BUFFER_SIZE];

  if (clock_is_24h_style()) {
    strftime(buffer_time, sizeof(buffer_time), "%H:%M", tick);
  } else {
    strftime(buffer_time, sizeof(buffer_time), "%I:%M", tick);
  }
  text_layer_set_text(s_time_layer, buffer_time);

  if ((g_settings.vibrate_chime_interval > 0) && (tick->tm_min % g_settings.vibrate_chime_interval == 0)) {
    vibes_short_pulse();
  }
}

// NOLINTNEXTLINE(bugprone-easily-swappable-parameters)
void update_sun_times(long sunrise, long sunset) {
  static char buffer_times[SUN_TIMES_BUFFER_SIZE];
  char buffer_rise[SUN_TIME_BUFFER_SIZE];
  char buffer_set[SUN_TIME_BUFFER_SIZE];
  time_t tmp_time = sunrise;
  struct tm* tmp = gmtime(&tmp_time);
  if (clock_is_24h_style()) {
    strftime(buffer_rise, sizeof(buffer_rise), "R:%H:%M", tmp);
    tmp_time = sunset;
    tmp = gmtime(&tmp_time);
    strftime(buffer_set, sizeof(buffer_set), "S:%H:%M", tmp);
  } else {
    strftime(buffer_rise, sizeof(buffer_rise), "R:%I:%M", tmp);
    tmp_time = sunset;
    tmp = gmtime(&tmp_time);
    strftime(buffer_set, sizeof(buffer_set), "S:%I:%M", tmp);
  }
  snprintf(buffer_times, sizeof(buffer_times), "%s\n%s", buffer_rise, buffer_set);
  text_layer_set_text(s_sun_times_layer, buffer_times);
}

void update_date(void) {
  time_t temp_time = time(NULL);
  struct tm* today = localtime(&temp_time);
  static char buffer_date[DATE_BUFFER_SIZE];
  strftime(buffer_date, sizeof(buffer_date), "%A %b %d.", today);
  text_layer_set_text(s_today_date_layer, buffer_date);
}

void update_weather(void) {
  DictionaryIterator* iter;
  AppMessageResult const result = app_message_outbox_begin(&iter);
  if (result != APP_MSG_OK) {
    LOG_ERROR("Outbox begin failed: %d", (int)result);
    return;
  }
  build_weather_request(iter);
  DictionaryIterator written = *iter;
  dict_write_end(&written);
  log_message("Sending", written);
  app_message_outbox_send();
}

// shortcut: cached weather keeps the units it was fetched in until the next update. Store them once they can change at run time.
void update_temperature(int temp) {
  static char buffer_temperature[] = "°°°°°";
  if (temp < 0) {
    text_layer_set_font(s_temperature_layer, fonts_get_system_font(FONT_KEY_GOTHIC_28));
  } else {
    text_layer_set_font(s_temperature_layer, fonts_get_system_font(FONT_KEY_GOTHIC_28_BOLD));
  }
  snprintf(buffer_temperature, sizeof(buffer_temperature), "%d%s", temp, temperature_unit_to_display(g_settings.temperature_unit));
  text_layer_set_text(s_temperature_layer, buffer_temperature);
}

void update_high_low(int high, int low) {
  char const* unit = temperature_unit_to_display(g_settings.temperature_unit);
  static char buffer_high_low[HIGH_LOW_BUFFER_SIZE] = "max: °°°\nmin: °°°";
  snprintf(buffer_high_low, sizeof(buffer_high_low), "max:%d%s\nmin:%d%s", high, unit, low, unit);
  text_layer_set_text(s_high_low_layer, buffer_high_low);
}

void update_whc(int wind, int humidity, int clouds) {
  static char buffer_whc[WHC_BUFFER_SIZE];
  snprintf(buffer_whc, sizeof(buffer_whc), "%d%s\nh:%d%%\nc:%d%%", wind, wind_unit_to_display(g_settings.wind_unit), humidity, clouds);
  text_layer_set_text(s_whc_layer, buffer_whc);
}

void update_condition(char condition[]) {
  static char buffer_condition[CONDITION_BUFFER_SIZE];
  snprintf(buffer_condition, sizeof(buffer_condition), "%s.", condition);
  text_layer_set_text(s_condition_layer, buffer_condition);
}

void update_calendar(void) {
  time_t temp_time = time(NULL);
  struct tm* today = localtime(&temp_time);

  for (int i = 0; i < DAYS_PER_WEEK; i++) {
    if (i == today->tm_wday) {
      text_layer_set_background_color(s_calendar_days_layer[i], GColorBlack);
      text_layer_set_text_color(s_calendar_days_layer[i], GColorWhite);
    } else {
      text_layer_set_background_color(s_calendar_days_layer[i], GColorClear);
      text_layer_set_text_color(s_calendar_days_layer[i], GColorBlack);
    }
  }

  temp_time -= today->tm_wday * SECONDS_PER_DAY;
  today = localtime(&temp_time);
  static char buffer_cal[DAYS_PER_WEEK][CALENDAR_BUFFER_SIZE];
  // NOLINTBEGIN(readability-magic-numbers): the indexes are the weekdays.
  {
    buffer_cal[0][0] = 'S';
    buffer_cal[0][1] = 'u';
    buffer_cal[1][0] = 'M';
    buffer_cal[1][1] = 'o';
    buffer_cal[2][0] = 'T';
    buffer_cal[2][1] = 'u';
    buffer_cal[3][0] = 'W';
    buffer_cal[3][1] = 'e';
    buffer_cal[4][0] = 'T';
    buffer_cal[4][1] = 'h';
    buffer_cal[5][0] = 'F';
    buffer_cal[5][1] = 'r';
    buffer_cal[6][0] = 'S';
    buffer_cal[6][1] = 'a';
  }
  // NOLINTEND(readability-magic-numbers)
  for (int i = 0; i < DAYS_PER_WEEK; i++) {
    buffer_cal[i][2] = '\n';
    buffer_cal[i][CALENDAR_SECOND_NEWLINE] = '\n';
    int day = today->tm_mday;
    if (day >= DECIMAL_BASE) {
      buffer_cal[i][3] = (char)((day / DECIMAL_BASE) + '0');
    } else {
      buffer_cal[i][3] = '0';
    }
    buffer_cal[i][4] = (char)((day % DECIMAL_BASE) + '0');
    temp_time += (DAYS_PER_WEEK * SECONDS_PER_DAY);
    today = localtime(&temp_time);
    day = today->tm_mday;
    if (day >= DECIMAL_BASE) {
      buffer_cal[i][CALENDAR_SECOND_TENS] = (char)((day / DECIMAL_BASE) + '0');
    } else {
      buffer_cal[i][CALENDAR_SECOND_TENS] = '0';
    }
    buffer_cal[i][CALENDAR_SECOND_ONES] = (char)((day % DECIMAL_BASE) + '0');
    text_layer_set_text(s_calendar_days_layer[i], buffer_cal[i]);

    temp_time -= ((DAYS_PER_WEEK - 1) * SECONDS_PER_DAY);
    today = localtime(&temp_time);
  }
}

void inbox_received_callback(DictionaryIterator* iterator, void* context) {
  MAYBE_UNUSED(context);
  LOG_INFO("Received callback.");
  log_message("Received", *iterator);
  if (g_settings.first_day_of_week == FIRST_DAY_OF_WEEK_MONDAY) {
    LOG_WARNING("Monday as the first day is not supported yet, using Sunday");
  }
  // Read first item
  Tuple* tuple = dict_read_first(iterator);
  if (tuple->key == KEY_TIMEOUT) {
    //		s_timeouts++;
    s_weather.failed_count++;
    if (s_weather.failed_count <= MAX_RETRIES) {
      update_weather();
    }
    /*		if(s_timeouts < 10){
                            update_weather();
                    } else if(s_timeouts == 10){
                            text_layer_set_background_color(s_wupdated_layer, GColorWhite);
                            text_layer_set_text_color(s_wupdated_layer, GColorBlack);
                    }
    */
    return;
  }
  // For all items
  while (tuple != NULL) {
    switch (tuple->key) {
      case KEY_SUNRISE:
        s_weather.sunrise = (int)tuple->value->int32;
        break;
      case KEY_SUNSET:
        s_weather.sunset = (int)tuple->value->int32;
        break;
      case KEY_TEMPERATURE:
        s_weather.temperature = (int)tuple->value->int32;
        break;
      case KEY_MAX:
        s_weather.max = (int)tuple->value->int32;
        break;
      case KEY_MIN:
        s_weather.min = (int)tuple->value->int32;
        break;
      case KEY_WIND:
        s_weather.wind = (int)tuple->value->int32;
        break;
      case KEY_HUMIDITY:
        s_weather.humidity = (int)tuple->value->int32;
        break;
      case KEY_CLOUDS:
        s_weather.clouds = (int)tuple->value->int32;
        break;
      case KEY_CONDITION:
        snprintf(s_condition, sizeof(s_condition), "%s", tuple->value->cstring);
        break;
      default:
        LOG_ERROR("Key [%d][type=%d] not recognized!", (int)tuple->key, (int)tuple->type);
        break;
    }
    tuple = dict_read_next(iterator);
  }
  update_sun_times(s_weather.sunrise, s_weather.sunset);
  update_temperature(s_weather.temperature);
  update_high_low(s_weather.max, s_weather.min);
  update_whc(s_weather.wind, s_weather.humidity, s_weather.clouds);
  update_condition(s_condition);

  time_t temp_time = s_weather.updated_time = time(NULL);
  struct tm* tick = localtime(&temp_time);
  if (clock_is_24h_style()) {
    strftime(s_wupdated_time_string, sizeof(s_wupdated_time_string), "%H:%M", tick);
  } else {
    strftime(s_wupdated_time_string, sizeof(s_wupdated_time_string), "%I:%M", tick);
  }
  //	text_layer_set_background_color(s_wupdated_layer, GColorClear);
  //	text_layer_set_text_color(s_wupdated_layer, GColorWhite);
  //	text_layer_set_text(s_wupdated_layer, s_wupdated_time_string);
  s_weather.failed_count = 0;

  save_weather();

  //	s_fail_retry = 0;
  //	s_timeouts = 0;
}

void inbox_dropped_callback(AppMessageResult reason, void* context) {
  MAYBE_UNUSED(reason);
  MAYBE_UNUSED(context);
  LOG_ERROR("Message dropped!");
  s_weather.failed_count++;
  if (s_weather.failed_count <= MAX_RETRIES) {
    update_weather();
  }
}

void outbox_failed_callback(DictionaryIterator* iterator, AppMessageResult reason, void* context) {
  MAYBE_UNUSED(iterator);
  MAYBE_UNUSED(reason);
  MAYBE_UNUSED(context);
  LOG_ERROR("Outbox send failed!");
  s_weather.failed_count++;
  if (s_weather.failed_count <= MAX_RETRIES) {
    update_weather();
  }
  /*
          if(check_bt_status() && (s_fail_retry < 10)){
                  s_fail_retry++;
                  update_weather();
          }
  */
}

void outbox_sent_callback(DictionaryIterator* iterator, void* context) {
  MAYBE_UNUSED(iterator);
  MAYBE_UNUSED(context);
  LOG_INFO("Outbox send success!");
  //	s_fail_retry = 0;
  //	APP_LOG(APP_LOG_LEVEL_INFO, "Outbox send success!");
}
