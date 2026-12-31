/** Tests of src/pkjs/http.js. */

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
    timeout: () => calls.push(["timeout"]),
    failure: (/** @type {string} */ reason) => calls.push(["failure", reason])
  });
  return { calls, xhr: env.requests[0] };
}

test("sends an asynchronous GET with a timeout", () => {
  const { calls, xhr } = send();
  assert.deepEqual([xhr.method, xhr.url, xhr.async, xhr.body, xhr.timeout], ["GET", "https://example.test/", true, null, 10000]);
  assert.deepEqual(calls, []);
});

test("status 200 is a success with its text", () => {
  const { calls, xhr } = send();
  xhr.respond("body");
  assert.deepEqual(calls, [["success", "body"]]);
});

test("any other status is a failure", () => {
  for (const status of [204, 401, 500]) {
    const { calls, xhr } = send();
    xhr.respond("body", status);
    assert.deepEqual(calls, [["failure", `HTTP status ${status}`]]);
  }
});

test("timeouts and network errors call their own handlers", () => {
  const timedOut = send();
  timedOut.xhr.ontimeout();
  assert.deepEqual(timedOut.calls, [["timeout"]]);
  const offline = send();
  offline.xhr.onerror();
  assert.deepEqual(offline.calls, [["failure", "network error"]]);
});
