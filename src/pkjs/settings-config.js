/**
 * The settings page, in Clay's format. The message keys, the values and the defaults match src/c/settings.h and
 * src/c/constants.h.
 */

/**
 * A setting chosen from a list. The values are those of the watch's enum.
 * @param {string} messageKey
 * @param {string} label
 * @param {string} description
 * @param {string[]} names The options, in the order of the enum.
 * @param {number[]} [values] The enum's values, if they aren't 0, 1, 2...
 * @param {number} [defaultValue]
 */
function select(messageKey, label, description, names, values, defaultValue = 0) {
  const options = names.map((name, index) => ({ label: name, value: values ? values[index] : index }));
  return {
    type: "select",
    messageKey: messageKey,
    label: label,
    description: `${description} (default: ${options.filter((option) => option.value === defaultValue)[0].label})`,
    defaultValue: defaultValue,
    serializeValueAs: "integer",
    options: options
  };
}

/**
 * An on or off setting.
 * @param {string} messageKey
 * @param {string} label
 * @param {string} description
 * @param {boolean} defaultValue
 */
function toggle(messageKey, label, description, defaultValue) {
  return {
    type: "toggle",
    messageKey: messageKey,
    label: label,
    description: `${description} (default: ${defaultValue ? "on" : "off"})`,
    defaultValue: defaultValue
  };
}

/**
 * A whole number setting, from 0.
 * @param {string} messageKey
 * @param {string} label
 * @param {string} description
 * @param {number} defaultValue
 * @param {number} max
 */
function number(messageKey, label, description, defaultValue, max) {
  return {
    type: "input",
    messageKey: messageKey,
    label: label,
    description: `${description} (default: ${defaultValue})`,
    defaultValue: defaultValue,
    serializeValueAs: "integer",
    attributes: { type: "number", min: 0, max: max, step: 1, required: "required" }
  };
}

module.exports = [
  {
    type: "input",
    messageKey: "KEY_API_KEY",
    label: "OpenWeatherMap API key",
    description: "Your key from openweathermap.org. No weather is fetched without one.",
    defaultValue: "",
    attributes: {
      type: "password",
      placeholder: "Tap to enter",
      maxlength: 63,
      autocomplete: "off",
      autocapitalize: "off",
      spellcheck: "false"
    }
  },
  { type: "button", id: "show-api-key", defaultValue: "Show" },
  select("KEY_TEMPERATURE_UNIT", "Temperature unit", "The unit temperatures are shown in.", ["Celsius", "Fahrenheit"]),
  select("KEY_WIND_UNIT", "Wind unit", "The unit wind speeds are shown in.", ["m/s", "km/h", "ft/s", "mph"]),
  select("KEY_FIRST_DAY_OF_WEEK", "First day of the week", "The day each week of the calendar starts on.", ["Sunday", "Monday"]),
  toggle("KEY_VIBRATE_ON_CONNECT", "Vibrate on connect", "Vibrate when Bluetooth connects.", true),
  toggle("KEY_VIBRATE_ON_DISCONNECT", "Vibrate on disconnect", "Vibrate when Bluetooth disconnects.", true),
  toggle("KEY_VIBRATE_ON_ERROR", "Vibrate on error", "Vibrate once the retries of a failed weather update are used up.", false),
  toggle("KEY_LIGHT_ON_START", "Light on start", "Turn the backlight on when the watchface starts.", true),
  toggle("KEY_HIGHLIGHT_OLD_WEATHER", "Highlight old weather", "Highlight the update time once the retries are used up.", true),
  number("KEY_WEATHER_MAX_RETRIES", "Weather retries", "How often a failed weather update is retried at once, 0 to 50.", 10, 50),
  number(
    "KEY_VIBRATE_CHIME_INTERVAL",
    "Chime interval",
    "Vibrate at the minutes of each hour divisible by this, 0 to 60: 60 is hourly, 15 each quarter, 0 never.",
    0,
    60
  ),
  number(
    "KEY_WEATHER_UPDATE_INTERVAL",
    "Weather update interval",
    "Update the weather at the minutes of each hour divisible by this, 0 to 60. 0 updates only when the watchface starts.",
    30,
    60
  ),
  select(
    "KEY_LOG_LEVEL",
    "Log level",
    "How much the watch and the phone log. Debug and Debug verbose are not recommended, as they may drain the battery: " +
      '<a href="https://developer.repebble.com/guides/debugging/debugging-with-app-logs/#avoid-excessive-logging">the official docs</a> ' +
      "warn that logging over Bluetooth can be power-hungry while Developer Connection is on and the logs are being viewed.",
    ["Off", "Error", "Warning", "Info", "Debug", "Debug verbose"],
    [0, 1, 50, 100, 200, 255],
    100
  ),
  { type: "submit", defaultValue: "Save" },
  { type: "button", id: "cancel", defaultValue: "Cancel" },
  { type: "button", id: "reset", defaultValue: "Reset to default" }
];
