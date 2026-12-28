# Bar Graph 2 — Store Listing

> **Not yet published, so there is no store URL yet.** Until it is, this file *is* the listing (current as of 2026-12-23). Once it is published, the live store URL goes at the top and edits become update drafts for the next release. The predecessor, the original Bar Graph (Cameron MacFarland, 2014), is listed on the Pebble App Store (https://apps.repebble.com/bar-graph_5305a587b704cb4e7d0000e5) and the Rebble App Store (https://apps.rebble.io/en_US/application/5305a587b704cb4e7d0000e5). Pre-release notes are at the bottom.

## Name
Bar Graph 2

## Short Description
Time as a bar chart. Hours left, minutes right — with tick marks, labels, and a full color model: 32 presets, per-element colors, and optional unfilled bars and tips.

## Full Description

The premise is simple: your watch face is a bar chart.

The left bar fills to the current hour. The right bar fills to the current minute. Tick marks cross both bars and show through the fill, so the scale reads wherever the fill stops. Labels sit beside the bars (down the middle on round watches), and the date sits quietly below.

It's a watchface that looks like data visualization, because it is.

Bar Graph 2 is a complete rebuild of the original Bar Graph watchface, designed by Sterling Ely in 2013 and first published in 2014. It keeps the original look — two bars near the center, labeled ticks — and brings it to every Pebble, including the round and high-resolution models. Pick one of 32 color presets, or set every element yourself. Turn on unfilled bars and tips to see the empty part of each bar and the latest hour and minute at a glance.

---
FEATURES:
- Vertical bar graph: hours on the left, minutes on the right
- Tick marks that show through the fill, with labels on every line
- 12-hour bar, or 24-hour with a half-slot per hour (follows the watch's own setting)
- 32 color presets, the same set as Radium 2, TallBoy and Monogram
- Full color control: background, date, and each bar's digits, lines, fill, tip and unfilled part
- Unfilled bars and tips, a pair you can switch on (on by default on Pebble Time 2 and Pebble Round 2)
- Optional "Digits in the center" layout on rectangular watches
- White on black or black on white on Pebble Classic, Pebble 2 and Pebble 2 Duo
- Builds itself when it opens: the scale climbs from the bottom and the bars rise to the time
- Double buzz when your phone disconnects (can be switched off; never during Quiet Time)
- Layouts tuned for every platform, round screens included

PERMISSIONS: none. Bar Graph 2 doesn't ask for health, location or internet access.

PLATFORMS:
Pebble Classic/Steel · Pebble Time/Steel · Pebble Time Round · Pebble 2 · Pebble Time 2 · Pebble 2 Duo · Pebble Round 2

---
2013: Bar Graph designed by Sterling Ely
2013: Original built by Cameron MacFarland (distantcam); on the store from 2014
2026: Bar Graph 2 rebuilt and expanded by Sterling Ely & Claude (Anthropic)

Thanks to Cameron MacFarland for building the original Bar Graph from my design. It's still on the store: https://apps.repebble.com/bar-graph_5305a587b704cb4e7d0000e5 (Rebble: https://apps.rebble.io/en_US/application/5305a587b704cb4e7d0000e5)

Feedback is appreciated: please hit me up at @sterlingely on Twitter/X with any bugs or feature requests!

---

## Release Notes

### 2.0
First release of Bar Graph 2: the 2013 Bar Graph rebuilt for every Pebble, with 32 color presets and full color control, unfilled bars and tips, an optional "Digits in the center" layout, a launch animation, and a double buzz on Bluetooth loss.

---

## Notes (not part of the listing — for Sterling/Claude)

- **Template:** listings and update drafts start from the live Radium 2 listing on repebble (https://apps.repebble.com/radium-2-radial-bar-graph_69a6531826cc4f0009c65926): tagline, description, features, platforms, credits, feedback line.
- **Framing (decided 2026-10-24):** the Radium 2 pattern. Bar Graph was designed by Sterling years ago, implemented by others, and now rebuilt and expanded by Sterling & Claude. The credits timeline carries the attribution.
- **No ring:** the face has no ring, battery or steps code, and the listing makes no ring claim.
- **Version:** `appinfo.json` says 2.0; the release note is written for one public launch (the internal versions are in `CHANGELOG.md`). Sterling may pick a slightly higher number.
- **Before submitting:** a wrist check of the release build (the dotted gray unfilled track on black and white has only been seen in the emulator). Screenshots and GIFs were remade from build 17 on 2026-12-23 (12-hour time, unfilled bars and tips on); they fit build 18 too, since only its settings page differs. Banners, 720x320 one per watch (the store's size, optional), were made 2026-12-25: the name, the two-bar mark, "Time as a bar chart." and that watch's screenshot at 1:1.
- **Round top tick:** a build-time layout constant, not a user setting, so it is not a feature.
