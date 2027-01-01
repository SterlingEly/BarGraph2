# Bar Graph 2 — Store Listing

> **Not yet published, so there is no store URL yet.** Until it is, this file *is* the listing (current as of 2027-01-01). Once it is published, the live store URL goes at the top and edits become update drafts for the next release. The predecessor, the original Bar Graph (Cameron MacFarland, 2014), is listed on the Pebble App Store (https://apps.repebble.com/bar-graph_5305a587b704cb4e7d0000e5) and the Rebble App Store (https://apps.rebble.io/en_US/application/5305a587b704cb4e7d0000e5). Pre-release notes are at the bottom.

## Name
Bar Graph 2

## Short Description
Time as a bar chart: hours fill the left bar, minutes the right. The 2013 classic, rebuilt for every Pebble, with 32 color presets and a live preview in settings.

## Full Description

Time as a bar chart. The left bar fills to the hour, the right bar fills to the minute, and the date sits below. One glance tells you the time.

Bar Graph 2 rebuilds the 2013 classic for every Pebble, round and high-resolution screens included, with 32 color presets, full custom colors and a live preview of the face right in its settings.

---
HIGHLIGHTS:
- Reads at a glance: two bars with labeled tick marks that show through the fill
- Made for every Pebble, with a layout tuned for each screen, round ones included
- 32 color presets, or pick the color of every part yourself
- Live preview: the settings page shows the face, drawn by its own code, and redraws it as you change things
- Builds itself when it opens: the date slides up, the scale climbs and the bars rise to the time

MORE FEATURES:
- Unfilled bars and tips: see the empty part of each bar, and mark the latest hour and minute (on by default on Pebble Time 2 and Pebble Round 2)
- Cut lines into filled bars for the classic look, or keep every line in its own color end to end
- "Digits in the center" layout on rectangular watches
- 12-hour bar, or 24-hour with a half slot per hour (follows your watch's own setting)
- White on black or black on white on Pebble Classic, Pebble 2 and Pebble 2 Duo, with an optional dotted unfilled bar
- Double buzz when your phone disconnects (can be switched off; never during Quiet Time)

PERMISSIONS: none. Bar Graph 2 doesn't ask for health, location or internet access.

PLATFORMS:
Pebble Classic/Steel · Pebble Time/Steel · Pebble Time Round · Pebble 2 · Pebble Time 2 · Pebble 2 Duo · Pebble Round 2

---
THE STORY:
2013: Bar Graph designed by Sterling Ely, posted as a watchface concept on the Pebble forums
2013: Built by Cameron MacFarland (distantcam) from that design
2014: The original Bar Graph goes on the Pebble App Store (February), with a settings page added in March
2026: Bar Graph 2 rebuilt from scratch by Sterling Ely & Claude (Anthropic): first matched to the 2013 face, then brought to every Pebble with new layouts, a full color model, the launch animation and the live preview

Thanks to Cameron MacFarland for building the original Bar Graph from my design. It's still on the store: https://apps.repebble.com/bar-graph_5305a587b704cb4e7d0000e5 (Rebble: https://apps.rebble.io/en_US/application/5305a587b704cb4e7d0000e5)

Feedback is appreciated: please hit me up at @sterlingely on Twitter/X with any bugs or feature requests!

---

## Release Notes

### 2.0
First release of Bar Graph 2: the 2013 Bar Graph rebuilt for every Pebble, with 32 color presets and full color control, a live preview in settings, unfilled bars and tips, an optional "Digits in the center" layout, a launch animation, and a double buzz on Bluetooth loss.

---

## Notes (not part of the listing — for Sterling/Claude)

- **Template:** listings and update drafts start from the live Radium 2 listing on repebble (https://apps.repebble.com/radium-2-radial-bar-graph_69a6531826cc4f0009c65926): tagline, description, features, platforms, credits, feedback line.
- **Framing (decided 2026-10-24):** the Radium 2 pattern. Bar Graph was designed by Sterling years ago, implemented by others, and now rebuilt and expanded by Sterling & Claude. The credits timeline carries the attribution.
- **No ring:** the face has no ring, battery or steps code, and the listing makes no ring claim.
- **Version:** `appinfo.json` says 2.0; the release note is written for one public launch (the internal versions are in `CHANGELOG.md`). Sterling may pick a slightly higher number.
- **Before submitting:** a wrist check of the release build (the dotted gray unfilled track on black and white has only been seen in the emulator). The screenshots, GIFs and banners made from builds 17 and 20 (2026-12-23 to 12-29) are placeholders: new ones get made from the final build (Sterling, 2026-12-31). The banners are 720x320, one per watch (the store's size, optional): the name, the two-bar mark, "Time as a bar chart." and that watch's screenshot at 1:1.
- **Round top tick:** a build-time layout constant, not a user setting, so it is not a feature.
