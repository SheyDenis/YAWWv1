/**
 * PebbleKit JS entry point: on each message from the watch, sends it the weather at the phone's location. Shows the
 * settings page and sends the watch what was saved there.
 */
const Clay = require("@rebble/clay");
const log = require("./log");
const messaging = require("./messaging");
const settingsConfig = require("./settings-config");
const settingsPage = require("./settings-page");
const weather = require("./weather");

/** Options of getCurrentPosition(), in ms. */
const LOCATION_OPTIONS = { maximumAge: 10000, timeout: 15000 };

/** Tells the watch that the location request failed. */
function locationError() {
  log.error("Error requesting location!");
  // KEY_TIMEOUT 0 is the location failure, 1 a weather request one: the watch treats both the same.
  messaging.send({ KEY_TIMEOUT: 0 }, "location error");
}

/** The settings page. Its events are handled here, so that they are logged without the API key. */
const clay = new Clay(settingsConfig, settingsPage, { autoHandleEvents: false });

/**
 * The settings page's `data:` URL. For the emulator, Clay links to a web page that only tells the settings page where to
 * return its data. The page can read that from its own address instead, which keeps everything local.
 */
function settingsUrl() {
  const url = clay.generateUrl();
  if (url.indexOf("data:") === 0) {
    return url;
  }
  const html = decodeURIComponent(url.slice(url.indexOf("#") + 1));
  // A function, as "$" is special in a replacement string.
  return Clay.encodeDataUri(html.replace('"$$RETURN_TO$$"', () => "decodeURIComponent(location.search.split('return_to=')[1])"));
}

Pebble.addEventListener("showConfiguration", () => {
  Pebble.openURL(settingsUrl());
});

// The page closed: with the settings on Save, without anything on Cancel.
Pebble.addEventListener("webviewclosed", (event) => {
  if (!(event && event.response)) {
    return;
  }
  let settings;
  try {
    settings = clay.getSettings(event.response);
  } catch (_error) {
    // The response holds the API key: don't log it, or the error.
    log.error("Unusable response of the settings page");
    return;
  }
  messaging.send(settings, "settings");
});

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
