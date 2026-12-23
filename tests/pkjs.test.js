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
//    throw, must send nothing, and must open the page with empty settings.
[null, '', 'null', '42', '"text"', '[1,2]', '{not json'].forEach(function (stored) {
  var h = load(stored);
  h.handlers.ready();
  h.handlers.showConfiguration();
  assert.strictEqual(h.sent.length, 0, 'nothing sent for stored ' + stored);
  var opened = h.opened[0].settings;
  assert.deepStrictEqual(Object.keys(opened), [], 'empty settings for stored ' + stored);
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
  { BackgroundColor: '#00aa55', DateColor: 'red', CutLines: true, ShowTrack: false })) });
assert.strictEqual(h.saved.length, 1);
var expected = { BackgroundColor: 0x00aa55, ShowTrack: 0, CutLines: 1 };
assert.deepStrictEqual(h.sent.pop(), expected);
var again = load(h.saved[0]);
again.handlers.ready();
assert.deepStrictEqual(again.sent.pop(), expected);

// 4. Bad values in a reply (BG2-LUM-01): strings, arrays and malformed
//    colors are not settings. They are neither saved nor sent, and the last
//    good saved value for that key is kept.
var b = load(JSON.stringify({ BackgroundColor: '#112233', ShowTrack: true, CutLines: false }));
b.handlers.webviewclosed({ response: encodeURIComponent(JSON.stringify(
  { ShowTrack: 'false', CutLines: '0', InvertBW: [], BackgroundColor: '#zzzzzz', DateColor: '#ABCDEF' })) });
assert.deepStrictEqual(b.sent.pop(), { BackgroundColor: 0x112233, DateColor: 0xabcdef, ShowTrack: 1, CutLines: 0 });
assert.deepStrictEqual(JSON.parse(b.saved.pop()),
  { BackgroundColor: '#112233', ShowTrack: true, CutLines: false, DateColor: '#ABCDEF' });

// 5. The page builder (ARLO-BAR-02): a damaged saved value can't end the
//    page's inline script early, and a non-color value falls back to the default.
var buildUrl = require('../src/pkjs/config.js').buildUrl;
var url = buildUrl('basalt', { BackgroundColor: '</script><b>x', ShowTrack: true });
var html = decodeURIComponent(url.slice(url.indexOf(',') + 1));
assert.strictEqual(html.split('</script>').length - 1, (html.match(/<script/g) || []).length,
  'only real script tags are closed');
assert.ok(html.indexOf('<b>x') < 0, 'damaged value not echoed into the page');

// 6. "Cut lines into filled bars" (CutLines, 2026-12-09): on by default and shown on color watches only;
//    black & white watches always cut, so the toggle is left off their page. Off is sent to the watch as 0.
function page(platform, saved) { var u = buildUrl(platform, saved); return decodeURIComponent(u.slice(u.indexOf(',') + 1)); }
assert.ok(page('basalt', {}).indexOf('id="CutLines" checked') >= 0, 'on by default on color watches');
assert.ok(page('basalt', { CutLines: false }).indexOf('id="CutLines">') >= 0, 'a saved off shows as off');
assert.ok(page('diorite', {}).indexOf('id="CutLines"') < 0, 'not offered on black & white watches');
var c = load('{}');
c.handlers.webviewclosed({ response: encodeURIComponent(JSON.stringify({ CutLines: false })) });
assert.deepStrictEqual(c.sent.pop(), { CutLines: 0 });

// 7. Damaged saved switches on the page (BG2-LUM2-01 / AR2-BAR-01, 2026-12-13): a value that isn't a real
//    boolean shows the default, so a Save with no change can't turn it on. Tips follow only a valid old ShowTrack.
var bad = page('basalt', { ShowTrack: 'false', BtBuzz: '0', InvertBW: 'false' });
assert.ok(bad.indexOf('"ShowTrack":false') >= 0, 'a damaged ShowTrack shows as the default, off');
assert.ok(bad.indexOf('"ShowTips":false') >= 0, 'tips do not follow a damaged ShowTrack');
assert.ok(bad.indexOf('id="BtBuzz" checked') >= 0, 'a damaged BtBuzz shows as the default, on');
// 2026-12-23: unfilled bars and tips default on for Time 2 and Round 2 only, and a saved value still wins.
assert.ok(page('emery', {}).indexOf('"ShowTrack":true,"ShowTips":true') >= 0, 'Time 2 defaults both on');
assert.ok(page('gabbro', {}).indexOf('"ShowTrack":true,"ShowTips":true') >= 0, 'Round 2 defaults both on');
['basalt', 'chalk', 'diorite', 'flint', 'aplite'].forEach(function (p) {
  assert.ok(page(p, {}).indexOf('"ShowTrack":false,"ShowTips":false') >= 0, p + ' defaults both off');
});
assert.ok(page('emery', { ShowTrack: false, ShowTips: false }).indexOf('"ShowTrack":false,"ShowTips":false') >= 0,
  'a saved choice beats the Time 2 default');
var good = page('basalt', { ShowTrack: 1, BtBuzz: 0 });
assert.ok(good.indexOf('"ShowTrack":true') >= 0 && good.indexOf('"ShowTips":true') >= 0, 'the watch form 1 counts');
assert.ok(good.indexOf('id="BtBuzz">') >= 0, 'the watch form 0 counts');

console.log('Bar Graph 2 pkjs tests passed');
