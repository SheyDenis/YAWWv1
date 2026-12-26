// Listen for when an AppMessage is received
Pebble.addEventListener("appmessage", () => {
  console.log("AppMessage received!");
  getWeather();
});

// Listen for when the watchface is opened
Pebble.addEventListener("ready", () => {
  console.log("PebbleKit JS ready!");
});

/**
 * @param {string} url
 * @param {string} type HTTP method.
 * @param {(responseText: string) => void} callback
 */
const xhrRequest = (url, type, callback) => {
  const xhr = new XMLHttpRequest();
  xhr.timeout = 10000;
  xhr.ontimeout = () => {
    console.log("xhrRequest timed out.");
    const dictionary = {
      KEY_TIMEOUT: 1
    };
    Pebble.sendAppMessage(
      dictionary,
      () => {
        // Nothing to do on success.
      },
      () => {
        console.log("Error sending error to Pebble!");
      }
    );
  };
  xhr.onload = () => {
    callback(xhr.responseText);
  };
  xhr.open(type, url, true);
  xhr.send(null);
};

/** @param {GeolocationPosition} pos */
function locationSuccess(pos) {
  // Construct URL
  // Remember to change APPID
  const url = `http://api.openweathermap.org/data/2.5/weather?lat=${pos.coords.latitude}&lon=${pos.coords.longitude}&type=like&units=metric&APPID=YOURKEYHERE`;
  const url2 = `http://api.openweathermap.org/data/2.5/forecast?lat=${pos.coords.latitude}&lon=${pos.coords.longitude}&type=like&units=metric&APPID=YOURKEYHERE`;
  // Send request to OpenWeatherMap
  xhrRequest(url, "GET", (responseText) => {
    // responseText contains a JSON object with weather info
    const json = JSON.parse(responseText);

    const tzo = new Date().getTimezoneOffset();
    const sunrise = json.sys.sunrise - tzo * 60;
    const sunset = json.sys.sunset - tzo * 60;

    const temperature = Math.round(json.main.temp);
    /** @type {number} */
    let wind;
    /** @type {number} */
    let humidity;
    /** @type {number} */
    let clouds;

    try {
      wind = json.wind.speed;
    } catch (err) {
      wind = 0;
      console.log(err);
    }
    try {
      humidity = json.main.humidity;
    } catch (err) {
      humidity = 0;
      console.log(err);
    }
    try {
      clouds = json.clouds.all;
    } catch (err) {
      clouds = 0;
      console.log(err);
    }
    const condition = json.weather[0].main;

    const dictionary = {
      KEY_SUNRISE: sunrise,
      KEY_SUNSET: sunset,
      KEY_TEMPERATURE: temperature,
      KEY_WIND: wind,
      KEY_HUMIDITY: humidity,
      KEY_CLOUDS: clouds,
      KEY_CONDITION: condition
    };
    // Send to Pebble
    Pebble.sendAppMessage(
      dictionary,
      () => {
        console.log("Weather info sent to Pebble successfully!");
      },
      () => {
        console.log("Error sending weather info to Pebble!");
      }
    );
  });
  xhrRequest(url2, "GET", (responseText) => {
    // responseText contains a JSON object with weather info
    const json = JSON.parse(responseText);
    const maxtemp = Math.round(json.list[0].main.temp_max);
    const mintemp = Math.round(json.list[0].main.temp_min);
    const dictionary = {
      KEY_MAX: maxtemp,
      KEY_MIN: mintemp
    };
    Pebble.sendAppMessage(
      dictionary,
      () => {
        console.log("Weather info sent to Pebble successfully!");
      },
      () => {
        console.log("Error sending weather info to Pebble!");
      }
    );
  });
}

function locationError() {
  console.log("Error requesting location!");
  // This is being treated the same as timeout error so this will just stay named like this
  const dictionary = {
    KEY_TIMEOUT: 0
  };
  Pebble.sendAppMessage(
    dictionary,
    () => {
      console.log("Error sent to Pebble successfully!");
    },
    () => {
      console.log("Error sending error to Pebble!");
    }
  );
}

function getWeather() {
  navigator.geolocation.getCurrentPosition(locationSuccess, locationError, { maximumAge: 10000, timeout: 15000 });
}
