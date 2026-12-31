/** Tests of src/pkjs/weather.js. */

const test = require("node:test");
const assert = require("node:assert/strict");
const { COORDS, SETTINGS, load, weather } = require("./helpers");

/**
 * Starts a weather update and returns its first pending request.
 * @param {number} [tzOffset]
 * @param {object} [settings]
 */
function update(tzOffset = 0, settings = SETTINGS) {
  const env = load(tzOffset, "weather");
  env.require("./weather").update(COORDS, settings);
  return { ...env, current: env.requests[0] };
}

/** A forecast response. @param {number} max @param {number} min */
function forecast(max, min) {
  return { list: [{ main: { temp_max: max, temp_min: min } }, { main: { temp_max: 99, temp_min: -99 } }] };
}

test("the forecast is requested after the current weather, both at the location and in metric units", () => {
  const env = update();
  const query = "?lat=48.8584&lon=2.2945&type=like&units=metric&APPID=mock-api-key";
  assert.equal(env.requests.length, 1);
  env.current.respond(weather());
  assert.deepEqual(
    env.requests.map((request) => request.url),
    [`https://api.openweathermap.org/data/2.5/weather${query}`, `https://api.openweathermap.org/data/2.5/forecast${query}`]
  );
});

test("the current weather and the max and min of the first forecast entry are sent in one message", () => {
  const env = update();
  env.current.respond(weather());
  assert.equal(env.sent.length, 0);
  env.requests[1].respond(forecast(20.5, 10.4));
  assert.deepEqual(
    env.sent.map((message) => message.dictionary),
    [
      {
        KEY_SUNRISE: 100000,
        KEY_SUNSET: 200000,
        KEY_TEMPERATURE: 11,
        KEY_WIND: 2,
        KEY_HUMIDITY: 50,
        KEY_CLOUDS: 40,
        KEY_CONDITION: "Clouds",
        KEY_MAX: 21,
        KEY_MIN: 10
      }
    ]
  );
});

test("sunrise and sunset are shifted by the timezone offset", () => {
  // UTC+1 has offset -60, UTC-1 has offset 60.
  for (const [tzOffset, shift] of [
    [-60, 3600],
    [60, -3600]
  ]) {
    const env = update(tzOffset);
    env.current.respond(weather());
    env.requests[1].respond(forecast(1, 1));
    assert.equal(env.sent[0].dictionary.KEY_SUNRISE, 100000 + shift);
    assert.equal(env.sent[0].dictionary.KEY_SUNSET, 200000 + shift);
  }
});

test("a failure of either request sends one KEY_TIMEOUT 1, and no weather", () => {
  for (const fail of [
    (/** @type {any} */ request) => request.ontimeout(),
    (/** @type {any} */ request) => request.onerror(),
    (/** @type {any} */ request) => request.respond({}, 401),
    (/** @type {any} */ request) => request.respond("<html>")
  ]) {
    for (const failing of [0, 1]) {
      const env = update();
      if (failing === 1) {
        env.current.respond(weather());
      }
      fail(env.requests[failing]);
      assert.equal(env.requests.length, failing + 1);
      assert.deepEqual(
        env.sent.map((message) => message.dictionary),
        [{ KEY_TIMEOUT: 1 }]
      );
    }
  }
});

test("values are rounded, and missing wind, humidity and clouds become 0", () => {
  const rounded = update();
  rounded.current.respond(weather({ wind: { speed: 3.6 } }));
  rounded.requests[1].respond(forecast(1, 1));
  assert.equal(rounded.sent[0].dictionary.KEY_WIND, 4);
  for (const overrides of [
    { main: { temp: 1 }, wind: undefined, clouds: undefined },
    { main: { temp: 1 }, wind: {}, clouds: {} }
  ]) {
    const env = update();
    env.current.respond(weather(overrides));
    env.requests[1].respond(forecast(1, 1));
    const { KEY_WIND, KEY_HUMIDITY, KEY_CLOUDS } = env.sent[0].dictionary;
    assert.deepEqual([KEY_WIND, KEY_HUMIDITY, KEY_CLOUDS], [0, 0, 0]);
  }
});

test("unusable responses are logged and send only the failure", () => {
  const env = update();
  for (const response of [
    "<html>",
    "null",
    {},
    weather({ sys: {} }),
    weather({ sys: { sunrise: 1 } }),
    weather({ main: {} }),
    weather({ weather: [] }),
    weather({ weather: [{}] })
  ]) {
    env.current.respond(response);
  }
  env.current.respond(weather());
  for (const response of [{}, { list: [] }, { list: [{ main: {} }] }, { list: [{ main: { temp_max: 1 } }] }]) {
    env.requests[1].respond(response);
  }
  assert.equal(env.sent.length, 12);
  assert.ok(env.sent.every((message) => message.dictionary.KEY_TIMEOUT === 1));
  assert.equal(env.logs.filter((line) => line.startsWith("[ERROR] Unusable response")).length, 12);
});

test("HTTP and network errors are logged without the location or the key", () => {
  const env = update();
  env.current.respond({ message: "Invalid API key" }, 401);
  env.current.onerror();
  assert.equal(env.logs.filter((line) => line.startsWith("[ERROR] Failed requesting")).length, 2);
  for (const secret of [SETTINGS.KEY_API_KEY, String(COORDS.latitude), String(COORDS.longitude)]) {
    assert.ok(!env.logs.join("\n").includes(secret), secret);
  }
});

test("temperatures and wind are converted to the requested units, then rounded", () => {
  // 10.6 C is 51.08 F (rounding first would give 52), and 3.4 m/s is 12.24 km/h (not 10.8).
  for (const [unit, wind] of [
    ["METERS_PER_SECOND", 3],
    ["KILOMETERS_PER_HOUR", 12],
    ["FEET_PER_SECOND", 11],
    ["MILES_PER_HOUR", 8]
  ]) {
    const env = update(0, { ...SETTINGS, KEY_TEMPERATURE_UNIT: "F", KEY_WIND_UNIT: unit });
    env.current.respond(weather({ main: { temp: 10.6 }, wind: { speed: 3.4 } }));
    env.requests[1].respond(forecast(20.5, -40));
    assert.equal(env.sent[0].dictionary.KEY_TEMPERATURE, 51);
    assert.equal(env.sent[0].dictionary.KEY_WIND, wind);
    assert.deepEqual([env.sent[0].dictionary.KEY_MAX, env.sent[0].dictionary.KEY_MIN], [69, -40]);
  }
});

test("unknown or missing units send only the failure", () => {
  for (const settings of [{}, { ...SETTINGS, KEY_TEMPERATURE_UNIT: "K" }, { ...SETTINGS, KEY_WIND_UNIT: "KNOTS" }]) {
    const env = update(0, settings);
    env.current.respond(weather());
    assert.deepEqual(
      env.sent.map((message) => message.dictionary),
      [{ KEY_TIMEOUT: 1 }]
    );
    assert.equal(env.logs[0], "[ERROR] Unusable response for current weather");
  }
});
