// ============================================================
// Bar Graph 2 -- settings page (built on the phone, shown as a data: URL)
//
// buildUrl(platform, current) returns the whole page (HTML, CSS and script) as a data: URL.
//   platform: the SDK platform name ('basalt', 'diorite', ...), or '' when the phone can't say (the page then
//             shows the color settings, as before).
//   current:  the saved settings object from index.js (may be empty; missing keys fall back to DEFAULTS).
// The layout, controls and color picker come from settings_kit.js, which Radium 2, TallBoy and Monogram share, so
// the faces' settings pages look and work alike. This file holds what is Bar Graph's own: its presets, its color
// tree, the black & white options, the 24-hour bar and its theme.
// On Save the page returns one settings object: the ten colors as '#rrggbb' strings and three booleans, the same
// shape as before 2026-12-04. index.js turns it into the AppMessage keys in appinfo.json.
// ============================================================
var K = require('./settings_kit');

// The "Classic" white-on-black look, used for any key nothing has saved yet.
var DEFAULTS = {
  BackgroundColor: '#000000', DateColor: '#ffffff', HourDigitColor: '#ffffff', MinuteDigitColor: '#ffffff',
  HourLineColor: '#ffffff', MinuteLineColor: '#ffffff', HourLitColor: '#ffffff', MinuteLitColor: '#ffffff',
  HourDimColor: '#000000', MinuteDimColor: '#000000', InvertBW: false, ShowTrack: false, Show24h: false
};

// Preset fields, in this order: background, date, hour digits, minute digits, hour lines, minute lines,
// hour filled, minute filled, hour unfilled, minute unfilled. Colors are 3-digit shorthand using the palette
// nibbles 0/5/a/f, so every preset stays inside the Pebble palette.
var KEYS_ORDER = ['BackgroundColor', 'DateColor', 'HourDigitColor', 'MinuteDigitColor', 'HourLineColor',
                  'MinuteLineColor', 'HourLitColor', 'MinuteLitColor', 'HourDimColor', 'MinuteDimColor'];
// P() sets every field; S() uses one color for both bars; D() is a dark background with separate hour and
// minute colors.
function P(l, bg, dt, hd, md, hl, ml, hf, mf, hu, mu) { return { label: l, v: [bg, dt, hd, md, hl, ml, hf, mf, hu, mu] }; }
function S(l, bg, text, lit, dim) { return P(l, bg, text, lit, lit, lit, lit, lit, lit, dim, dim); }
function D(l, tx, hc, mc, hd, md) { return P(l, '000', tx, hc, mc, hc, mc, hc, mc, hd, md); }
// 32 presets in four rows of eight. (To be narrowed with the other faces' color schemes.)
var PRESET_ROWS = [
  { label: 'Dark', items: [
    S('Classic', '000', 'fff', 'fff', '000'), S('Radium', '000', 'fff', '0f0', '050'), S('Scarlet', '000', 'fff', 'f00', '500'),
    S('Ember', '000', 'fff', 'f50', '500'), S('Cobalt', '000', 'fff', '05f', '005'), S('Volt', '000', 'fff', 'ff0', '550'),
    S('Violet', '000', 'fff', 'a5f', '505'), S('Slate', '000', 'fff', 'aaa', '555')] },
  { label: 'Dark, two-tone', items: [
    D('Ocean', 'fff', '0af', '0ff', '005', '055'), D('Aurora', 'fff', '0f5', 'a5f', '050', '505'),
    D('Solar', 'fff', 'ff0', 'f50', '550', '500'), D('Venom', 'fff', '5f0', 'f0a', '050', '500'),
    D('Reactor', 'fff', 'f50', '0ff', '500', '055'), D('Neon', 'fff', 'f0f', '0f5', '505', '050'),
    D('Blossom', 'fff', 'f5a', 'faa', '505', '500'), D('Prism', 'fff', 'f00', '05f', '500', '005')] },
  { label: 'Light', items: [
    S('Paper', 'fff', '000', '000', 'aaa'), S('Jade', 'fff', '000', '0a5', 'afa'), S('Sapphire', 'fff', '000', '05a', 'aaf'),
    S('Ruby', 'fff', '000', 'a00', 'faa'), S('Mint', 'fff', '000', '0aa', 'aff'), S('Rose', 'fff', '000', 'f05', 'faa'),
    S('Lavender', 'fff', '000', '55f', 'aaf'), S('Sepia', 'ffa', '550', 'a50', 'fa5')] },
  { label: 'Color', items: [
    S('Teal', '055', 'fff', 'fff', '0aa'), S('Flame', '500', 'fff', 'ff0', 'a00'), S('Midnight', '005', 'aff', '0af', '00a'),
    S('Forest', '050', 'fff', 'afa', '0a0'), S('Plum', '505', 'fff', 'faf', 'a0a'), S('Poison', '550', 'fff', 'ffa', 'aa0'),
    S('Ultraviolet', '50a', 'fff', '0ff', '55f'), S('Ash', '555', 'fff', 'fff', 'aaa')] }
];

// '#rgb' shorthand to '#rrggbb'.
function exp(c) { return '#' + c.charAt(0) + c.charAt(0) + c.charAt(1) + c.charAt(1) + c.charAt(2) + c.charAt(2); }

function buildUrl(platform, current) {
  var color = K.isColor(platform);
  current = current || {};
  var s = {}, k;
  for (k in DEFAULTS) s[k] = Object.prototype.hasOwnProperty.call(current, k) ? current[k] : DEFAULTS[k];

  // ----------------------------------------------------------------
  // PRESETS and COLORS (color watches). Each preset button shows its background, its filled hour and minute
  // colors as the pip, and its unfilled color as the edge. The tree mirrors the face: Text, Filled bars,
  // Unfilled bars, Lines, Background; a row with a swatch and children sets all its children (CASCADE below).
  // ----------------------------------------------------------------
  var presets = [];
  var presetRows = PRESET_ROWS.map(function(row) {
    return { label: row.label, presets: row.items.map(function(p) {
      presets.push(p.v.map(exp));
      var hf = exp(p.v[6]), mf = exp(p.v[7]);
      return { label: p.label, bg: exp(p.v[0]), edge: exp(p.v[8]), text: exp(p.v[1]),
               pip: hf === mf ? hf : 'linear-gradient(90deg,' + hf + ' 50%,' + mf + ' 50%)' };
    }) };
  });
  var colorTree = K.tree([
    { id: 'text', label: 'Text', key: 'TextAll', kids: [
      { label: 'Date', key: 'DateColor' },
      { id: 'digits', label: 'Digits', key: 'DigitsAll', kids: [
        { label: 'Hours', key: 'HourDigitColor' }, { label: 'Minutes', key: 'MinuteDigitColor' }] }] },
    { id: 'filled', label: 'Filled bars', key: 'FilledAll', kids: [
      { label: 'Hours', key: 'HourLitColor' }, { label: 'Minutes', key: 'MinuteLitColor' }] },
    { id: 'unfilled', label: 'Unfilled bars', key: 'UnfilledAll', kids: [
      { label: 'Hours', key: 'HourDimColor' }, { label: 'Minutes', key: 'MinuteDimColor' }] },
    { id: 'lines', label: 'Lines', key: 'LinesAll', kids: [
      { label: 'Hours', key: 'HourLineColor' }, { label: 'Minutes', key: 'MinuteLineColor' }] },
    { label: 'Background', key: 'BackgroundColor' }
  ]);

  // ----------------------------------------------------------------
  // DISPLAY (black & white watches: aplite, diorite, flint) and the 24-hour bar (every watch).
  // ----------------------------------------------------------------
  var look = color
    ? K.section('Presets', K.presetGrid(presetRows)) + K.section('Colors', colorTree)
    : K.section('Display',
        K.toggle('InvertBW', 'Black on white', s.InvertBW)
        + K.toggle('ShowTrack', 'Show unfilled track', s.ShowTrack)
        + K.note('The unfilled track is gray on black & white watches (experimental).'));
  var body = K.header('Bar Graph', '2')
    + look
    + K.section('Time', K.toggle('Show24h', '24-hour bar', s.Show24h)
                        + K.note('The hour bar fills across 24 hours instead of 12.'));

  // Page script. Values the page doesn't show (Invert and the track on a color watch) are sent back as saved.
  var colors = {};
  for (var i = 0; i < KEYS_ORDER.length; i++) colors[KEYS_ORDER[i]] = String(s[KEYS_ORDER[i]]).toLowerCase();
  var script = 'var SAVED=' + JSON.stringify({ InvertBW: !!s.InvertBW, ShowTrack: !!s.ShowTrack }) + ';'
    + 'var PRESETS=' + JSON.stringify(presets) + ',KEYS=' + JSON.stringify(KEYS_ORDER) + ';'
    + 'COLORS=' + JSON.stringify(colors) + ';'
    + 'CASCADE={TextAll:["DateColor","HourDigitColor","MinuteDigitColor"],DigitsAll:["HourDigitColor","MinuteDigitColor"],'
    +   'FilledAll:["HourLitColor","MinuteLitColor"],UnfilledAll:["HourDimColor","MinuteDimColor"],'
    +   'LinesAll:["HourLineColor","MinuteLineColor"]};'
    + 'LABELS={TextAll:"Text",DigitsAll:"Digits",FilledAll:"Filled bars",UnfilledAll:"Unfilled bars",LinesAll:"Lines",'
    +   'DateColor:"Date",HourDigitColor:"Hour digits",MinuteDigitColor:"Minute digits",HourLitColor:"Filled hours",'
    +   'MinuteLitColor:"Filled minutes",HourDimColor:"Unfilled hours",MinuteDimColor:"Unfilled minutes",'
    +   'HourLineColor:"Hour lines",MinuteLineColor:"Minute lines",BackgroundColor:"Background"};'
    // The "set all" swatches show the colors they hold, split in two.
    + 'function onColors(){var c=COLORS;K.split("TextAll",c.DateColor,c.HourDigitColor);'
    +   'K.split("DigitsAll",c.HourDigitColor,c.MinuteDigitColor);K.split("FilledAll",c.HourLitColor,c.MinuteLitColor);'
    +   'K.split("UnfilledAll",c.HourDimColor,c.MinuteDimColor);K.split("LinesAll",c.HourLineColor,c.MinuteLineColor);}'
    + 'function applyPreset(i){for(var j=0;j<KEYS.length;j++)COLORS[KEYS[j]]=PRESETS[i][j];K.paintAll();}'
    + 'function has(id){return !!document.getElementById(id);}'
    + 'function save(){var o={},k;for(k in COLORS)o[k]=COLORS[k];'
    +   'o.InvertBW=has("InvertBW")?!!tog("InvertBW"):SAVED.InvertBW;'
    +   'o.ShowTrack=has("ShowTrack")?!!tog("ShowTrack"):SAVED.ShowTrack;'
    +   'o.Show24h=!!tog("Show24h");K.close(o);}'
    + 'K.paintAll();';

  return K.dataUrl(K.page({
    title: 'Bar Graph 2',
    // Bar Graph's theme: its green-teal accent, and the title underlined by two short bars, one per column,
    // like the face's hour and minute bars.
    theme: { accent: '#22aa88', ink: '#ffffff',
             css: 'h1{font-weight:800}'
                + 'h1:after{content:"";display:block;width:64px;height:6px;margin:6px 0 8px;'
                + 'background:linear-gradient(90deg,#22aa88 46%,transparent 46%,transparent 54%,#22aa88 54%)}' },
    body: body,
    script: script,
    colors: color
  }));
}

module.exports = { buildUrl: buildUrl };
