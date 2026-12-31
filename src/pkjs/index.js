/** PebbleKit JS entry point: on each message from the watch, sends it the weather at the phone's location. */
const log = require("./log");
const messaging = require("./messaging");
const weather = require("./weather");

/** Options of getCurrentPosition(), in ms. */
const LOCATION_OPTIONS = { maximumAge: 10000, timeout: 15000 };

/** Tells the watch that the location request failed. */
function locationError() {
  log.error("Error requesting location!");
  // KEY_TIMEOUT 0 is the location failure, 1 an HTTP timeout: the watch treats both the same.
  messaging.send({ KEY_TIMEOUT: 0 }, "location error");
}

// Listen for when an AppMessage is received
Pebble.addEventListener("appmessage", (event) => {
  const settings = /** @type {import("./weather").Settings} */ (event.payload || {});
  const level = settings.KEY_LOG_LEVEL;
  if (log.isLevel(level)) {
    log.setLevel(level);
  } else {
    log.warn(`Unknown log level: ${level}`);
  }
  log.debug(`AppMessage received: ${messaging.stringify(settings)}`);
  navigator.geolocation.getCurrentPosition((pos) => weather.update(pos.coords, settings), locationError, LOCATION_OPTIONS);
});

// Listen for when the watchface is opened
Pebble.addEventListener("ready", () => {
  log.info("PebbleKit JS ready!");
});
