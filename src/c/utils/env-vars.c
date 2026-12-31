/**
 * @file env-vars.c
 * @author SheyDenis@users.noreply.github.com
 * @brief The getenv() wrappers of env-vars.h.
 * @date 12026-12-26
 *
 */

#include "env-vars.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>

/// @brief The values that read as true.
static char const* const TRUE_VALUES[] = {"1", "true", "TRUE", "yes", "YES", "y", "Y"};
/// @brief The values that read as false.
static char const* const FALSE_VALUES[] = {"0", "false", "FALSE", "no", "NO", "n", "N"};
/// @brief The length of TRUE_VALUES and of FALSE_VALUES, which are equal.
#define VALUE_COUNT (sizeof(TRUE_VALUES) / sizeof(TRUE_VALUES[0]))

/// @brief The variable's value, or NULL if it is unset.
static char const* get_env_var_raw(char const* name) {
  return getenv(name);
}

bool has_env_var(char const* name) {
  return get_env_var_raw(name) != NULL;
}

bool get_env_var_bool(char const* name, bool default_value) {
  char const* env_var = get_env_var_raw(name);
  if (env_var == NULL) {
    return default_value;
  }
  for (size_t i = 0; i < VALUE_COUNT; i++) {
    if (strcmp(env_var, TRUE_VALUES[i]) == 0) {
      return true;
    }
    if (strcmp(env_var, FALSE_VALUES[i]) == 0) {
      return false;
    }
  }
  return default_value;
}

char const* get_env_var_str(char const* name, char const* default_value) {
  char const* env_var = get_env_var_raw(name);
  if (env_var == NULL) {
    return default_value;
  }
  return env_var;
}
