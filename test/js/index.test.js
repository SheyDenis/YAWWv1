/** Tests of src/pkjs/index.js. */

const test = require("node:test");
const assert = require("node:assert/strict");
const { SETTINGS, load, locate, weather } = require("./helpers");

test("loading registers the two listeners and does nothing else", () => {
  const env = load();
  assert.deepEqual(Object.keys(env.listeners).sort(), ["appmessage", "ready"]);
  assert.equal(env.locationRequests.length + env.requests.length + env.sent.length, 0);
});

test("a watch request asks for the location", () => {
  const env = load();
  env.listeners.appmessage({});
  assert.equal(env.locationRequests.length, 1);
  assert.deepEqual(env.locationRequests[0].options, { maximumAge: 10000, timeout: 15000 });
  assert.equal(env.requests.length, 0);
});

test("location failure sends KEY_TIMEOUT 0 and no requests", () => {
  const env = load();
  env.listeners.appmessage({});
  env.locationRequests[0].error({ code: 1 });
  assert.equal(env.requests.length, 0);
  assert.deepEqual(env.sent[0].dictionary, { KEY_TIMEOUT: 0 });
});

test("the current weather and the forecast are requested at the location", () => {
  const { requests } = locate();
  assert.equal(requests.length, 2);
  for (const [index, endpoint] of ["weather", "forecast"].entries()) {
    assert.equal(requests[index].method, "GET");
    assert.match(requests[index].url, new RegExp(`/data/2.5/${endpoint}\\?lat=48.8584&lon=2.2945&`));
  }
});

test("the current weather is sent to the watch, with local sunrise and sunset", () => {
  // UTC+1 has offset -60.
  const env = locate(-60);
  env.current.respond(weather());
  assert.deepEqual(env.sent[0].dictionary, {
    KEY_SUNRISE: 103600,
    KEY_SUNSET: 203600,
    KEY_TEMPERATURE: 11,
    KEY_WIND: 2,
    KEY_HUMIDITY: 50,
    KEY_CLOUDS: 40,
    KEY_CONDITION: "Clouds"
  });
});

test("the forecast gives the max and min of the first entry", () => {
  const env = locate();
  env.forecast.respond({ list: [{ main: { temp_max: 20.5, temp_min: 10.4 } }, { main: { temp_max: 99, temp_min: -99 } }] });
  assert.deepEqual(env.sent[0].dictionary, { KEY_MAX: 21, KEY_MIN: 10 });
});

test("each request that times out sends KEY_TIMEOUT 1", () => {
  const env = locate();
  for (const request of env.requests) {
    request.ontimeout();
    assert.deepEqual(env.sent.at(-1)?.dictionary, { KEY_TIMEOUT: 1 });
  }
  assert.equal(env.sent.length, 2);
});

test("the API key is masked in the logs, whether named or numbered", () => {
  const env = locate(0, Object.assign({ 11: SETTINGS.KEY_API_KEY }, SETTINGS));
  env.current.respond(weather());
  const logs = env.logs.join("\n");
  assert.ok(!logs.includes(SETTINGS.KEY_API_KEY));
  assert.match(logs, /AppMessage received: .*"KEY_API_KEY":"\*{4}"/);
  assert.match(logs, /Sending current weather: .*"KEY_TEMPERATURE":11/);
});

test("the watch's log level is applied, and an unknown one is reported", () => {
  const quiet = load();
  quiet.listeners.appmessage({ payload: { ...SETTINGS, KEY_LOG_LEVEL: "ERROR" } });
  assert.deepEqual(quiet.logs, []);
  const unknown = load();
  unknown.listeners.appmessage({ payload: { ...SETTINGS, KEY_LOG_LEVEL: "LOUD" } });
  assert.equal(unknown.logs[0], "[WARN] Unknown log level: LOUD");
});
