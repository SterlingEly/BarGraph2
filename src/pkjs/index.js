var buildUrl = require('./config').buildUrl;

var STORE = 'bg2_settings';
var COLOR_KEYS = ['BackgroundColor', 'DateColor', 'HourDigitColor', 'MinuteDigitColor',
  'HourLineColor', 'MinuteLineColor', 'HourLitColor', 'MinuteLitColor',
  'HourDimColor', 'MinuteDimColor'];
var BOOL_KEYS = ['InvertBW', 'ShowTrack', 'Show24h'];

function getPlatform() {
  try {
    var p = Pebble.getActiveWatchInfo().platform;
    return (p === 'aplite' || p === 'diorite' || p === 'flint') ? 'bw' : 'color';
  } catch (e) {
    return 'color';
  }
}

function parseSettings(raw, uriEncoded) {
  if (!raw) return {};
  try {
    var value = JSON.parse(uriEncoded ? decodeURIComponent(raw) : raw);
    return value && typeof value === 'object' && !Array.isArray(value) ? value : {};
  } catch (e) { return {}; }
}

function load() {
  try { return parseSettings(localStorage.getItem(STORE), false); } catch (e) { return {}; }
}

function toMessage(s) {
  var m = {}, i;
  for (i = 0; i < COLOR_KEYS.length; i++) {
    var c = s[COLOR_KEYS[i]];
    if (typeof c === 'string' && /^#[0-9a-fA-F]{6}$/.test(c)) m[COLOR_KEYS[i]] = parseInt(c.slice(1), 16);
  }
  for (i = 0; i < BOOL_KEYS.length; i++) {
    var value = s[BOOL_KEYS[i]];
    if (value === true || value === false || value === 1 || value === 0) {
      m[BOOL_KEYS[i]] = value ? 1 : 0;
    }
  }
  return m;
}

function send(s) {
  var m = toMessage(s);
  if (!Object.keys(m).length) return;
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

Pebble.addEventListener('webviewclosed', function (e) {
  if (!e || !e.response) return;
  var s = parseSettings(e.response, true);
  if (!Object.keys(toMessage(s)).length) return;
  try { localStorage.setItem(STORE, JSON.stringify(s)); } catch (err) {}
  send(s);
});
