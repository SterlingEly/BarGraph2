// Writes the face's real settings page, once per watch, to OUT_DIR/<face>_<platform>.html.
//
// It loads the face's own phone code (src/pkjs/index.js) in a stub Pebble
// environment, asks it to open its settings, and saves the page it opens.
// The page includes the live preview (the face's own drawing code), so
// themeshots.js can photograph other looks from it, pixel for pixel.
//
// Build the face first (`pebble build`): message keys come from build/js.
//
//   node settings_pages.js REPO_DIR OUT_DIR
const fs = require('fs'), path = require('path'), Module = require('module');
const [repo, out] = process.argv.slice(2);
const face = path.basename(path.resolve(repo)).toLowerCase();
const PLATS = ['aplite', 'basalt', 'chalk', 'diorite', 'emery', 'flint', 'gabbro'];
fs.mkdirSync(out, { recursive: true });
const dir = path.join(path.resolve(repo), 'src/pkjs');
const keys = JSON.parse(fs.readFileSync(path.join(path.resolve(repo), 'build/js/message_keys.json'), 'utf8'));
const mk = path.join(path.resolve(out), 'message_keys.json');
fs.writeFileSync(mk, JSON.stringify(keys));
for (const plat of PLATS) {
  const handlers = {}; let opened = null;
  // Just enough of the phone environment for the settings code to run.
  global.localStorage = { _s: {}, getItem(k) { return this._s[k] || null; }, setItem(k, v) { this._s[k] = String(v); }, removeItem(k) { delete this._s[k]; } };
  global.Pebble = {
    addEventListener(e, h) { handlers[e] = h; }, openURL(u) { opened = u; },
    getActiveWatchInfo() { return { platform: plat, model: 'x' }; }, sendAppMessage() {}, showSimpleNotificationOnPebble() {},
    getAccountToken() { return 't'; }, getWatchToken() { return 'w'; }
  };
  global.navigator = { geolocation: { getCurrentPosition() {} } };
  global.XMLHttpRequest = function () { this.open = () => {}; this.send = () => {}; };
  // The face's code reads its message keys with require('message_keys').
  const orig = Module._resolveFilename;
  Module._resolveFilename = function (req, ...a) { return req === 'message_keys' ? mk : orig.call(this, req, ...a); };
  for (const k of Object.keys(require.cache)) if (k.startsWith(dir)) delete require.cache[k];
  require(path.join(dir, 'index.js'));
  handlers.showConfiguration && handlers.showConfiguration({});
  Module._resolveFilename = orig;
  if (!opened) { console.log(plat, 'no settings page opened'); continue; }
  const html = decodeURIComponent(opened.replace(/^data:text\/html[^,]*,/, ''));
  fs.writeFileSync(path.join(out, face + '_' + plat + '.html'), html);
  console.log(plat, html.length, 'bytes');
}
