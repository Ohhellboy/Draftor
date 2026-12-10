// SPDX-License-Identifier: Apache-2.0
// Keep previously shared guide links on the current installation flow.
const destinations = Object.freeze({
  "#boot": "help/power-on.html",
  "#tf": "./#card-title",
  "#failure": "./#device-help",
  "#device-help": "./#device-help"
});
const destination = destinations[window.location.hash] || "./";
window.location.replace(new URL(destination, document.baseURI).href);
