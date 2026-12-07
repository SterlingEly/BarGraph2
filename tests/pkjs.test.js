// ============================================================
// Bar Graph 2 — phone-side (PebbleKit JS) settings tests.
//
// Run from the repo root with:  node tests/pkjs.test.js
//
// Loads src/pkjs/index.js in a sandbox with a fake Pebble object and a fake
// localStorage, then fires its events with good and bad input. The point is
// that damaged saved settings or an odd reply from the config page must never
// throw: before the fix, a stored "null" crashed the 'ready' handler on every
// launch, so saved settings were never resent to the watch.
// ============================================================
var assert = require('assert');
var fs = require('fs');
var path = require('path');
var vm = require('vm');

// Load index.js with `stored` as the saved settings string. Returns the
// registered event handlers plus logs of what was sent and saved.
function load(stored) {
  var h = { handlers: {}, sent: [], saved: [], opened: [] };
  var sandbox = {
    console: { log: function () {} },
    // config.js only builds the page URL; a stub that echoes its inputs is enough.
    require: function () {
      return { buildUrl: function (p, s) { return JSON.stringify({ platform: p, settings: s }); } };
    },
    localStorage: {
      getItem: function () { return stored; },
      setItem: function (k, v) { stored = v; h.saved.push(v); }
    },
    Pebble: {
      addEventListener: function (name, fn) { h.handlers[name] = fn; },
      getActiveWatchInfo: function () { return { platform: 'basalt' }; },
      openURL: function (u) { h.opened.push(JSON.parse(u)); },
      // JSON round trip: objects made inside the sandbox have a different
      // Object prototype, which deepStrictEqual would treat as a difference.
      sendAppMessage: function (m) { h.sent.push(JSON.parse(JSON.stringify(m))); }
    }
  };
  vm.runInNewContext(fs.readFileSync(path.join(__dirname, '../src/pkjs/index.js'), 'utf8'), sandbox);
  return h;
}

// 1. Damaged or odd saved settings: 'ready' and 'showConfiguration' must not
//    throw, must send nothing, and must open the page with empty settings, except the 24-hour bar, which shows
//    the phone's clock style until something is saved (a boolean either way).
[null, '', 'null', '42', '"text"', '[1,2]', '{not json'].forEach(function (stored) {
  var h = load(stored);
  h.handlers.ready();
  h.handlers.showConfiguration();
  assert.strictEqual(h.sent.length, 0, 'nothing sent for stored ' + stored);
  var opened = h.opened[0].settings;
  assert.deepStrictEqual(Object.keys(opened), ['Show24h'], 'only the 24h guess for stored ' + stored);
  assert.strictEqual(typeof opened.Show24h, 'boolean');
});

// 2. Odd replies from the page: cancelled, empty, non-object JSON, bad
//    encoding. None may throw, save or send.
var h = load(null);
[undefined, {}, { response: '' }, { response: 'CANCELLED' }, { response: 'null' },
 { response: '[]' }, { response: '7' }, { response: '%' }].forEach(function (e) {
  h.handlers.webviewclosed(e);
});
assert.strictEqual(h.saved.length, 0);
assert.strictEqual(h.sent.length, 0);

// 3. A normal save: well-formed values are saved and sent, malformed colors
//    are left out, and 'ready' resends the same values on the next launch.
h.handlers.webviewclosed({ response: encodeURIComponent(JSON.stringify(
  { BackgroundColor: '#00aa55', DateColor: 'red', Show24h: true, ShowTrack: false })) });
assert.strictEqual(h.saved.length, 1);
var expected = { BackgroundColor: 0x00aa55, Show24h: 1, ShowTrack: 0 };
assert.deepStrictEqual(h.sent.pop(), expected);
var again = load(h.saved[0]);
again.handlers.ready();
assert.deepStrictEqual(again.sent.pop(), expected);

console.log('Bar Graph 2 pkjs tests passed');
