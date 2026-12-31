/**
 * @file constants.h
 * @author SheyDenis@users.noreply.github.com
 * @brief Compile time constants.
 * @date 12026-12-26
 *
 */

#ifndef YAWW_CONSTANTS_H_
#define YAWW_CONSTANTS_H_

#ifndef DEFAULT_LOG_LEVEL
/// @brief The logger's level at startup, an enum LogLevel.
#define DEFAULT_LOG_LEVEL LOG_LEVEL_DEBUG
#endif

#ifndef DEFAULT_TEMPERATURE_UNIT
/// @brief The unit temperatures are shown in, an enum TemperatureUnit.
#define DEFAULT_TEMPERATURE_UNIT TEMPERATURE_UNIT_CELSIUS
#endif

#ifndef DEFAULT_WIND_UNIT
/// @brief The unit wind speeds are shown in, an enum WindUnit.
#define DEFAULT_WIND_UNIT WIND_UNIT_METERS_PER_SECOND
#endif

#ifndef DEFAULT_OPEN_WEATHER_MAP_API_KEY
/// @brief The OpenWeatherMap API key: a placeholder, never commit a real one.
#define DEFAULT_OPEN_WEATHER_MAP_API_KEY "YOURKEYHERE"
#endif

#ifndef DEFAULT_FIRST_DAY_OF_WEEK
/// @brief The calendar's first day, an enum FirstDayOfWeek.
#define DEFAULT_FIRST_DAY_OF_WEEK FIRST_DAY_OF_WEEK_SUNDAY
#endif

#ifndef DEFAULT_VIBRATE_ON_CONNECT
/// @brief Vibrate when Bluetooth connects.
#define DEFAULT_VIBRATE_ON_CONNECT true
#endif

#ifndef DEFAULT_VIBRATE_ON_DISCONNECT
/// @brief Vibrate when Bluetooth disconnects.
#define DEFAULT_VIBRATE_ON_DISCONNECT true
#endif

#ifndef DEFAULT_VIBRATE_ON_ERROR
/// @brief Vibrate when fetching the weather fails.
#define DEFAULT_VIBRATE_ON_ERROR false
#endif

#ifndef DEFAULT_VIBRATE_CHIME_INTERVAL
/// @brief Vibrate every this many minutes, 0 to never.
#define DEFAULT_VIBRATE_CHIME_INTERVAL 0
#endif

#ifndef DEFAULT_WEATHER_UPDATE_INTERVAL
/// @brief How often to update the weather, in minutes.
#define DEFAULT_WEATHER_UPDATE_INTERVAL 30
#endif

#endif  // YAWW_CONSTANTS_H_
