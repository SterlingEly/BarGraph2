# Bar Graph 2 — Store Listing

> **Not yet published; store submission is pending, so there is no store URL yet.** Predecessor: the original Bar Graph (Cameron MacFarland, 2014) is listed on the Pebble App Store (https://apps.repebble.com/bar-graph_5305a587b704cb4e7d0000e5) and the Rebble App Store (https://apps.rebble.io/en_US/application/5305a587b704cb4e7d0000e5); the credits below link it. While Bar Graph 2 is unpublished, this file *is* the listing (current through the work on `master` as of 2026-12-13). Once it is published, the live store URL goes at the top of this file and edits become update drafts for the next release. Open pre-release items are under "Notes" at the bottom.

## Name
Bar Graph 2

## Short Description
Time as a bar chart. Hours left, minutes right — with tick marks, labels, and a full color model: 32 presets, per-element colors, and optional unfilled bars and tips.

## Full Description

The premise is simple: your watch face is a bar chart.

The left bar fills to the current hour. The right bar fills to the current minute. Tick marks cross through the fill at each interval — visible as separators through the lit and dim regions both — so the scale is always readable no matter where the fill line sits. Labels along the outer edges (down the middle on round watches) keep everything explicit, and the date sits quietly below the bars.

It's a watchface that looks like data visualization, because it is.

Bar Graph 2 is a complete rebuild of the original Bar Graph watchface, designed by Sterling Ely in 2013 and first published in 2014. It keeps the original look — bars near the center, symmetric gutters, labeled ticks — and expands it for every Pebble platform, including the newest round and high-resolution models, with a full color model for modern Pebbles. Choose from 32 presets in four rows (Dark, Light, Color, Special), or drill down in settings and set every element yourself: bar fill, tip and dim colors per bar, tick lines, digits, date, and background. Turn on unfilled bars to show the empty part of each bar in a dim color, and tips to light up the latest hour and minute. On black & white models, the unfilled-bars switch shows the empty portion of each bar in gray, and a B&W invert mode flips the whole face.

---
FEATURES:
- Vertical bar graph display — hours on the left, minutes on the right
- Tick separators visible through both the filled and unfilled regions of each bar
- Numeric labels along the outer edges (a center column on round watches); date displayed below the bars
- 12-hour hour bar, or a 24-hour bar with a half-slot per hour (follows the watch's own 12/24h setting)
- Full color model: 12 independent color slots (background, date, hour/minute digits, hour/minute tick lines, hour/minute lit and dim fills, hour/minute tips)
- 32 color presets in four rows (Dark, Light, Color, Special), the same set as Radium 2, TallBoy and Monogram
- Two switches that go together: unfilled bars in a dim color, and tips that pick out the current hour and minute in a lighter shade of each bar (on by default on Time 2 and Round 2)
- Optional "Digits in the center" layout on rectangular watches: the numbers between the bars, as on round watches
- Hierarchical settings page: pick a preset, or open the palette picker and customize element by element
- On B&W models, the same switch draws the empty part of each bar in gray (off = the original 2013 blank-track look)
- Round layouts with the digits in a column between the bars
- B&W invert mode for Pebble Classic, Pebble 2, and Pebble 2 Duo
- Builds itself when it opens: the scale climbs from the bottom and the bars rise to the time
- Double buzz when your phone disconnects (can be switched off; never during Quiet Time)
- Layouts tuned for each platform, including Pebble Time 2 and Pebble Round 2

PERMISSIONS: none. Bar Graph 2 doesn't ask for health, location or internet access.

PLATFORMS:
Pebble Classic/Steel · Pebble Time/Steel · Pebble Time Round · Pebble 2 · Pebble Time 2 · Pebble 2 Duo · Pebble Round 2

---
2013: Original Bar Graph design by Sterling Ely
2013–2014: Implementation by Cameron MacFarland (distantcam)
2026: Bar Graph 2 rebuilt and expanded by Sterling Ely & Claude (Anthropic)

The original Bar Graph (2014) is still on the store: https://apps.repebble.com/bar-graph_5305a587b704cb4e7d0000e5

Feedback is appreciated: please hit me up at @sterlingely on Twitter/X with any bugs or feature requests!

---

## Release Notes

### 2.0 (first public release; internal builds through v2.28 and the December work)
- Presets: the 32 color schemes shared with Radium 2, TallBoy and Monogram, in four rows (Dark, Light, Color, Special); Fire & Ice (red-orange against cyan) is the default on color watches, and Classic white on black is one tap away
- New optional unfilled bars and tips (two switches): dim unfilled bars, and the current hour and minute picked out in a lighter shade
- The face builds itself when it opens: the scale climbs from the bottom and the bars rise to the time
- The hour bar follows the watch's own 12/24-hour setting
- Double buzz when your phone disconnects, with a switch to turn it off (never during Quiet Time)
- Settings that don't apply to your watch are hidden

### v2.27
- Digits are all-bold again for readability
- Horizontal layout reworked around a consistent unit grid for cleaner spacing on every platform
- Round layouts reworked to the same unit grid, with wider bars on Pebble Round 2

### v2.24
- The hour bar now reads full at 12 o'clock

### v2.23
The color update:
- Full color model: 10 independent color slots — set the lit and dim fill of each bar separately, plus tick lines, digits, date, and background
- 32 color presets in four rows (Dark, Dark two-tone, Light, Color); two-tone presets give hours and minutes different colors
- New hierarchical settings page: presets up top, palette picker below for per-element control; settings are kept on the phone and on the watch
- Unfilled track option on B&W models: the empty part of each bar can show in gray instead of disappearing into the background
- Date nudged for better spacing against the bars

### v2.12
- 144×168 B&W layout locked to the original 2013 geometry: separator logic, top/bottom borders
- Earlier builds rewrote the face to match the original exactly (no ring, no dim track) and fixed label rendering

---

## Notes (not part of the listing — for Sterling/Claude)

- **Template:** new listings and future update drafts start from the live Radium 2 listing on repebble (https://apps.repebble.com/radium-2-radial-bar-graph_69a6531826cc4f0009c65926): tagline, description, features, platforms, credits, feedback line. It is the best listing so far, not a perfect one. The repo copy at `SterlingEly/Radium2` STORE_LISTING.md mirrors it.
- **Status of this file:** unpublished, so no "DRAFT" label (Sterling, 2026-10-24). After publication this file holds update drafts only.
- **Framing (decided 2026-10-24):** follows the Radium 2 pattern. Bar Graph was designed by Sterling years ago, implemented by others, and has now been fully rebuilt and expanded by Sterling & Claude. The credits timeline carries the attribution.
- **No ring:** `main.c` has no ring, battery, or steps code, and Sterling leans toward no ring (2026-10-12). The listing makes no ring claim.
- **Version label:** `appinfo.json` says `versionLabel: 2.0`, the planned public number. Release Notes use internal labels (v2.23, v2.24, v2.27), following the project's convention that internal numbers are separate from public release numbers. Collapse them into a single public launch note at submission.
- **Platforms:** all 7 platform layouts were approved from emulator screenshots at v2.22 (2026-10-11); v2.24 and v2.27 changed the hour bar and the horizontal layout since, and v2.27 has not been reviewed in screenshots yet. Re-check in the emulator and on watches before submitting.
- **Unfilled bars and tips (v2.28):** emulator-checked only; look at the tip colors of the presets on a real color watch, especially e-paper (Time 2), before advertising it.
- **Gray track on B&W:** seen on a watch 2026-12-22; Sterling asked for it darker, so it is now a sparse dot grid (one pixel in four) instead of a checkerboard. Confirm the new look before advertising it.
- **Round top tick:** earlier drafts listed a "round top tick setting". It is a build-time layout constant, not a user setting, so it is not a feature (corrected 2026-12-03).
- **Not yet submitted** to the Rebble store; no store link exists.
- Release notes for v2.24 and v2.27 are drafted from the repo changelog and PROJECT_CONTEXT; adjust wording to taste.
