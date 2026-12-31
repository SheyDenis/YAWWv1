/**
 * @file env-vars.h
 * @author SheyDenis@users.noreply.github.com
 * @brief Typed access to environment variables, with defaults.
 *
 * Reads the process environment with getenv(). The names to read are the ENV_VAR_* macros:
 * @code
 * char const* key = get_env_var_str(ENV_VAR_OPEN_WEATHER_MAP_API_KEY, "");
 * @endcode
 * The watch has no environment to set, so there every variable is unset and the defaults apply.
 * @date 12026-12-26
 *
 */

#ifndef YAWW_ENV_VARS_H_
#define YAWW_ENV_VARS_H_

#include <stdbool.h>

#ifndef ENV_VAR_OPEN_WEATHER_MAP_API_KEY
/// @brief String: the OpenWeatherMap API key.
#define ENV_VAR_OPEN_WEATHER_MAP_API_KEY "OPEN_WEATHER_MAP_API_KEY"
#endif  // ENV_VAR_OPEN_WEATHER_MAP_API_KEY

#ifndef ENV_VAR_DISABLE_LOGGING
/// @brief Bool: turns logging off, read by init_logger().
#define ENV_VAR_DISABLE_LOGGING "DISABLE_LOGGING"
/// @brief Logging stays on if ENV_VAR_DISABLE_LOGGING is unset.
#define ENV_VAR_DISABLE_LOGGING_DEFAULT false
#endif  // ENV_VAR_DISABLE_LOGGING

/// @brief Whether the variable is set, even to an empty string.
bool has_env_var(char const* name);

/**
 * @brief The variable as a bool. "1", "true", "TRUE", "yes", "YES", "y" and "Y" are true; "0", "false", "FALSE", "no", "NO",
 * "n" and "N" are false. Returns default_value if the variable is unset or holds anything else.
 */
bool get_env_var_bool(char const* name, bool default_value);

/**
 * @brief The variable's value, or default_value if it is unset. An empty value is returned as is. The result points into the
 * environment: don't modify or free it, and copy it to keep it past a change of the environment.
 */
char const* get_env_var_str(char const* name, char const* default_value);

#endif  // YAWW_ENV_VARS_H_
