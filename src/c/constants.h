/**
 * @file constants.h
 * @author SheyDenis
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

#endif  // YAWW_CONSTANTS_H_
