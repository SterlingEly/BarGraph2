// ============================================================
// Bar Graph 2 -- settings page (built on the phone, shown as a data: URL)
//
// buildUrl(platform, current) returns the whole page (HTML, CSS and script) as a data: URL.
//   platform: the SDK platform name ('basalt', 'diorite', ...), or '' when the phone can't say (the page then
//             shows the color settings, as before).
//   current:  the saved settings object from index.js (may be empty; missing keys fall back to DEFAULTS).
// The layout, controls and color picker come from settings_kit.js, which Radium 2, TallBoy and Monogram share, so
// the faces' settings pages look and work alike. This file holds what is Bar Graph's own: its presets, its color
// tree, its switches (layout, unfilled bars, tips, cut lines, the black & white theme, the Bluetooth buzz) and its
// look. The presets are the shared 32 (settings_kit.js THEMES), mapped onto Bar Graph's colors below.
// On Save the page returns one settings object: the twelve colors as '#rrggbb' strings and six booleans.
// index.js turns it into the AppMessage keys in appinfo.json.
// ============================================================
var K = require('./settings_kit');
var Preview = require('./preview');   // the live preview at the top of the page

// Used for any key nothing has saved yet; main.c prv_default_settings() holds the same values. The colors are the
// Fire & Ice preset as mapped below (red-orange hours against cyan minutes, lighter digits, lines and tips), the
// default since 2026-12-09; Classic (white on black, the 2013 look) is still a preset. Black & white watches ignore
// the colors. ShowTrack and ShowTips here are overridden per watch by trackTipsDefault() below.
var DEFAULTS = {
  BackgroundColor: '#000000', DateColor: '#ffffff', HourDigitColor: '#ffaa55', MinuteDigitColor: '#aaffff',
  HourLineColor: '#ffaa55', MinuteLineColor: '#aaffff', HourLitColor: '#ff5500', MinuteLitColor: '#00ffff',
  HourDimColor: '#550000', MinuteDimColor: '#005555', HourTipColor: '#ffaa55', MinuteTipColor: '#aaffff',
  InvertBW: false, ShowTrack: false, ShowTips: false,
  CutLines: true,  // lines inside a filled bar cut in the background color: the classic look
  BtBuzz: true,    // double-buzz when the phone disconnects (2026-12-10, same switch as Radium and TallBoy)
  DigitsCenter: false   // rect watches: digits between the bars, as on round (2026-12-23); off keeps them at the sides
};

// The color keys, in the order each preset lists them below.
var KEYS_ORDER = ['BackgroundColor', 'DateColor', 'HourDigitColor', 'MinuteDigitColor', 'HourLineColor',
                  'MinuteLineColor', 'HourLitColor', 'MinuteLitColor', 'HourDimColor', 'MinuteDimColor',
                  'HourTipColor', 'MinuteTipColor'];

// ----------------------------------------------------------------
// PRESETS: the 32 shared themes in settings_kit.js (THEMES), the same set every face offers, mapped onto Bar
// Graph's slots. Index 3 is Bar Graph's own Classic (white on black, the 2013 look) in place of the kit's.
//   background = bg; date = tt (white or black)
//   hour bar   = lH: the filled slots
//   minute bar = lM, the same way
//   digits     = a shade of each bar's color, one step paler against the background (see shade()); the bar
//                color itself, or tt, when that shade is too faint on bg
//   lines      = the graduation lines, in each bar's digit color, so the scale reads as one with its numbers
//                and the bar stands out against it (2026-12-09, Sterling: lines "lighter to match the numbers
//                instead of the bars"; until then they were the bar color)
//   unfilled   = dH / dM (the dim track, shown with "Show unfilled bars" on)
//   tips       = the top of each fill (the latest hour, the latest minute): the digit color, so tips, digits
//                and lines share one lighter shade per bar (Sterling, 2026-12-09); the shade the other way
//                when the digit color is too close to the fill to show (see tipFor())
// ----------------------------------------------------------------
function lum(hex) {   // relative luminance of '#rrggbb' (WCAG)
  var n = parseInt(hex.slice(1), 16), c = [n >> 16 & 255, n >> 8 & 255, n & 255].map(function(v) {
    v /= 255; return v <= 0.03928 ? v / 12.92 : Math.pow((v + 0.055) / 1.055, 2.4);
  });
  return 0.2126 * c[0] + 0.7152 * c[1] + 0.0722 * c[2];
}
function contrast(a, b) { var x = lum(a), y = lum(b); return (Math.max(x, y) + 0.05) / (Math.min(x, y) + 0.05); }
function readable(bg) {   // the first color that reads on bg at 3:1 or more; the last is the fallback
  for (var i = 1; i < arguments.length - 1; i++) if (contrast(arguments[i], bg) >= 3) return arguments[i];
  return arguments[arguments.length - 1];
}
// Digits and tips (2026-12-09, at Sterling's word: digits "a bit lighter than bars"; tips "more subtle ... and
// closer to the full color for each"). Both are a shade of their own bar's color, so each bar keeps one hue.
// Until 2026-12-09 one tip color, white, black or a gray, served both bars (tipFor()), which read as a mistake.
//
// shift() moves every channel of a 64-color hex one level (00, 55, aa, ff) toward white (dir 1) or black (-1).
// shade() takes one level paler against the background: lighter on dark themes, darker on light ones; or two
// levels when one is too close to the bar to see (bright cyan barely changes in one step). Never further, so
// it stays recognizably the bar's color. Fire & Ice: #ff5500 gives #ffaa55, #00ffff gives #aaffff.
var SHADE_MIN = 1.15;   // contrast against the bar color below which a one-level shade doesn't show
function shift(hex, dir) {
  var n = parseInt(hex.slice(1), 16), out = '#';
  [16, 8, 0].forEach(function(bits) {
    var level = Math.max(0, Math.min(3, Math.round((n >> bits & 255) / 85) + dir));
    out += ('0' + (level * 85).toString(16)).slice(-2);
  });
  return out;
}
function shade(col, dark) {
  var dir = dark ? 1 : -1, one = shift(col, dir);
  return contrast(one, col) >= SHADE_MIN ? one : shift(one, dir);
}
// A tip is its bar's digit color (Sterling, 2026-12-09: tips "pretty much the same as the lighter shade used
// for digits and lines"). It must still differ from its fill, or nothing shows (main.c draws no tip that
// matches the fill). A pale tip is fine if it shows at all (Fire & Ice's #aaffff on #00ffff, 1.1:1, is the look
// Sterling picked); when the digit color is the fill itself or all but (Classic's white on white, Volt's
// #ffffaa on #ffff00), the tip takes the shade the other way, darker on a dark theme. Those two presets are
// the only ones of the 32 where the tip isn't the digit color.
var TIP_MIN = 1.05;
function tipFor(digit, col, dark) {
  if (contrast(digit, col) >= TIP_MIN) return digit;
  var t = shade(col, dark);
  return contrast(t, col) >= TIP_MIN ? t : shade(col, !dark);
}
// The unfilled bar (round 3 review, 2027-01-01): a few shared themes have a dim color that all but vanishes on
// their own background (Solar 1.02:1, Amber 1.04:1, Cobalt and Ocean 1.13:1 hour side, Sapphire 1.14:1 minute
// side), and "Show unfilled bars" is on by default on Time 2 and Round 2. There the dim color takes one palette
// level toward its own fill, channel by channel, so the track shows and keeps the bar's hue (Amber's #ffffaa
// becomes #ffaa55, Cobalt's #000055 becomes #0055aa). Only Bar Graph draws a track, so the kit's themes stay
// as they are for the other faces; the other 26 presets keep their dim color unchanged.
var TRACK_MIN = 1.15;   // contrast against the background below which the unfilled bar doesn't show
function toward(hex, target) {   // every channel one level (00, 55, aa, ff) toward the target's channel
  var a = parseInt(hex.slice(1), 16), b = parseInt(target.slice(1), 16), out = '#';
  [16, 8, 0].forEach(function(bits) {
    var x = Math.round((a >> bits & 255) / 85), y = Math.round((b >> bits & 255) / 85);
    out += ('0' + ((x + (y > x) - (y < x)) * 85).toString(16)).slice(-2);
  });
  return out;
}
function trackFor(dim, fill, bg) { return contrast(dim, bg) >= TRACK_MIN ? dim : toward(dim, fill); }
var PRESETS = K.THEMES.map(function(t, i) {
  if (i === 3) return { label: 'Classic', v: ['#000000', '#ffffff', '#ffffff', '#ffffff', '#ffffff', '#ffffff',
                                              '#ffffff', '#ffffff', '#555555', '#555555', '#aaaaaa', '#aaaaaa'] };
  var dark = t.tt === '#ffffff';
  var hourDigit = readable(t.bg, shade(t.lH, dark), t.lH, t.tt), minuteDigit = readable(t.bg, shade(t.lM, dark), t.lM, t.tt);
  return { label: t.label, v: [t.bg, t.tt, hourDigit, minuteDigit,
                               hourDigit, minuteDigit,   // lines match the digits
                               t.lH, t.lM, trackFor(t.dH, t.lH, t.bg), trackFor(t.dM, t.lM, t.bg), tipFor(hourDigit, t.lH, dark), tipFor(minuteDigit, t.lM, dark)] };
});

// "Show unfilled bars" and "Show tips" go together: the tip reads as the top of the bar only against the unfilled
// part, and the unfilled part reads best with the tip marking the fill. Sterling (2026-12-23): both on by default for
// Time 2 (emery) and Round 2 (gabbro), both off on every other watch. main.c TRACK_TIPS_DEFAULT says the same.
function trackTipsDefault(platform) {
  return platform === 'emery' || platform === 'gabbro';
}

function buildUrl(platform, current) {
  var color = K.isColor(platform);
  current = current || {};
  // A switch takes a saved value only if it is a real boolean (true/false, or the watch's 1/0), the same check
  // index.js applies before it sends anything. Anything else, such as the string "false" from damaged storage,
  // falls back to the default; before 2026-12-13 it showed as "on" (any non-empty string is truthy) and a Save
  // with no change then turned it on for real (round 2 review: BG2-LUM2-01 / AR2-BAR-01).
  var isBool = function (v) { return v === true || v === false || v === 1 || v === 0; };
  var has = function (k) { return Object.prototype.hasOwnProperty.call(current, k); };
  var s = {}, k, def = {};
  for (k in DEFAULTS) def[k] = DEFAULTS[k];
  def.ShowTrack = def.ShowTips = trackTipsDefault(platform);
  for (k in def) {
    if (typeof def[k] === 'boolean') s[k] = has(k) && isBool(current[k]) ? !!current[k] : def[k];
    else s[k] = has(k) ? current[k] : def[k];
  }

  // ----------------------------------------------------------------
  // PRESETS and COLORS (color watches). Each preset button shows its background, its filled hour and minute
  // colors as the pip, and its unfilled color as the edge. The tree mirrors the face: Text, Filled bars, Tips,
  // Unfilled bars, Lines, Background; a row with a swatch and children sets all its children (CASCADE below).
  // ----------------------------------------------------------------
  var presets = [];
  var presetRows = K.THEME_ROWS.map(function(label, r) {
    return { label: label, presets: PRESETS.slice(r * 8, r * 8 + 8).map(function(p) {
      presets.push(p.v);
      var hf = p.v[6], mf = p.v[7];
      return { label: p.label, bg: p.v[0], edge: p.v[8], text: p.v[1],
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
    { id: 'tips', label: 'Tips', key: 'TipsAll', kids: [
      { label: 'Hours', key: 'HourTipColor' }, { label: 'Minutes', key: 'MinuteTipColor' }] },
    { id: 'unfilled', label: 'Unfilled bars', key: 'UnfilledAll', kids: [
      { label: 'Hours', key: 'HourDimColor' }, { label: 'Minutes', key: 'MinuteDimColor' }] },
    { id: 'lines', label: 'Lines', key: 'LinesAll', kids: [
      { label: 'Hours', key: 'HourLineColor' }, { label: 'Minutes', key: 'MinuteLineColor' }] },
    { label: 'Background', key: 'BackgroundColor' }
  ]);

  // ----------------------------------------------------------------
  // STYLE. Color watches: the Style switches, then Presets and Colors. Black & white watches (aplite, diorite,
  // flint): a Display section with the theme and the same "Show unfilled bars" switch instead.
  // ----------------------------------------------------------------
  //   ShowTrack, "Show unfilled bars": the unfilled part of each bar in its dim color (dotted gray on black & white).
  //   ShowTips, "Show tips": the latest hour and minute in the tip color. Color watches only: on two colors a
  //   tip would match its fill.
  var look = color
    ? K.section('Style', K.toggle('ShowTrack', 'Show unfilled bars', s.ShowTrack)
        + K.note('Draws the unfilled part of each bar in its dim color.')
        + K.toggle('ShowTips', 'Show tips', s.ShowTips)
        + K.note('Marks the current hour and minute at the top of each bar in its tip color, the same lighter '
               + 'shade as its digits. With both off you get the classic look.')
        // CutLines (added 2026-12-09, Sterling): color watches only. Black & white watches always cut, since
        // their lines and fills share one color and uncut lines would vanish into the fill.
        + K.toggle('CutLines', 'Cut lines into filled bars', s.CutLines)
        + K.note('On is the classic look: inside a filled bar the lines are cut in the background color. '
               + 'Off keeps every line in its own line color from end to end.'))
      + K.section('Presets', K.presetGrid(presetRows)) + K.section('Colors', colorTree)
    : K.section('Display',
        K.caption('Theme') + K.radios('inv', [{ label: 'White on black', value: 0 }, { label: 'Black on white', value: 1 }], s.InvertBW ? 1 : 0)
        + K.toggle('ShowTrack', 'Show unfilled bars', s.ShowTrack)
        + K.note('Shows the empty part of each bar as a fine gray dot pattern.'));
  // Alerts: the double buzz when the phone disconnects (on by default; skipped in Quiet Time). Same switch, same
  // place, on Radium and TallBoy. Every watch shows it.
  var alerts = K.section('Alerts', K.toggle('BtBuzz', 'Buzz on Bluetooth loss', s.BtBuzz)
    + K.note('Two short buzzes when your phone disconnects. Never during Quiet Time.'));
  // Layout (rect watches only; round watches already have their digits in the center). Sterling, 2026-12-23.
  var round = platform === 'chalk' || platform === 'gabbro';
  var layout = round ? '' : K.section('Layout', K.toggle('DigitsCenter', 'Digits in the center', s.DigitsCenter)
    + K.note('Puts the numbers between the two bars, spaced as on round watches.'));
  // The live preview (preview.js): the face drawn by its own code, pinned at the top of the page. Only watches with a
  // preview build get one; the rest of the page is the same either way.
  var pv = Preview.previewParts(platform);
  var body = K.header('Bar Graph', '2')
    + (pv ? pv.html : '')
    + layout
    + look
    + alerts;
  // No 12/24h switch here: the hour bar follows the watch's own setting (Settings > Date & Time), like every
  // face (Sterling, 2026-12-09). The "24-hour bar" toggle that was here is retired.

  // Page script. A value the page doesn't show (Invert on a color watch, ShowTips and CutLines on black & white,
  // DigitsCenter on round) is sent back as saved.
  // Saved colors that aren't "#rrggbb" (damaged storage) fall back to the default, so nothing odd reaches the page.
  var colors = {};
  for (var i = 0; i < KEYS_ORDER.length; i++) {
    var c = String(s[KEYS_ORDER[i]]).toLowerCase();
    colors[KEYS_ORDER[i]] = /^#[0-9a-f]{6}$/.test(c) ? c : String(DEFAULTS[KEYS_ORDER[i]]).toLowerCase();
  }
  // Data goes into the page's inline <script> as JSON. JSON doesn't escape "<", so a stored "</script>" would end
  // the script early; writing "<" as \u003c keeps it a plain character inside the string (2026-12-09).
  var json = function (v) { return JSON.stringify(v).replace(/</g, '\\u003c'); };
  var script = 'var SAVED=' + json({ InvertBW: !!s.InvertBW, ShowTrack: !!s.ShowTrack, ShowTips: !!s.ShowTips,
                                     CutLines: !!s.CutLines, DigitsCenter: !!s.DigitsCenter }) + ';'
    + 'var PRESETS=' + json(presets) + ',KEYS=' + json(KEYS_ORDER) + ';'
    + 'COLORS=' + json(colors) + ';'
    + 'CASCADE={TextAll:["DateColor","HourDigitColor","MinuteDigitColor"],DigitsAll:["HourDigitColor","MinuteDigitColor"],'
    +   'FilledAll:["HourLitColor","MinuteLitColor"],TipsAll:["HourTipColor","MinuteTipColor"],UnfilledAll:["HourDimColor","MinuteDimColor"],'
    +   'LinesAll:["HourLineColor","MinuteLineColor"]};'
    + 'LABELS={TextAll:"Text",DigitsAll:"Digits",FilledAll:"Filled bars",TipsAll:"Tips",UnfilledAll:"Unfilled bars",LinesAll:"Lines",'
    +   'DateColor:"Date",HourDigitColor:"Hour digits",MinuteDigitColor:"Minute digits",HourLitColor:"Filled hours",'
    +   'MinuteLitColor:"Filled minutes",HourTipColor:"Hour tip",MinuteTipColor:"Minute tip",HourDimColor:"Unfilled hours",MinuteDimColor:"Unfilled minutes",'
    +   'HourLineColor:"Hour lines",MinuteLineColor:"Minute lines",BackgroundColor:"Background"};'
    // The "set all" swatches show the colors they hold, split in two.
    + 'function onColors(){var c=COLORS;K.split("TextAll",c.DateColor,c.HourDigitColor);'
    +   'K.split("DigitsAll",c.HourDigitColor,c.MinuteDigitColor);K.split("FilledAll",c.HourLitColor,c.MinuteLitColor);'
    +   'K.split("TipsAll",c.HourTipColor,c.MinuteTipColor);'
    +   'K.split("UnfilledAll",c.HourDimColor,c.MinuteDimColor);K.split("LinesAll",c.HourLineColor,c.MinuteLineColor);}'
    + 'function applyPreset(i){for(var j=0;j<KEYS.length;j++)COLORS[KEYS[j]]=PRESETS[i][j];K.paintAll();}'
    + 'function has(id){return !!document.getElementById(id);}'
    // collect() reads the page into the settings object; Save sends it, and the live preview draws it.
    + 'function collect(){var o={},k;for(k in COLORS)o[k]=COLORS[k];'
    +   'o.InvertBW=document.querySelector(\'input[name="inv"]\')?rad("inv")===1:SAVED.InvertBW;'
    +   'o.ShowTrack=has("ShowTrack")?!!tog("ShowTrack"):SAVED.ShowTrack;'
    +   'o.ShowTips=has("ShowTips")?!!tog("ShowTips"):SAVED.ShowTips;'
    +   'o.CutLines=has("CutLines")?!!tog("CutLines"):SAVED.CutLines;o.BtBuzz=!!tog("BtBuzz");'
    +   'o.DigitsCenter=has("DigitsCenter")?!!tog("DigitsCenter"):SAVED.DigitsCenter;return o;}'
    + 'function save(){K.close(collect());}'
    // Hide what the switches make irrelevant (Sterling, 2026-12-09: "options that are not relevant ... should be
    // hidden"): the Tips colors only with "Show tips" on, the Unfilled bars colors only with "Show unfilled bars" on.
    // Hidden colors keep their values and are still saved; a preset still sets them.
    + 'function vis(id,on){var e=document.getElementById(id);if(e)e.style.display=on?"":"none";}'
    + 'function relevance(){var t=!has("ShowTips")||!!tog("ShowTips"),u=!has("ShowTrack")||!!tog("ShowTrack");'
    +   'vis("fd-tips",t);vis("kd-tips",t);vis("fd-unfilled",u);vis("kd-unfilled",u);}'
    + 'Array.prototype.forEach.call(document.querySelectorAll("#ShowTips,#ShowTrack"),'
    +   'function(e){e.addEventListener("change",relevance);});'
    + 'relevance();K.paintAll();'
    + (pv ? pv.script : '');

  return K.dataUrl(K.page({
    title: 'Bar Graph 2',
    // Bar Graph's theme: its green-teal accent, and the line under the name running from the default hour color
    // to the default minute color (Fire & Ice: red-orange #ff5500 to cyan #00ffff), like the face's two bars.
    theme: { accent: '#22aa88', ink: '#000000',   // black ink: 7:1 on this teal (white was under 3:1)
             css: 'h1{font-weight:800}'
                + (color ? '.rule{background:linear-gradient(90deg,#ff5500,#00ffff)}' : '')   // black & white: plain teal
                + (pv ? pv.css : '') },
    body: body,
    script: script,
    colors: color
  }));
}

module.exports = { buildUrl: buildUrl };
