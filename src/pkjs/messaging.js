/** AppMessages from the phone to the watch. */
const log = require("./log");

/**
 * A message to the watch. Its keys are the names in package.json's `messageKeys`.
 * @typedef {object} WatchMessage
 * @property {number} [KEY_SUNRISE] Local time, in seconds.
 * @property {number} [KEY_SUNSET] Local time, in seconds.
 * @property {number} [KEY_TEMPERATURE] In the unit the watch asked for.
 * @property {number} [KEY_MAX] In the unit the watch asked for.
 * @property {number} [KEY_MIN] In the unit the watch asked for.
 * @property {number} [KEY_WIND] In the unit the watch asked for.
 * @property {number} [KEY_HUMIDITY] Percent.
 * @property {number} [KEY_CLOUDS] Percent.
 * @property {string} [KEY_CONDITION]
 * @property {number} [KEY_TIMEOUT] 0 for a location failure, 1 for a failed weather request.
 */

/**
 * A message as JSON for the log, with the API key masked. Some phones also name a key by its number, 11.
 * @param {object} dictionary
 */
function stringify(dictionary) {
  return JSON.stringify(dictionary, (key, value) => (key === "KEY_API_KEY" || key === "11" ? value && "****" : value));
}

/**
 * Sends a message to the watch and logs it and the outcome.
 * @param {WatchMessage} dictionary
 * @param {string} label What is being sent, for the log.
 */
function send(dictionary, label) {
  log.debug(`Sending ${label}: ${stringify(dictionary)}`);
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

module.exports = { send: send, stringify: stringify };
