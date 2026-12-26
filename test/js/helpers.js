// The phone code only uses globals and require(), so the tests run it in a vm sandbox with mocks.
const fs = require("node:fs");
const path = require("node:path");
const { pathToFileURL } = require("node:url");
const vm = require("node:vm");

const SOURCES = path.join(__dirname, "../../src/pkjs");

/**
 * A minimal CommonJS require() running the modules inside the sandbox, like the SDK's bundle does.
 * @param {vm.Context} context
 */
function loader(context) {
  /** @type {Map<string, { exports: any }>} */
  const cache = new Map();
  /** @param {string} name e.g. "./http" */
  function load(name) {
    let module = cache.get(name);
    if (!module) {
      module = { exports: {} };
      cache.set(name, module);
      const file = path.join(SOURCES, `${name}.js`);
      const wrapper = `(function (require, module, exports) {${fs.readFileSync(file, "utf8")}\n})`;
      vm.runInContext(wrapper, context, { filename: pathToFileURL(file).href })(load, module, module.exports);
    }
    return module.exports;
  }
  return load;
}

// The Eiffel Tower: mock locations are never anyone's real one.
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
 */

class XHR {
  method = "";
  url = "";
  async = false;
  /** @type {unknown} */
  body = undefined;
  timeout = 0;
  responseText = "";
  status = 0;
  onload = () => undefined;
  ontimeout = () => undefined;
  onerror = () => undefined;

  /** @param {XHR[]} opened */
  constructor(opened) {
    this.opened = opened;
  }
  /**
   * @param {string} method
   * @param {string} url
   * @param {boolean} async
   */
  open(method, url, async) {
    Object.assign(this, { method, url, async });
  }
  /** @param {unknown} body */
  send(body) {
    this.body = body;
    this.opened.push(this);
  }
  /**
   * @param {unknown} response
   * @param {number} [status]
   */
  respond(response, status = 200) {
    this.status = status;
    this.responseText = typeof response === "string" ? response : JSON.stringify(response);
    this.onload();
  }
}

// tzOffset is in minutes, as returned by Date.getTimezoneOffset().
function load(tzOffset = 0, entry = "index") {
  /** @type {Env} */
  const env = { listeners: {}, logs: [], sent: [], requests: [], locationRequests: [], require: () => undefined };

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
    console: { log: (/** @type {unknown} */ message) => env.logs.push(String(message)) },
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
      addEventListener: (/** @type {string} */ name, /** @type {(event: object) => void} */ callback) => {
        env.listeners[name] = callback;
      },
      /**
       * @param {Env["sent"][number]["dictionary"]} dictionary
       * @param {Env["sent"][number]["success"]} success
       * @param {Env["sent"][number]["failure"]} failure
       */
      sendAppMessage: (dictionary, success, failure) => env.sent.push({ dictionary: { ...dictionary }, success, failure })
    }
  });
  env.require = loader(context);
  env.require(`./${entry}`);
  return env;
}

// The watch's request with the default settings. The key is made up.
const SETTINGS = { KEY_API_KEY: "mock-api-key", KEY_TEMPERATURE_UNIT: "C", KEY_WIND_UNIT: "METERS_PER_SECOND", KEY_LOG_LEVEL: "DEBUG" };

// Runs the flow from the watch's message up to the two pending HTTP requests.
function locate(tzOffset = 0, payload = SETTINGS) {
  const env = load(tzOffset);
  env.listeners.appmessage({ payload });
  env.locationRequests[0].success({ coords: COORDS });
  const [current, forecast] = env.requests;
  return { ...env, current, forecast };
}

/** @param {Record<string, unknown>} [overrides] */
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
