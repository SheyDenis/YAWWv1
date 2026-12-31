/**
 * @file test_logging.c
 * @author SheyDenis@users.noreply.github.com
 * @brief Tests of logging.h and logging.c.
 * @date 12026-12-26
 *
 */

#include "constants.h"
#include "logging.h"
#include "utils/attributes.h"
#include "utils/env-vars.h"

#include <pebble.h>

#include <cmocka.h>
#include <setjmp.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Checks the call against the expected one.
 *
 * A call that no test expects fails the test.
 */
void app_log(uint8_t log_level, char const* src_filename, int src_line_number, char const* fmt, ...) {
  char message[64];
  va_list args;
  va_start(args, fmt);
  vsnprintf(message, sizeof(message), fmt, args);
  va_end(args);
  check_expected_uint(log_level);
  check_expected_ptr(src_filename);
  check_expected_int(src_line_number);
  check_expected_ptr(message);
}

/// @brief Expects one app_log() call from this file.
#define EXPECT_LOG(level, line, text)                    \
  do {                                                   \
    expect_uint_value(app_log, log_level, level);        \
    expect_string(app_log, src_filename, __FILE_NAME__); \
    expect_int_value(app_log, src_line_number, line);    \
    expect_string(app_log, message, text);               \
  } while (0)

/// @brief Every level.
static enum LogLevel const LEVELS[] = {
    LOG_LEVEL_OFF,
    LOG_LEVEL_ERROR,
    LOG_LEVEL_WARN,
    LOG_LEVEL_INFO,
    LOG_LEVEL_DEBUG,
    LOG_LEVEL_DEBUG_VERBOSE,
};

/// @brief The names of LEVELS.
static char const* const NAMES[] = {"OFF", "ERROR", "WARN", "INFO", "DEBUG", "DEBUG_VERBOSE"};
/// @brief The number of LEVELS.
#define LEVEL_COUNT (sizeof(LEVELS) / sizeof(LEVELS[0]))

/// @brief Test setup: restores the default level.
static int reset_logger(void** state) {
  MAYBE_UNUSED(state);
  g_logger.set_log_level(DEFAULT_LOG_LEVEL);
  return 0;
}

/// @brief The logger starts at DEFAULT_LOG_LEVEL.
static void test_default_level(void** state) {
  MAYBE_UNUSED(state);
  assert_int_equal(g_logger.log_level(), DEFAULT_LOG_LEVEL);
}

/// @brief Every level has its name.
static void test_level_to_string(void** state) {
  MAYBE_UNUSED(state);
  for (size_t i = 0; i < LEVEL_COUNT; i++) {
    assert_string_equal(log_level_to_string(LEVELS[i]), NAMES[i]);
  }
  assert_string_equal(log_level_to_string((enum LogLevel)42), "OFF");
}

/// @brief A level enables itself and the lower ones.
static void test_is_enabled(void** state) {
  MAYBE_UNUSED(state);
  // Skips OFF as a message level: it is not something to log.
  for (size_t logger_level = 0; logger_level < LEVEL_COUNT; logger_level++) {
    g_logger.set_log_level(LEVELS[logger_level]);
    assert_int_equal(g_logger.log_level(), LEVELS[logger_level]);
    for (size_t level = 1; level < LEVEL_COUNT; level++) {
      assert_int_equal(g_logger.logger_is_enabled(LEVELS[level]), level <= logger_level);
    }
  }
}

/// @brief Each LOG_*() passes its level, file and line.
static void test_macros_log_at_their_level(void** state) {
  MAYBE_UNUSED(state);
  g_logger.set_log_level(LOG_LEVEL_DEBUG_VERBOSE);

  EXPECT_LOG(APP_LOG_LEVEL_ERROR, __LINE__ + 1, "e");
  LOG_ERROR("e");
  EXPECT_LOG(APP_LOG_LEVEL_WARNING, __LINE__ + 1, "w");
  LOG_WARNING("w");
  EXPECT_LOG(APP_LOG_LEVEL_INFO, __LINE__ + 1, "i");
  LOG_INFO("i");
  EXPECT_LOG(APP_LOG_LEVEL_DEBUG, __LINE__ + 1, "d");
  LOG_DEBUG("d");
  EXPECT_LOG(APP_LOG_LEVEL_DEBUG_VERBOSE, __LINE__ + 1, "v");
  LOG_DEBUG_VERBOSE("v");
}

/// @brief The format arguments are passed on.
static void test_format_arguments(void** state) {
  MAYBE_UNUSED(state);
  EXPECT_LOG(APP_LOG_LEVEL_ERROR, __LINE__ + 1, "failed 3 times: timeout");
  LOG_ERROR("failed %d times: %s", 3, "timeout");
}

/**
 * @brief Level OFF drops everything.
 *
 * Any app_log() call here is unexpected, so it fails the test.
 */
static void test_filtered_out(void** state) {
  MAYBE_UNUSED(state);
  g_logger.set_log_level(LOG_LEVEL_OFF);

  LOG_ERROR("e");
  LOG_WARNING("w");
  LOG_INFO("i");
  LOG_DEBUG("d");
  LOG_DEBUG_VERBOSE("v");
}

/// @brief init_logger() changes nothing without ENV_VAR_DISABLE_LOGGING.
static void test_init_keeps_logging(void** state) {
  MAYBE_UNUSED(state);
  assert_int_equal(unsetenv(ENV_VAR_DISABLE_LOGGING), 0);
  init_logger();
  assert_int_equal(g_logger.log_level(), DEFAULT_LOG_LEVEL);
  g_logger.set_log_level(LOG_LEVEL_ERROR);
  assert_int_equal(g_logger.log_level(), LOG_LEVEL_ERROR);
}

/// @brief ENV_VAR_DISABLE_LOGGING turns logging off for good.
static void test_init_disables_logging(void** state) {
  MAYBE_UNUSED(state);
  assert_int_equal(setenv(ENV_VAR_DISABLE_LOGGING, "1", 1), 0);
  expect_uint_value(app_log, log_level, APP_LOG_LEVEL_WARNING);
  expect_string(app_log, src_filename, "logging.c");
  expect_any(app_log, src_line_number);
  expect_string(app_log, message, "Watchface logging is disabled!");
  init_logger();
  g_logger.set_log_level(LOG_LEVEL_DEBUG_VERBOSE);
  assert_int_equal(g_logger.log_level(), LOG_LEVEL_OFF);
  LOG_ERROR("e");
}

/**
 * @brief The macros work in an if without braces.
 *
 * They must be a single statement, or the else binds to the macro's if.
 */
static void test_macro_in_if_else(void** state) {
  MAYBE_UNUSED(state);
  bool volatile condition = false;
  bool took_else = false;

  // clang-format off: braces would hide what this tests.
  if (condition)
    LOG_ERROR("not reached");
  else
    took_else = true;
  // clang-format on

  assert_true(took_else);
}

/// @brief Runs the tests.
int main(void) {
  struct CMUnitTest const tests[] = {
      cmocka_unit_test(test_default_level),  // First, before anything changes the level.
      cmocka_unit_test_setup(test_level_to_string, reset_logger),
      cmocka_unit_test_setup(test_is_enabled, reset_logger),
      cmocka_unit_test_setup(test_macros_log_at_their_level, reset_logger),
      cmocka_unit_test_setup(test_format_arguments, reset_logger),
      cmocka_unit_test_setup(test_filtered_out, reset_logger),
      cmocka_unit_test_setup(test_macro_in_if_else, reset_logger),
      cmocka_unit_test_setup(test_init_keeps_logging, reset_logger),
      cmocka_unit_test_setup(test_init_disables_logging, reset_logger),  // Last: it can't be undone.
  };
  return cmocka_run_group_tests(tests, NULL, NULL);
}
