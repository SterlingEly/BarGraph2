// ============================================================
// Settings to watch message (2026-12-24)
//
// settingsMessage(s) turns a settings object into the AppMessage values the watch reads (inbox_received in
// src/main.c): colors ('#rrggbb') go as 0xRRGGBB integers, true and false as 1 and 0. index.js sends it (only the
// keys it knows); the settings page's live preview (preview.js) runs the same function, copied into the page as
// source, so the preview gets what the watch would. Both functions must stay self-contained (no outside
// variables), because the preview copies them as text.
// ============================================================

// The watch values for settings object s. Anything that is not a color or a true/false is left out.
function settingsMessage(s) {
  var m = {}, k, v;
  for (k in s) {
    if (!Object.prototype.hasOwnProperty.call(s, k)) continue;
    v = s[k];
    if (typeof v === 'string' && /^#[0-9a-fA-F]{6}$/.test(v)) m[k] = parseInt(v.slice(1), 16);
    else if (v === true || v === false) m[k] = v ? 1 : 0;
  }
  return m;
}

// What the preview shows: the face as the settings set it (Bar Graph has nothing that waits for a shake).
function previewMessage(m) { return m; }

module.exports = { settingsMessage: settingsMessage, previewMessage: previewMessage };
