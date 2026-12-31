/** Minimal HTTP client: the phone runtime has XMLHttpRequest but no fetch. */

/** Request timeout in ms. */
const TIMEOUT_MS = 10000;

/**
 * Sends a GET request. Exactly one of the handlers is called.
 * @param {string} url
 * @param {object} handlers
 * @param {(responseText: string) => void} handlers.success Status 200.
 * @param {() => void} handlers.timeout
 * @param {(reason: string) => void} handlers.failure Network error or any other status.
 */
function get(url, handlers) {
  const xhr = new XMLHttpRequest();
  xhr.timeout = TIMEOUT_MS;
  xhr.ontimeout = handlers.timeout;
  xhr.onload = () => {
    if (xhr.status === 200) {
      handlers.success(xhr.responseText);
    } else {
      handlers.failure(`HTTP status ${xhr.status}`);
    }
  };
  xhr.onerror = () => {
    handlers.failure("network error");
  };
  xhr.open("GET", url, true);
  xhr.send(null);
}

module.exports = { get: get };
