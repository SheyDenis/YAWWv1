/** Fetches the weather from https://openweathermap.org/api and sends it to the watch. */
const http = require("./http");
const log = require("./log");
const messaging = require("./messaging");

/** The API's base URL. */
const BASE_URL = "https://api.openweathermap.org/data/2.5/";

/**
 * The watch's request. The unit names are those of the `*_to_string()` functions in src/c/units.c.
 * @typedef {object} Settings
 * @property {string} [KEY_API_KEY]
 * @property {string} [KEY_TEMPERATURE_UNIT]
 * @property {string} [KEY_WIND_UNIT]
 * @property {string} [KEY_LOG_LEVEL]
 */

/** How many of each unit a meter per second is. @type {Record<string, number | undefined>} */
const WIND_PER_METERS_PER_SECOND = {
  METERS_PER_SECOND: 1,
  KILOMETERS_PER_HOUR: 3.6,
  FEET_PER_SECOND: 3.28084,
  MILES_PER_HOUR: 2.23694
};

/**
 * Returns `value`, throwing if it is not a number.
 * @param {unknown} value
 * @param {string} name Field name, for the error.
 * @returns {number}
 */
function requireNumber(value, name) {
  if (typeof value !== "number") {
    throw new Error(`missing ${name}`);
  }
  return value;
}

/** Returns `value`, or 0 if it is not a number. @param {unknown} value */
function numberOrZero(value) {
  return typeof value === "number" ? value : 0;
}

/**
 * Converts a temperature of the response.
 * @param {unknown} value Celsius.
 * @param {string} name Field name, for the error.
 * @param {Settings} settings
 * @returns {number} In the requested unit, rounded as AppMessages hold integers.
 */
function temperature(value, name, settings) {
  const celsius = requireNumber(value, name);
  if (settings.KEY_TEMPERATURE_UNIT === "C") {
    return Math.round(celsius);
  }
  if (settings.KEY_TEMPERATURE_UNIT === "F") {
    return Math.round(celsius * 1.8 + 32);
  }
  throw new Error("unknown temperature unit");
}

/**
 * Converts a wind speed to the requested unit, rounded.
 * @param {unknown} value Meters per second, 0 if missing.
 * @param {Settings} settings
 */
function windSpeed(value, settings) {
  const factor = WIND_PER_METERS_PER_SECOND[String(settings.KEY_WIND_UNIT)];
  if (factor === undefined) {
    throw new Error("unknown wind unit");
  }
  return Math.round(numberOrZero(value) * factor);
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
 * Makes the message with the current weather.
 * @param {CurrentResponse} json
 * @param {Settings} settings
 * @returns {import("./messaging").WatchMessage}
 */
function parseCurrent(json, settings) {
  // The watch formats sunrise and sunset with gmtime(), so it needs them shifted to local time.
  const offset = new Date().getTimezoneOffset() * 60;
  const condition = json.weather[0].main;
  if (typeof condition !== "string") {
    throw new Error("missing weather[0].main");
  }
  return {
    KEY_SUNRISE: Math.round(requireNumber(json.sys.sunrise, "sys.sunrise")) - offset,
    KEY_SUNSET: Math.round(requireNumber(json.sys.sunset, "sys.sunset")) - offset,
    KEY_TEMPERATURE: temperature(json.main.temp, "main.temp", settings),
    KEY_WIND: windSpeed(json.wind && json.wind.speed, settings),
    KEY_HUMIDITY: Math.round(numberOrZero(json.main.humidity)),
    KEY_CLOUDS: Math.round(numberOrZero(json.clouds && json.clouds.all)),
    KEY_CONDITION: condition
  };
}

/**
 * Makes the message with the high and low temperatures.
 * @param {ForecastResponse} json Only its first 3 hour slot is used.
 * @param {Settings} settings
 * @returns {import("./messaging").WatchMessage}
 */
function parseForecast(json, settings) {
  const main = json.list[0].main;
  return {
    KEY_MAX: temperature(main.temp_max, "temp_max", settings),
    KEY_MIN: temperature(main.temp_min, "temp_min", settings)
  };
}

/**
 * Runs one request, and reports any failure to the watch, which counts it and limits the retries. Never log the URL,
 * the response or parse errors: they can hold the API key or the location.
 * @param {string} url
 * @param {(json: any) => import("./messaging").WatchMessage} parse Throws if the response is unusable.
 * @param {string} label What is requested, for the log.
 * @param {(message: import("./messaging").WatchMessage) => void} done Called with the parsed response.
 */
function request(url, parse, label, done) {
  /** Tells the watch that the update failed. */
  const fail = () => messaging.send({ KEY_TIMEOUT: 1 }, "weather error");
  http.get(url, {
    success: (responseText) => {
      let message;
      try {
        message = parse(JSON.parse(responseText));
      } catch (_error) {
        log.error(`Unusable response for ${label}`);
        fail();
        return;
      }
      done(message);
    },
    timeout: () => {
      log.warn(`Timed out requesting ${label}`);
      fail();
    },
    failure: (reason) => {
      log.error(`Failed requesting ${label}: ${reason}`);
      fail();
    }
  });
}

/**
 * Requests the current weather, then the forecast, and sends both to the watch in one message, so that it never takes
 * half an update for a whole one.
 * @param {{ latitude: number, longitude: number }} coords
 * @param {Settings} settings
 */
function update(coords, settings) {
  const key = encodeURIComponent(settings.KEY_API_KEY || "");
  const query = `?lat=${coords.latitude}&lon=${coords.longitude}&type=like&units=metric&APPID=${key}`;
  request(
    `${BASE_URL}weather${query}`,
    (json) => parseCurrent(json, settings),
    "current weather",
    (message) => {
      request(
        `${BASE_URL}forecast${query}`,
        (json) => parseForecast(json, settings),
        "forecast",
        (forecast) => {
          message.KEY_MAX = forecast.KEY_MAX;
          message.KEY_MIN = forecast.KEY_MIN;
          messaging.send(message, "weather");
        }
      );
    }
  );
}

module.exports = { update: update };
