/**
 * Leveled logging to the phone app's console, read with `scripts/pebble.sh logs`.
 * Never pass it API keys, request URLs, response bodies or the location.
 */

/**
 * The levels of LogLevel in src/c/logging.h. A level also lets through every level with a lower number.
 * @enum {number}
 */
const LEVEL = {
  OFF: 0,
  ERROR: 1,
  WARN: 2,
  INFO: 3,
  DEBUG: 4,
  DEBUG_VERBOSE: 5
};

/** A level's name. @typedef {keyof typeof LEVEL} LevelName */

/** The level until the watch sends its own. @type {LevelName} */
const DEFAULT_LEVEL = "DEBUG";

/** The current level. */
let current = LEVEL[DEFAULT_LEVEL];

/**
 * Whether `name` is the name of a level.
 * @param {unknown} name
 * @returns {name is LevelName}
 */
function isLevel(name) {
  return typeof name === "string" && Object.keys(LEVEL).indexOf(name) !== -1;
}

/** Sets the current level. @param {LevelName} name */
function setLevel(name) {
  current = LEVEL[name];
}

/**
 * Makes the function that logs at one level.
 * @param {Exclude<LevelName, "OFF">} name
 * @returns {(message: string) => void}
 */
function logger(name) {
  return (message) => {
    if (LEVEL[name] <= current) {
      console.log(`[${name}] ${message}`);
    }
  };
}

module.exports = {
  LEVEL: LEVEL,
  DEFAULT_LEVEL: DEFAULT_LEVEL,
  isLevel: isLevel,
  setLevel: setLevel,
  error: logger("ERROR"),
  warn: logger("WARN"),
  info: logger("INFO"),
  debug: logger("DEBUG"),
  verbose: logger("DEBUG_VERBOSE")
};
