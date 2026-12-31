/** Tests of src/pkjs/log.js. */

const test = require("node:test");
const assert = require("node:assert/strict");
const { load } = require("./helpers");

/** Every level that logs, lowest first. */
const LEVELS = ["ERROR", "WARN", "INFO", "DEBUG", "DEBUG_VERBOSE"];
/** The logging functions, in the order of LEVELS. */
const METHODS = ["error", "warn", "info", "debug", "verbose"];

/**
 * Writes one line with each method and returns what reached the console.
 * @param {string | undefined} level Undefined keeps the default.
 */
function written(level) {
  const env = load(0, "log");
  const log = env.require("./log");
  if (level) {
    log.setLevel(level);
  }
  for (const name of METHODS) {
    log[name]("x");
  }
  return env.logs;
}

/** The lines the first `count` methods write. @param {number} count */
const lines = (count) => LEVELS.slice(0, count).map((name) => `[${name}] x`);

test("the default level is DEBUG", () => {
  assert.deepEqual(written(undefined), lines(4));
});

test("only messages up to the log level are written", () => {
  for (const [count, level] of ["OFF", ...LEVELS].entries()) {
    assert.deepEqual(written(level), lines(count), level);
  }
});

test("only the level names are levels", () => {
  const { isLevel } = load(0, "log").require("./log");
  assert.ok(["OFF", ...LEVELS].every(isLevel));
  for (const value of ["warn", "WARNING", "toString", "", 2, undefined]) {
    assert.ok(!isLevel(value), String(value));
  }
});
