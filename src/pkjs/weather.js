/** Fetches the weather from https://openweathermap.org/api and sends it to the watch. */
const http = require("./http");
const log = require("./log");
const messaging = require("./messaging");

const BASE_URL = "https://api.openweathermap.org/data/2.5/";
// Remember to change APPID
const API_KEY = "YOURKEYHERE";

/**
 * @param {unknown} value
 * @param {string} name Field name, for the error.
 * @returns {number} The value, rounded as AppMessages hold integers.
 */
function requireNumber(value, name) {
  if (typeof value !== "number") {
    throw new Error(`missing ${name}`);
  }
  return Math.round(value);
}

/** @param {unknown} value */
function numberOrZero(value) {
  return typeof value === "number" ? Math.round(value) : 0;
}

/**
 * The fields used of the `weather` endpoint's response.
 * @typedef {object} CurrentResponse
 * @property {{ sunrise: unknown, sunset: unknown }} sys
 * @property {{ temp: unknown, humidity?: unknown }} main
 * @property {{ speed?: unknown }} [wind]
 * @property {{ all?: unknown }} [clouds]
 * @property {{ main: unknown }[]} weather
 */

/**
 * The fields used of the `forecast` endpoint's response.
 * @typedef {object} ForecastResponse
 * @property {{ main: { temp_max: unknown, temp_min: unknown } }[]} list
 */

/**
 * @param {CurrentResponse} json
 * @returns {import("./messaging").WatchMessage}
 */
function parseCurrent(json) {
  // The watch formats sunrise and sunset with gmtime(), so it needs them shifted to local time.
  const offset = new Date().getTimezoneOffset() * 60;
  const condition = json.weather[0].main;
  if (typeof condition !== "string") {
    throw new Error("missing weather[0].main");
  }
  return {
    KEY_SUNRISE: requireNumber(json.sys.sunrise, "sys.sunrise") - offset,
    KEY_SUNSET: requireNumber(json.sys.sunset, "sys.sunset") - offset,
    KEY_TEMPERATURE: requireNumber(json.main.temp, "main.temp"),
    KEY_WIND: numberOrZero(json.wind && json.wind.speed),
    KEY_HUMIDITY: numberOrZero(json.main.humidity),
    KEY_CLOUDS: numberOrZero(json.clouds && json.clouds.all),
    KEY_CONDITION: condition
  };
}

/**
 * @param {ForecastResponse} json Only its first 3 hour slot is used.
 * @returns {import("./messaging").WatchMessage}
 */
function parseForecast(json) {
  const main = json.list[0].main;
  return {
    KEY_MAX: requireNumber(main.temp_max, "temp_max"),
    KEY_MIN: requireNumber(main.temp_min, "temp_min")
  };
}

/**
 * Runs one request. Only a timeout is reported to the watch, which then asks again at once: an immediate retry of,
 * say, a rejected API key would fail the same way. Never log the URL, the response or parse errors: they can hold the
 * API key or the location.
 * @param {string} url
 * @param {(json: any) => import("./messaging").WatchMessage} parse Throws if the response is unusable.
 * @param {string} label What is requested, for the log.
 */
function request(url, parse, label) {
  http.get(url, {
    success: (responseText) => {
      let message;
      try {
        message = parse(JSON.parse(responseText));
      } catch (_error) {
        log.error(`Unusable response for ${label}`);
        return;
      }
      messaging.send(message, label);
    },
    timeout: () => {
      log.warn(`Timed out requesting ${label}`);
      messaging.send({ KEY_TIMEOUT: 1 }, "timeout error");
    },
    failure: (reason) => {
      log.error(`Failed requesting ${label}: ${reason}`);
    }
  });
}

/** @param {{ latitude: number, longitude: number }} coords */
function update(coords) {
  const query = `?lat=${coords.latitude}&lon=${coords.longitude}&type=like&units=metric&APPID=${encodeURIComponent(API_KEY)}`;
  request(`${BASE_URL}weather${query}`, parseCurrent, "current weather");
  request(`${BASE_URL}forecast${query}`, parseForecast, "forecast");
}

module.exports = { update: update };
