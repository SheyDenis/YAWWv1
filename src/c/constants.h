/**
 * @file constants.h
 * @author SheyDenis@users.noreply.github.com
 * @brief Compile time constants.
 * @date 12026-12-26
 *
 */

#ifndef YAWW_CONSTANTS_H_
#define YAWW_CONSTANTS_H_

/** The logger's level at startup, an enum LogLevel. */
#ifndef DEFAULT_LOG_LEVEL
#define DEFAULT_LOG_LEVEL LOG_LEVEL_DEBUG
#endif

/** The unit temperatures are shown in, an enum TemperatureUnit. */
#ifndef DEFAULT_TEMPERATURE_UNIT
#define DEFAULT_TEMPERATURE_UNIT TEMPERATURE_UNIT_CELSIUS
#endif

/** The unit wind speeds are shown in, an enum WindUnit. */
#ifndef DEFAULT_WIND_UNIT
#define DEFAULT_WIND_UNIT WIND_UNIT_METERS_PER_SECOND
#endif

/** The OpenWeatherMap API key: a placeholder, never commit a real one. */
#ifndef DEFAULT_OPEN_WEATHER_MAP_API_KEY
#define DEFAULT_OPEN_WEATHER_MAP_API_KEY "YOURKEYHERE"
#endif

/** The calendar's first day, an enum FirstDayOfWeek. */
#ifndef DEFAULT_FIRST_DAY_OF_WEEK
#define DEFAULT_FIRST_DAY_OF_WEEK FIRST_DAY_OF_WEEK_SUNDAY
#endif

/** Vibrate when Bluetooth connects. */
#ifndef DEFAULT_VIBRATE_ON_CONNECT
#define DEFAULT_VIBRATE_ON_CONNECT true
#endif

/** Vibrate when Bluetooth disconnects. */
#ifndef DEFAULT_VIBRATE_ON_DISCONNECT
#define DEFAULT_VIBRATE_ON_DISCONNECT true
#endif

/** Vibrate when fetching the weather fails. */
#ifndef DEFAULT_VIBRATE_ON_ERROR
#define DEFAULT_VIBRATE_ON_ERROR false
#endif

/** Vibrate every this many minutes, 0 to never. */
#ifndef DEFAULT_VIBRATE_CHIME_INTERVAL
#define DEFAULT_VIBRATE_CHIME_INTERVAL 0
#endif

/** How often to update the weather, in minutes. */
#ifndef DEFAULT_WEATHER_UPDATE_INTERVAL
#define DEFAULT_WEATHER_UPDATE_INTERVAL 30
#endif

#endif  // YAWW_CONSTANTS_H_
