/** The settings page's own behaviour. */

/**
 * Makes the Show, Cancel and Reset buttons work. Clay runs it inside the page, from its source: it can't use anything
 * from outside itself.
 * @this {any} Clay's ClayConfig.
 */
function settingsPage() {
  this.on(this.EVENTS.AFTER_BUILD, () => {
    const show = this.getItemById("show-api-key");
    show.on("click", () => {
      const input = this.getItemByMessageKey("KEY_API_KEY").$manipulatorTarget[0];
      const reveal = input.type === "password";
      input.type = reveal ? "text" : "password";
      show.set(reveal ? "Hide" : "Show");
    });
    // Closing without data changes nothing.
    this.getItemById("cancel").on("click", () => {
      location.href = /** @type {any} */ (window).returnTo || "pebblejs://close#";
    });
    // Only fills in the form: Save applies it.
    this.getItemById("reset").on("click", () => {
      for (const item of this.getAllItems()) {
        if (item.messageKey) {
          item.set(item.config.defaultValue);
        }
      }
    });
  });
}

module.exports = settingsPage;
