/**
 * @file bluetooth.h
 * @author SheyDenis@users.noreply.github.com
 * @brief The Bluetooth connection state and its vibrations.
 * @date 12026-12-31
 *
 */

#ifndef YAWW_BLUETOOTH_H_
#define YAWW_BLUETOOTH_H_

#include <stdbool.h>

/// @brief Restores the state persisted by bluetooth_save(), if there is one.
void bluetooth_load(void);

/// @brief Persists the connection state.
void bluetooth_save(void);

/// @brief Shows the connection state, vibrating on a change if set to.
void bluetooth_update(bool connected);

/// @brief Updates the state with bluetooth_update() and returns it.
bool bluetooth_check(void);

#endif  // YAWW_BLUETOOTH_H_
