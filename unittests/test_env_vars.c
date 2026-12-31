/**
 * @file test_env_vars.c
 * @author SheyDenis@users.noreply.github.com
 * @brief Tests of env-vars.h and env-vars.c.
 * @date 12026-12-26
 *
 */

#include "utils/attributes.h"
#include "utils/env-vars.h"

#include <cmocka.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdlib.h>

/// @brief The variable the tests set.
#define NAME "YAWW_TEST_VAR"

/// @brief Test setup: unsets NAME.
static int unset_var(void** state) {
  MAYBE_UNUSED(state);
  return unsetenv(NAME);
}

/// @brief An unset variable gives the defaults.
static void test_unset(void** state) {
  MAYBE_UNUSED(state);
  assert_false(has_env_var(NAME));
  assert_true(get_env_var_bool(NAME, true));
  assert_false(get_env_var_bool(NAME, false));
  assert_string_equal(get_env_var_str(NAME, "default"), "default");
  assert_null(get_env_var_str(NAME, NULL));
}

/// @brief A set variable is read.
static void test_set(void** state) {
  MAYBE_UNUSED(state);
  assert_int_equal(setenv(NAME, "value", 1), 0);
  assert_true(has_env_var(NAME));
  assert_string_equal(get_env_var_str(NAME, "default"), "value");
}

/// @brief An empty variable counts as set, but is not a bool.
static void test_empty(void** state) {
  MAYBE_UNUSED(state);
  assert_int_equal(setenv(NAME, "", 1), 0);
  assert_true(has_env_var(NAME));
  assert_string_equal(get_env_var_str(NAME, "default"), "");
  assert_true(get_env_var_bool(NAME, true));
  assert_false(get_env_var_bool(NAME, false));
}

/// @brief Every accepted bool spelling.
static void test_bool_values(void** state) {
  MAYBE_UNUSED(state);
  static char const* const true_values[] = {"1", "true", "TRUE", "yes", "YES", "y", "Y"};
  static char const* const false_values[] = {"0", "false", "FALSE", "no", "NO", "n", "N"};
  for (size_t i = 0; i < sizeof(true_values) / sizeof(true_values[0]); i++) {
    assert_int_equal(setenv(NAME, true_values[i], 1), 0);
    assert_true(get_env_var_bool(NAME, false));
  }
  for (size_t i = 0; i < sizeof(false_values) / sizeof(false_values[0]); i++) {
    assert_int_equal(setenv(NAME, false_values[i], 1), 0);
    assert_false(get_env_var_bool(NAME, true));
  }
}

/// @brief Other values give the default.
static void test_bool_unrecognized(void** state) {
  MAYBE_UNUSED(state);
  static char const* const values[] = {"2", "True", "on", " 1", "yess"};
  for (size_t i = 0; i < sizeof(values) / sizeof(values[0]); i++) {
    assert_int_equal(setenv(NAME, values[i], 1), 0);
    assert_true(get_env_var_bool(NAME, true));
    assert_false(get_env_var_bool(NAME, false));
  }
}

/// @brief Runs the tests.
int main(void) {
  struct CMUnitTest const tests[] = {
      cmocka_unit_test_setup(test_unset, unset_var),
      cmocka_unit_test_setup(test_set, unset_var),
      cmocka_unit_test_setup(test_empty, unset_var),
      cmocka_unit_test_setup(test_bool_values, unset_var),
      cmocka_unit_test_setup(test_bool_unrecognized, unset_var),
  };
  return cmocka_run_group_tests(tests, NULL, NULL);
}
