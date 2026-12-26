/** Minimal HTTP client: the phone runtime has XMLHttpRequest but no fetch. */

const TIMEOUT_MS = 10000;

/**
 * Sends a GET request.
 * @param {string} url
 * @param {object} handlers
 * @param {(responseText: string) => void} handlers.success
 * @param {() => void} handlers.timeout
 */
function get(url, handlers) {
  const xhr = new XMLHttpRequest();
  xhr.timeout = TIMEOUT_MS;
  xhr.ontimeout = handlers.timeout;
  xhr.onload = () => {
    handlers.success(xhr.responseText);
  };
  xhr.open("GET", url, true);
  xhr.send(null);
}

module.exports = { get: get };
