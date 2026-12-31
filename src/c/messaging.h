/**
 * @file messaging.h
 * @author SheyDenis@users.noreply.github.com
 * @brief The AppMessages with the phone.
 * @date 12026-12-31
 *
 */

#ifndef YAWW_MESSAGING_H_
#define YAWW_MESSAGING_H_

/// @brief Registers the AppMessage callbacks and opens the message boxes.
void messaging_open(void);

/// @brief Asks the phone for the weather.
void messaging_request_weather(void);

/**
 * @brief Counts a failed weather update, and retries at once while connected and there weren't too many. Vibrates, if set
 * to, when the last retry is used up.
 */
void messaging_weather_failed(void);

#endif  // YAWW_MESSAGING_H_
