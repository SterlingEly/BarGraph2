// ============================================================
// Bar Graph 2 — index.js (PebbleKit JS, runs on the phone)
//
// Relays settings between the config page and the watch, and keeps the last
// saved settings on the phone:
// - showConfiguration: open the config page (config.js, built on the
//   settings kit the other faces share) with the saved settings and the
//   watch's platform.
// - webviewclosed: parse what the page returned, save it, send it.
// - ready: resend the saved settings each time the face starts, so the watch
//   matches the phone (the watch also keeps its own copy in persistent
//   storage).
//
// Contract with the watch (src/main.c inbox_received): the keys below are the
// appKeys in appinfo.json. Colors go as 0xRRGGBB integers, booleans as 1 or 0.
// Never rename or renumber the keys: that would lose users' saved settings.
// Show24h (key 12) is retired: since 2026-12-09 the hour bar follows the watch's own 12/24h setting. An old
// saved value may linger on the phone, but toMessage() sends only the keys below, so it never reaches the watch.
// ============================================================
var buildUrl = require('./config').buildUrl;
// The conversion to the watch's values (message.js), shared with the settings page's live preview.
var Msg = require('./message');

// localStorage key for the saved settings object (JSON).
var STORE = 'bg2_settings';
var COLOR_KEYS = ['BackgroundColor', 'DateColor', 'HourDigitColor', 'MinuteDigitColor',
  'HourLineColor', 'MinuteLineColor', 'HourLitColor', 'MinuteLitColor',
  'HourDimColor', 'MinuteDimColor', 'HourTipColor', 'MinuteTipColor'];
var BOOL_KEYS = ['InvertBW', 'ShowTrack', 'CutLines', 'ShowTips', 'BtBuzz', 'DigitsCenter'];

// The watch's SDK platform name ('basalt', 'diorite', ...), or '' when the phone
// cannot say (for example in some emulators). The page (config.js) decides
// from it which sections to show; '' shows the color settings.
function getPlatform() {
  try {
    return Pebble.getActiveWatchInfo().platform || '';
  } catch (e) {
    return '';
  }
}

// `v` if it is a plain settings object, else {}. JSON.parse happily returns
// null, numbers, strings and arrays, and the code below expects an object:
// a stored "null" used to crash the 'ready' handler on every launch.
function asSettings(v) {
  return (v && typeof v === 'object' && !Array.isArray(v)) ? v : {};
}

// The saved settings object, or {} if nothing is saved or it cannot be read.
function load() {
  try { return asSettings(JSON.parse(localStorage.getItem(STORE) || '{}')); } catch (e) { return {}; }
}

// The checks every value must pass before it is saved or sent: a color is
// "#rrggbb", and a boolean is true/false (or 1/0, the form the watch uses).
// Anything else, such as the string "false" or an array, is not a setting.
// It used to count as "on" simply because it is truthy (2026-12-09 fix).
function isColor(v) { return typeof v === 'string' && /^#[0-9a-fA-F]{6}$/.test(v); }
function isBool(v) { return v === true || v === false || v === 1 || v === 0; }

// Called through Object.prototype so a settings key named "hasOwnProperty"
// cannot break the check.
function has(o, k) { return Object.prototype.hasOwnProperty.call(o, k); }

// `incoming` laid over `base`, keeping only values that pass the checks above.
// A bad value leaves the setting as it was in `base`, so one damaged field
// never wipes or flips a good saved one.
function merge(base, incoming) {
  var out = {}, i, k;
  for (k in base) if (has(base, k)) out[k] = base[k];
  for (i = 0; i < COLOR_KEYS.length; i++) {
    k = COLOR_KEYS[i];
    if (has(incoming, k) && isColor(incoming[k])) out[k] = incoming[k];
  }
  for (i = 0; i < BOOL_KEYS.length; i++) {
    k = BOOL_KEYS[i];
    if (has(incoming, k) && isBool(incoming[k])) out[k] = !!incoming[k];
  }
  return out;
}

// Settings object -> AppMessage dictionary. Only well-formed values of the
// keys above are sent; anything else is left out, and the watch keeps its
// current value for a missing key. The conversion itself is message.js's.
function toMessage(s) {
  var t = {}, i;
  for (i = 0; i < COLOR_KEYS.length; i++) if (isColor(s[COLOR_KEYS[i]])) t[COLOR_KEYS[i]] = s[COLOR_KEYS[i]];
  for (i = 0; i < BOOL_KEYS.length; i++) if (has(s, BOOL_KEYS[i]) && isBool(s[BOOL_KEYS[i]])) t[BOOL_KEYS[i]] = !!s[BOOL_KEYS[i]];
  return Msg.settingsMessage(t);
}

function send(s) {
  var m = toMessage(s);
  Pebble.sendAppMessage(m, function () {}, function (e) {
    console.log('Bar Graph 2: send failed ' + JSON.stringify(e));
  });
}

Pebble.addEventListener('ready', function () {
  var s = load();
  if (Object.keys(s).length) send(s);
});

Pebble.addEventListener('showConfiguration', function () {
  Pebble.openURL(buildUrl(getPlatform(), load()));
});

// The page closes with pebblejs://close#<URI-encoded JSON>. An empty or
// unparseable response (for example when the page is closed without saving),
// or JSON that is not a settings object, changes nothing. Otherwise the good
// values are laid over what was saved (see merge) and the result is saved and
// sent.
Pebble.addEventListener('webviewclosed', function (e) {
  if (!e || !e.response) return;
  var s;
  try { s = JSON.parse(decodeURIComponent(e.response)); } catch (err) { return; }
  if (asSettings(s) !== s) return;
  s = merge(load(), s);
  try { localStorage.setItem(STORE, JSON.stringify(s)); } catch (err2) {}
  send(s);
});
