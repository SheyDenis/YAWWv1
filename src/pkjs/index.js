/** PebbleKit JS entry point: on each message from the watch, sends it the weather at the phone's location. */
const log = require("./log");
const messaging = require("./messaging");
const weather = require("./weather");

const LOCATION_OPTIONS = { maximumAge: 10000, timeout: 15000 };

/** @param {GeolocationPosition} pos */
function locationSuccess(pos) {
  weather.update(pos.coords);
}

function locationError() {
  log.error("Error requesting location!");
  // KEY_TIMEOUT 0 is the location failure, 1 an HTTP timeout: the watch treats both the same.
  messaging.send({ KEY_TIMEOUT: 0 }, "location error");
}

// Listen for when an AppMessage is received
Pebble.addEventListener("appmessage", () => {
  log.debug("AppMessage received!");
  navigator.geolocation.getCurrentPosition(locationSuccess, locationError, LOCATION_OPTIONS);
});

// Listen for when the watchface is opened
Pebble.addEventListener("ready", () => {
  log.info("PebbleKit JS ready!");
});
