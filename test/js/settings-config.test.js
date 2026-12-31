/** Tests of src/pkjs/settings-config.js. */

const test = require("node:test");
const assert = require("node:assert/strict");
const fs = require("node:fs");
const path = require("node:path");
const { load } = require("./helpers");

/** The repository root. */
const ROOT = path.join(__dirname, "../..");
/** The settings' items: those with a message key. @type {any[]} */
const SETTINGS_ITEMS = load(0, "settings-config")
  .require("./settings-config")
  .filter((/** @type {any} */ item) => item.messageKey);

/** The value of a DEFAULT_* of constants.h. @param {string} name e.g. "WIND_UNIT" */
function watchDefault(name) {
  const header = fs.readFileSync(path.join(ROOT, "src/c/constants.h"), "utf8");
  const match = header.match(new RegExp(`#define DEFAULT_${name} (\\S+)`));
  assert.ok(match, name);
  return match[1];
}

test("every setting has a message key, and they are all on the page", () => {
  const keys = require(path.join(ROOT, "package.json")).pebble.messageKeys;
  const header = fs.readFileSync(path.join(ROOT, "src/c/settings.h"), "utf8");
  const struct = header.slice(header.indexOf("typedef struct Settings {"), header.indexOf("} Settings;"));
  const fields = [...struct.matchAll(/^ {2}[^/\n]*?(\w+)(?:\[\w+\])?;/gm)].map((match) => `KEY_${match[1].toUpperCase()}`);
  // Copied out of the sandbox, whose arrays deepStrictEqual tells apart.
  assert.deepEqual(Array.from(SETTINGS_ITEMS, (item) => item.messageKey).sort(), fields.sort());
  for (const field of fields) {
    assert.ok(field in keys, field);
  }
});

test("the defaults are the watch's", () => {
  // The list settings' defaults are the first of the enum, as their value 0 says.
  const first = { TEMPERATURE_UNIT: "TEMPERATURE_UNIT_CELSIUS", WIND_UNIT: "WIND_UNIT_METERS_PER_SECOND" };
  const lists = { ...first, FIRST_DAY_OF_WEEK: "FIRST_DAY_OF_WEEK_SUNDAY" };
  for (const item of SETTINGS_ITEMS) {
    const name = item.messageKey.replace("KEY_", "");
    if (name === "API_KEY") {
      assert.equal(watchDefault("OPEN_WEATHER_MAP_API_KEY"), '""');
      assert.equal(item.defaultValue, "");
    } else if (name === "LOG_LEVEL") {
      assert.equal(watchDefault(name), "LOG_LEVEL_INFO");
      assert.equal(item.defaultValue, 100);
    } else if (item.type === "select") {
      assert.equal(watchDefault(name), lists[/** @type {keyof typeof lists} */ (name)]);
      assert.equal(item.defaultValue, 0);
    } else {
      assert.equal(String(item.defaultValue), watchDefault(name), name);
    }
  }
});

test("each description ends with the default, except the API key's", () => {
  for (const item of SETTINGS_ITEMS) {
    if (item.messageKey === "KEY_API_KEY") {
      assert.ok(!item.description.includes("(default:"));
      continue;
    }
    let shown = String(item.defaultValue);
    if (item.type === "select") {
      shown = item.options.find((/** @type {any} */ option) => option.value === item.defaultValue).label;
    } else if (item.type === "toggle") {
      shown = item.defaultValue ? "on" : "off";
    }
    assert.ok(item.description.endsWith(`(default: ${shown})`), item.messageKey);
  }
});
