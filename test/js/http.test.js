const test = require("node:test");
const assert = require("node:assert/strict");
const { load } = require("./helpers");

/** Sends a request and records which handler was called with what. */
function send() {
  const env = load(0, "http");
  /** @type {string[][]} */
  const calls = [];
  env.require("./http").get("https://example.test/", {
    success: (/** @type {string} */ text) => calls.push(["success", text]),
    timeout: () => calls.push(["timeout"])
  });
  return { calls, xhr: env.requests[0] };
}

test("sends an asynchronous GET with a timeout", () => {
  const { calls, xhr } = send();
  assert.deepEqual([xhr.method, xhr.url, xhr.async, xhr.body, xhr.timeout], ["GET", "https://example.test/", true, null, 10000]);
  assert.deepEqual(calls, []);
});

test("a response is a success with its text", () => {
  const { calls, xhr } = send();
  xhr.respond("body");
  assert.deepEqual(calls, [["success", "body"]]);
});

test("a timeout calls its own handler", () => {
  const { calls, xhr } = send();
  xhr.ontimeout();
  assert.deepEqual(calls, [["timeout"]]);
});
