/** Tests of src/pkjs/messaging.js. */

const test = require("node:test");
const assert = require("node:assert/strict");
const { load } = require("./helpers");

test("sends the dictionary and logs the outcome", () => {
  const env = load(0, "messaging");
  env.require("./log").setLevel("DEBUG");
  env.require("./messaging").send({ KEY_MAX: 1 }, "forecast");
  assert.deepEqual(env.sent[0].dictionary, { KEY_MAX: 1 });
  env.sent[0].success({});
  env.sent[0].failure({});
  assert.deepEqual(env.logs, [
    '[DEBUG] Sending forecast: {"KEY_MAX":1}',
    "[INFO] Sent forecast to Pebble",
    "[ERROR] Error sending forecast to Pebble!"
  ]);
});
