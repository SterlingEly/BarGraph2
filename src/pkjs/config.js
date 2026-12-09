// ============================================================
// Bar Graph 2 -- settings page (built on the phone, shown as a data: URL)
//
// buildUrl(platform, current) returns the whole page (HTML, CSS and script) as a data: URL.
//   platform: the SDK platform name ('basalt', 'diorite', ...), or '' when the phone can't say (the page then
//             shows the color settings, as before).
//   current:  the saved settings object from index.js (may be empty; missing keys fall back to DEFAULTS).
// The layout, controls and color picker come from settings_kit.js, which Radium 2, TallBoy and Monogram share, so
// the faces' settings pages look and work alike. This file holds what is Bar Graph's own: its presets, its color
// tree, the "Track and tip" style, the black & white options, the 24-hour bar and its theme. The presets are the
// shared 32 (settings_kit.js THEMES), mapped onto Bar Graph's colors below.
// On Save the page returns one settings object: the twelve colors as '#rrggbb' strings and four booleans.
// index.js turns it into the AppMessage keys in appinfo.json.
// ============================================================
var K = require('./settings_kit');

// The "Classic" white-on-black look, used for any key nothing has saved yet: no unfilled track and no tip,
// as in the original 2013 Bar Graph. The tips are only drawn with "Track and tip" on (ShowTrack).
var DEFAULTS = {
  BackgroundColor: '#000000', DateColor: '#ffffff', HourDigitColor: '#ffffff', MinuteDigitColor: '#ffffff',
  HourLineColor: '#ffffff', MinuteLineColor: '#ffffff', HourLitColor: '#ffffff', MinuteLitColor: '#ffffff',
  HourDimColor: '#555555', MinuteDimColor: '#555555', HourTipColor: '#aaaaaa', MinuteTipColor: '#aaaaaa',
  InvertBW: false, ShowTrack: false, Show24h: false,
  CutLines: true   // lines inside a filled bar cut in the background color: the classic look
};

// The color keys, in the order each preset lists them below.
var KEYS_ORDER = ['BackgroundColor', 'DateColor', 'HourDigitColor', 'MinuteDigitColor', 'HourLineColor',
                  'MinuteLineColor', 'HourLitColor', 'MinuteLitColor', 'HourDimColor', 'MinuteDimColor',
                  'HourTipColor', 'MinuteTipColor'];

// ----------------------------------------------------------------
// PRESETS: the 32 shared themes in settings_kit.js (THEMES), the same set every face offers, mapped onto Bar
// Graph's slots. Index 3 is Bar Graph's own Classic (white on black, the 2013 look) in place of the kit's.
//   background = bg; date = tt (white or black)
//   hour bar   = lH: filled slots and graduation lines; digits too, unless lH is too faint on bg (then tt)
//   minute bar = lM, the same way
//   unfilled   = dH / dM (the dim track, shown with "Track and tip" on)
//   tips       = the top slot of each fill: one color for both bars, white or black (tt) when it stands apart
//                from both fills and both tracks, else a gray or the opposite; see tipFor()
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
// A tip must show against the fill below it and the dim track above it, and one tip color serves both bars, so
// the current hour and the current five minutes read as a pair. Candidates, in order: the time color (white on
// dark themes, black on light ones), a muted gray, the opposite of the time color, the other gray. The first that
// stands 1.8:1 apart from BOTH fills and 2:1 apart from BOTH tracks wins; failing that, whichever comes closest.
// (Before 2026-12-07 the fill threshold was 1.3:1 and each bar picked its own tip: white on bright green or cyan
// passed at 1.4:1 but was hard to see on the watch, and some presets got a white hour tip beside a gray minute.)
// Four presets can't reach the threshold with any of the four (Sapphire, Ocean, Neon, Fire & Ice); they take the
// closest, and Custom colors can always set the tips by hand.
var TIP_VS_FILL = 1.8, TIP_VS_TRACK = 2;
function tipFor(t) {
  var dark = t.tt === '#ffffff';
  var cands = [t.tt, dark ? '#aaaaaa' : '#555555', dark ? '#000000' : '#ffffff', dark ? '#555555' : '#aaaaaa'];
  var best = cands[0], bestScore = -1;
  for (var i = 0; i < cands.length; i++) {
    var vsLit = Math.min(contrast(cands[i], t.lH), contrast(cands[i], t.lM));
    var vsDim = Math.min(contrast(cands[i], t.dH), contrast(cands[i], t.dM));
    if (vsLit >= TIP_VS_FILL && vsDim >= TIP_VS_TRACK) return cands[i];
    var score = Math.min(vsLit / TIP_VS_FILL, vsDim / TIP_VS_TRACK);
    if (score > bestScore) { best = cands[i]; bestScore = score; }
  }
  return best;
}
var PRESETS = K.THEMES.map(function(t, i) {
  if (i === 3) return { label: 'Classic', v: ['#000000', '#ffffff', '#ffffff', '#ffffff', '#ffffff', '#ffffff',
                                              '#ffffff', '#ffffff', '#555555', '#555555', '#aaaaaa', '#aaaaaa'] };
  return { label: t.label, v: [t.bg, t.tt, readable(t.bg, t.lH, t.tt), readable(t.bg, t.lM, t.tt), t.lH, t.lM,
                               t.lH, t.lM, t.dH, t.dM, tipFor(t), tipFor(t)] };
});

function buildUrl(platform, current) {
  var color = K.isColor(platform);
  current = current || {};
  var s = {}, k;
  for (k in DEFAULTS) s[k] = Object.prototype.hasOwnProperty.call(current, k) ? current[k] : DEFAULTS[k];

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
  // DISPLAY (black & white watches: aplite, diorite, flint) and the 24-hour bar (every watch).
  // ----------------------------------------------------------------
  // "Track and tip" (ShowTrack) is offered on every watch. Off is the classic look. On a color watch it draws
  // the unfilled part of each bar in its dim color and the current hour and five minutes in the tip color; on a
  // black & white watch it draws the unfilled part in gray (no tip: two colors can't make one).
  var look = color
    ? K.section('Style', K.toggle('ShowTrack', 'Track and tip', s.ShowTrack)
        + K.note('Off is the classic look. On draws the unfilled bars in their dim color and the current hour '
               + 'and five minutes in the tip color.')
        // CutLines (added 2026-12-09, Sterling): color watches only. Black & white watches always cut, since
        // their lines and fills share one color and uncut lines would vanish into the fill.
        + K.toggle('CutLines', 'Cut lines into filled bars', s.CutLines)
        + K.note('On is the classic look: inside a filled bar the lines are cut in the background color. '
               + 'Off keeps every line in its own line color from end to end.'))
      + K.section('Presets', K.presetGrid(presetRows)) + K.section('Colors', colorTree)
    : K.section('Display',
        K.caption('Theme') + K.radios('inv', [{ label: 'White on black', value: 0 }, { label: 'Black on white', value: 1 }], s.InvertBW ? 1 : 0)
        + K.toggle('ShowTrack', 'Show unfilled track', s.ShowTrack)
        + K.note('The unfilled track is gray on black & white watches (experimental).'));
  var body = K.header('Bar Graph', '2')
    + look
    + K.section('Time', K.toggle('Show24h', '24-hour bar', s.Show24h)
                        + K.note('The hour bar fills across 24 hours instead of 12.'));

  // Page script. A value the page doesn't show (Invert on a color watch, CutLines on black & white) is sent back
  // as saved.
  // Saved colors that aren't "#rrggbb" (damaged storage) fall back to the default, so nothing odd reaches the page.
  var colors = {};
  for (var i = 0; i < KEYS_ORDER.length; i++) {
    var c = String(s[KEYS_ORDER[i]]).toLowerCase();
    colors[KEYS_ORDER[i]] = /^#[0-9a-f]{6}$/.test(c) ? c : String(DEFAULTS[KEYS_ORDER[i]]).toLowerCase();
  }
  // Data goes into the page's inline <script> as JSON. JSON doesn't escape "<", so a stored "</script>" would end
  // the script early; writing "<" as \u003c keeps it a plain character inside the string (2026-12-09).
  var json = function (v) { return JSON.stringify(v).replace(/</g, '\\u003c'); };
  var script = 'var SAVED=' + json({ InvertBW: !!s.InvertBW, ShowTrack: !!s.ShowTrack, CutLines: !!s.CutLines }) + ';'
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
    + 'function save(){var o={},k;for(k in COLORS)o[k]=COLORS[k];'
    +   'o.InvertBW=document.querySelector(\'input[name="inv"]\')?rad("inv")===1:SAVED.InvertBW;'
    +   'o.ShowTrack=has("ShowTrack")?!!tog("ShowTrack"):SAVED.ShowTrack;'
    +   'o.CutLines=has("CutLines")?!!tog("CutLines"):SAVED.CutLines;'
    +   'o.Show24h=!!tog("Show24h");K.close(o);}'
    + 'K.paintAll();';

  return K.dataUrl(K.page({
    title: 'Bar Graph 2',
    // Bar Graph's theme: its green-teal accent, and the title underlined by two short bars, one per column,
    // like the face's hour and minute bars.
    theme: { accent: '#22aa88', ink: '#000000',   // black ink: 7:1 on this teal (white was under 3:1)
             css: 'h1{font-weight:800}'
                + 'h1:after{content:"";display:block;width:64px;height:6px;margin:6px 0 8px;'
                + 'background:linear-gradient(90deg,#22aa88 46%,transparent 46%,transparent 54%,#22aa88 54%)}' },
    body: body,
    script: script,
    colors: color
  }));
}

module.exports = { buildUrl: buildUrl };
