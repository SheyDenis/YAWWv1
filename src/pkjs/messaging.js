/** AppMessages from the phone to the watch. */
const log = require("./log");

/**
 * A message to the watch. Its keys are the names in package.json's `messageKeys`.
 * @typedef {object} WatchMessage
 * @property {number} [KEY_SUNRISE] Local time, in seconds.
 * @property {number} [KEY_SUNSET] Local time, in seconds.
 * @property {number} [KEY_TEMPERATURE] Celsius.
 * @property {number} [KEY_MAX] Celsius.
 * @property {number} [KEY_MIN] Celsius.
 * @property {number} [KEY_WIND] Meters per second.
 * @property {number} [KEY_HUMIDITY] Percent.
 * @property {number} [KEY_CLOUDS] Percent.
 * @property {string} [KEY_CONDITION]
 * @property {number} [KEY_TIMEOUT] 0 for a location failure, 1 for an HTTP timeout.
 */

/**
 * Sends a message to the watch and logs the outcome.
 * @param {WatchMessage} dictionary
 * @param {string} label What is being sent, for the log.
 */
function send(dictionary, label) {
  Pebble.sendAppMessage(
    dictionary,
    () => {
      log.info(`Sent ${label} to Pebble`);
    },
    () => {
      log.error(`Error sending ${label} to Pebble!`);
    }
  );
}

module.exports = { send: send };
