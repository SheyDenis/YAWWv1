/** Fetches the weather from https://openweathermap.org/api and sends it to the watch. */
const http = require("./http");
const messaging = require("./messaging");

const BASE_URL = "http://api.openweathermap.org/data/2.5/";
// Remember to change APPID
const API_KEY = "YOURKEYHERE";

/**
 * @param {any} json The `weather` endpoint's response.
 * @returns {import("./messaging").WatchMessage}
 */
function parseCurrent(json) {
  // The watch formats sunrise and sunset with gmtime(), so it needs them shifted to local time.
  const offset = new Date().getTimezoneOffset() * 60;
  /** @type {number} */
  let wind;
  /** @type {number} */
  let humidity;
  /** @type {number} */
  let clouds;

  try {
    wind = json.wind.speed;
  } catch (err) {
    wind = 0;
    console.log(err);
  }
  try {
    humidity = json.main.humidity;
  } catch (err) {
    humidity = 0;
    console.log(err);
  }
  try {
    clouds = json.clouds.all;
  } catch (err) {
    clouds = 0;
    console.log(err);
  }

  return {
    KEY_SUNRISE: json.sys.sunrise - offset,
    KEY_SUNSET: json.sys.sunset - offset,
    KEY_TEMPERATURE: Math.round(json.main.temp),
    KEY_WIND: wind,
    KEY_HUMIDITY: humidity,
    KEY_CLOUDS: clouds,
    KEY_CONDITION: json.weather[0].main
  };
}

/**
 * @param {any} json The `forecast` endpoint's response. Only its first 3 hour slot is used.
 * @returns {import("./messaging").WatchMessage}
 */
function parseForecast(json) {
  const main = json.list[0].main;
  return {
    KEY_MAX: Math.round(main.temp_max),
    KEY_MIN: Math.round(main.temp_min)
  };
}

/**
 * @param {string} url
 * @param {(json: any) => import("./messaging").WatchMessage} parse
 * @param {string} label What is requested, for the log.
 */
function request(url, parse, label) {
  http.get(url, {
    success: (responseText) => {
      messaging.send(parse(JSON.parse(responseText)), label);
    },
    timeout: () => {
      console.log(`Timed out requesting ${label}`);
      messaging.send({ KEY_TIMEOUT: 1 }, "timeout error");
    }
  });
}

/** @param {{ latitude: number, longitude: number }} coords */
function update(coords) {
  const query = `?lat=${coords.latitude}&lon=${coords.longitude}&type=like&units=metric&APPID=${API_KEY}`;
  request(`${BASE_URL}weather${query}`, parseCurrent, "current weather");
  request(`${BASE_URL}forecast${query}`, parseForecast, "forecast");
}

module.exports = { update: update };
