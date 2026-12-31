/** Tests of src/pkjs/settings-page.js. */

const test = require("node:test");
const assert = require("node:assert/strict");
const { load } = require("./helpers");

/** A fake of the page: what settingsPage() uses of Clay. */
function page() {
  const env = load(0, "settings-page");
  const location = { href: "" };
  Object.assign(env.context, { location, window: { returnTo: "mock://close#" } });

  /**
   * A fake item.
   * @param {string} [messageKey]
   * @param {unknown} [defaultValue]
   */
  function item(messageKey, defaultValue) {
    const fake = {
      messageKey: messageKey,
      config: { defaultValue },
      value: /** @type {unknown} */ ("changed"),
      click: () => undefined,
      $manipulatorTarget: [{ type: "password" }],
      /** @param {string} _event @param {() => undefined} handler */
      on: (_event, handler) => {
        fake.click = handler;
      },
      /** @param {unknown} value */
      set: (value) => {
        fake.value = value;
      }
    };
    return fake;
  }

  const items = {
    apiKey: item("KEY_API_KEY", ""),
    light: item("KEY_LIGHT_ON_START", true),
    show: item(),
    cancel: item(),
    reset: item()
  };
  const ids = { "show-api-key": items.show, cancel: items.cancel, reset: items.reset };
  env.require("./settings-page").call({
    EVENTS: { AFTER_BUILD: "AFTER_BUILD" },
    on: (/** @type {string} */ _event, /** @type {() => void} */ build) => build(),
    getItemById: (/** @type {keyof typeof ids} */ id) => ids[id],
    getItemByMessageKey: () => items.apiKey,
    getAllItems: () => Object.values(items)
  });
  return { ...items, location };
}

test("Show reveals the API key and hides it again", () => {
  const { apiKey, show } = page();
  const input = apiKey.$manipulatorTarget[0];
  show.click();
  assert.deepEqual([input.type, show.value], ["text", "Hide"]);
  show.click();
  assert.deepEqual([input.type, show.value], ["password", "Show"]);
});

test("Cancel closes the page without data", () => {
  const { cancel, location } = page();
  cancel.click();
  assert.equal(location.href, "mock://close#");
});

test("Reset fills in the defaults, without closing", () => {
  const { apiKey, light, show, reset, location } = page();
  reset.click();
  assert.deepEqual([apiKey.value, light.value, show.value], ["", true, "changed"]);
  assert.equal(location.href, "");
});
