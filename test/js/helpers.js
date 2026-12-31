/**
 * The tests' mocks. The phone code only uses globals and require(), so they run it in a vm sandbox.
 */

const fs = require("node:fs");
const path = require("node:path");
const { pathToFileURL } = require("node:url");
const vm = require("node:vm");

/** The repository root. */
const ROOT = path.join(__dirname, "../..");
/** The directory of the phone code. */
const SOURCES = path.join(ROOT, "src/pkjs");
/** The phone code's dependency, as it ships: already bundled into one file. */
const CLAY = path.join(ROOT, "node_modules/@rebble/clay/src/js/index.js");
/** package.json's `messageKeys`, which the SDK makes the `message_keys` module from. */
const MESSAGE_KEYS = require(path.join(ROOT, "package.json")).pebble.messageKeys;

/**
 * A minimal CommonJS require() running the modules inside the sandbox, like the SDK's bundle does.
 * @param {vm.Context} context
 */
function loader(context) {
  /** @type {Map<string, { exports: any }>} */
  const cache = new Map([["message_keys", { exports: MESSAGE_KEYS }]]);
  /** Loads a module once. @param {string} name e.g. "./http" */
  function load(name) {
    let module = cache.get(name);
    if (!module) {
      module = { exports: {} };
      cache.set(name, module);
      const file = name === "@rebble/clay" ? CLAY : path.join(SOURCES, `${name}.js`);
      const wrapper = `(function (require, module, exports) {${fs.readFileSync(file, "utf8")}\n})`;
      vm.runInContext(wrapper, context, { filename: pathToFileURL(file).href })(load, module, module.exports);
    }
    return module.exports;
  }
  return load;
}

/** The Eiffel Tower: mock locations are never anyone's real one. */
const COORDS = { latitude: 48.8584, longitude: 2.2945 };

/**
 * The sandbox's mocks and everything the script did with them.
 * @typedef {object} Env
 * @property {Record<string, (event: object) => void>} listeners
 * @property {string[]} logs
 * @property {(name: string) => any} require Loads a module of src/pkjs.
 * @property {{ dictionary: Record<string, unknown>, success: (e: object) => void, failure: (e: object) => void }[]} sent
 * @property {XHR[]} requests
 * @property {{ success: (position: object) => void, error: (err: object) => void, options: object }[]} locationRequests
 * @property {string[]} opened The URLs of openURL().
 * @property {Map<string, string>} storage The localStorage.
 * @property {Record<string, any>} context The sandbox's globals.
 */

/** A mock XMLHttpRequest, which the test answers with respond() or the on* handlers. */
class XHR {
  /** open()'s method. */
  method = "";
  /** open()'s URL. */
  url = "";
  /** open()'s async flag. */
  async = false;
  /** send()'s body. @type {unknown} */
  body = undefined;
  /** Set by the code under test, in ms. */
  timeout = 0;
  /** The response's body. */
  responseText = "";
  /** The HTTP status. */
  status = 0;
  /** Called on a response. */
  onload = () => undefined;
  /** Called on a timeout. */
  ontimeout = () => undefined;
  /** Called on a network error. */
  onerror = () => undefined;

  /** Sent requests are added to `opened`. @param {XHR[]} opened */
  constructor(opened) {
    this.opened = opened;
  }
  /**
   * Records the request.
   * @param {string} method
   * @param {string} url
   * @param {boolean} async
   */
  open(method, url, async) {
    Object.assign(this, { method, url, async });
  }
  /** Records the body and the request. @param {unknown} body */
  send(body) {
    this.body = body;
    this.opened.push(this);
  }
  /**
   * Answers the request.
   * @param {unknown} response
   * @param {number} [status]
   */
  respond(response, status = 200) {
    this.status = status;
    this.responseText = typeof response === "string" ? response : JSON.stringify(response);
    this.onload();
  }
}

/**
 * Runs a module of src/pkjs in a new sandbox.
 * @param {number} [tzOffset] Minutes, as returned by Date.getTimezoneOffset().
 * @param {string} [entry] The module to load.
 * @param {string} [platform] Pebble.platform: "pypkjs" in the emulator.
 */
function load(tzOffset = 0, entry = "index", platform = undefined) {
  /** @type {Env} */
  const env = {
    listeners: {},
    logs: [],
    sent: [],
    requests: [],
    locationRequests: [],
    opened: [],
    storage: new Map(),
    context: {},
    require: () => undefined
  };
  /** @type {Map<string, ((event: object) => void)[]>} */
  const callbacks = new Map();
  /** @param {unknown} message */
  const log = (message) => env.logs.push(String(message));

  const context = vm.createContext({
    XMLHttpRequest: class extends XHR {
      constructor() {
        super(env.requests);
      }
    },
    Date: class {
      getTimezoneOffset() {
        return tzOffset;
      }
    },
    console: { log: log, warn: log, error: log },
    localStorage: {
      getItem: (/** @type {string} */ key) => env.storage.get(key) || null,
      setItem: (/** @type {string} */ key, /** @type {string} */ value) => env.storage.set(key, value)
    },
    navigator: {
      geolocation: {
        // Objects made inside the sandbox are copied, so deepStrictEqual doesn't trip on their foreign prototype.
        /**
         * @param {Env["locationRequests"][number]["success"]} success
         * @param {Env["locationRequests"][number]["error"]} error
         * @param {object} options
         */
        getCurrentPosition: (success, error, options) => env.locationRequests.push({ success, error, options: { ...options } })
      }
    },
    Pebble: {
      platform: platform,
      getAccountToken: () => "",
      getWatchToken: () => "",
      openURL: (/** @type {string} */ url) => env.opened.push(url),
      addEventListener: (/** @type {string} */ name, /** @type {(event: object) => void} */ callback) => {
        // Both Clay and the phone code listen for "ready".
        const all = [...(callbacks.get(name) || []), callback];
        callbacks.set(name, all);
        env.listeners[name] = (event) => {
          for (const each of all) {
            each(event);
          }
        };
      },
      /**
       * @param {Env["sent"][number]["dictionary"]} dictionary
       * @param {Env["sent"][number]["success"]} success
       * @param {Env["sent"][number]["failure"]} failure
       */
      sendAppMessage: (dictionary, success, failure) => env.sent.push({ dictionary: { ...dictionary }, success, failure })
    }
  });
  env.context = context;
  env.require = loader(context);
  env.require(`./${entry}`);
  return env;
}

/** The watch's request with the default settings. The key is made up. */
const SETTINGS = { KEY_API_KEY: "mock-api-key", KEY_TEMPERATURE_UNIT: "C", KEY_WIND_UNIT: "METERS_PER_SECOND", KEY_LOG_LEVEL: "DEBUG" };

/**
 * Runs the flow from the watch's message up to the two pending HTTP requests.
 * @param {number} [tzOffset]
 * @param {object} [payload]
 */
function locate(tzOffset = 0, payload = SETTINGS) {
  const env = load(tzOffset);
  env.listeners.appmessage({ payload });
  env.locationRequests[0].success({ coords: COORDS });
  const [current, forecast] = env.requests;
  return { ...env, current, forecast };
}

/** A current weather response. @param {Record<string, unknown>} [overrides] */
function weather(overrides) {
  return {
    sys: { sunrise: 100000, sunset: 200000 },
    main: { temp: 10.5, humidity: 50 },
    wind: { speed: 2 },
    clouds: { all: 40 },
    weather: [{ main: "Clouds" }, { main: "Rain" }],
    ...overrides
  };
}

module.exports = { COORDS, SETTINGS, load, locate, weather };
