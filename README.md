# Bar Graph 2

A Pebble watchface that turns the time into a bar chart: hours on the left, minutes on the right, with labelled graduation lines and the date below.

**Status:** in development (internal v2.28 plus the December work on `master`, 2026-12-13), not yet in a store. The first public release will be numbered 2.0. **Store listing:** not yet published; the listing text is in [`STORE_LISTING.md`](STORE_LISTING.md), and store submission is pending.

> **Contributors and AI collaborators:** read [`PROJECT_CONTEXT.md`](PROJECT_CONTEXT.md) before changing code. It has the architecture, every per-platform measurement, the settings contract, what has been tested, what was tried and rejected, and where the work stopped.

---

## How it looks and works

The left bar fills to the current hour, one slot per hour; at 12 o'clock it is full. The right bar fills to the current minute, one slot per five minutes, creeping up a pixel or two each minute. Graduation lines cross both bars and stay visible inside the fill as thin gaps, so you can count slots wherever the fill stops, and zero-padded digits label every line. It is a watchface that looks like data visualization, because it is: the time is exact, but you read it the way you read a chart.

On rectangular watches the digits sit outside the bars; on round watches they sit in a column between the bars, and the lines run out to the edge of the circle. Spacing on every screen follows one unit derived from the width of the digits.

Development captures, from the 2013 original to the October 2026 layouts, are in [`docs/images/`](docs/images/README.md).

## Features

- Hour bar (12-hour, or 24-hour with a half-slot for each hour) and minute bar, with labelled graduation lines
- Date below the bars
- Twelve color settings on color watches (background, date, hour and minute digits, lines, filled bars, tips and unfilled bars), set one by one or by group from a 64-color palette
- 32 color presets in four rows (Dark, Light, Color, Special), the same set Radium 2, TallBoy and Monogram offer; the default colors are Fire & Ice (red-orange hours, cyan minutes), and the 2013 Classic white on black is one tap away
- "Show unfilled bars", on by default on Time 2 and Round 2, off on other watches (the two go together: the tip marks the top of the fill against the unfilled part): the unfilled part of each bar in a dim color (on black-and-white watches, a sparse dot grid, one pixel in four)
- "Show tips", paired with "Show unfilled bars" and on by default on the same watches (color watches): the latest hour and minute at the top of each fill in a tip color, the same lighter shade as the digits
- "Cut lines into filled bars", on by default (color watches): lines inside a filled bar are cut in the background color, the classic look; off keeps each line in its own color across the fill
- "Digits in the center", off by default (rectangular watches): the numbers between the two bars, as on round watches, with the same spacing mirrored
- On black-and-white watches: White on black or Black on white
- The hour bar follows the watch's own 12/24-hour setting (Settings > Date & Time)
- "Buzz on Bluetooth loss", on by default: a double buzz when the phone disconnects (never during Quiet Time), the same switch as Radium 2 and TallBoy
- The face builds itself when it opens: the graduations climb from the 00 line and the bars rise to the time, about a second in all
- Layouts tuned for all seven Pebble platforms, including the round screens

No battery or step ring: the original face had none, and the rebuild keeps it pure time. (Adding one is still an open question.)

## Platforms

| Platform | Watch | Resolution | Screen |
|---|---|---|---|
| Aplite | Pebble Classic / Steel | 144×168 | B&W |
| Basalt | Pebble Time / Steel | 144×168 | Color |
| Chalk | Pebble Time Round | 180×180 | Color, round |
| Diorite | Pebble 2 (SE and HR) | 144×168 | B&W |
| Emery | Pebble Time 2 | 200×228 | Color |
| Flint | Pebble 2 Duo | 144×168 | B&W |
| Gabbro | Pebble Round 2 | 260×260 | Color, round |

Layouts have been checked in the emulator, not yet on physical watches.

## Try it

- **CloudPebble:** import this repository (`master`) at https://cloudpebble.repebble.com, build, and run it in an emulator. No resources need adding; the face uses only system fonts.
- **Pebble SDK:** `pebble build`, then `pebble install --emulator basalt` (or any platform above).

Source: `src/main.c` (the watchface), `src/pkjs/index.js` (phone side), `src/pkjs/config.js` (settings page, on `src/pkjs/settings_kit.js`, the settings kit shared with Radium 2, TallBoy and Monogram), `appinfo.json` (manifest and message keys).

## History and credits

Bar Graph has a long lineage: Sterling Ely designed it in 2013, Cameron MacFarland built and released the original, and in 2026 Sterling and Claude rebuilt, updated and improved it.

- **2013 — design:** Sterling Ely designed Bar Graph for the original Pebble, posted the concept on the Pebble forums, and drew the face's background image (the hour and minute labels and tick lines) that the original app drew its bars over.
- **2013–2014 — original implementation:** Cameron MacFarland (distantcam) built the first version in April 2013 ([distantcam/pebble](https://github.com/distantcam/pebble)) and released it as [distantcam/Watchface-BarGraph](https://github.com/distantcam/Watchface-BarGraph). Its store listing dates from the SDK 2.0 port (February 2014), followed by a configurable-invert update (v2.1.1) in March 2014. It is still listed on the [Pebble App Store](https://apps.repebble.com/bar-graph_5305a587b704cb4e7d0000e5) and the [Rebble App Store](https://apps.rebble.io/en_US/application/5305a587b704cb4e7d0000e5).
- **2026 — Bar Graph 2:** rebuilt, updated and improved by Sterling Ely and Claude (Anthropic): Sterling designed and directed; Claude implemented. This repository is a fork of the original, and Cameron's 2013–2014 commits are kept in its history; the current code is new.

## Related projects

| Repository | Summary |
|---|---|
| [Radium 2](https://github.com/SterlingEly/Radium2) | Radial time display; released ([Pebble App Store](https://apps.repebble.com/radium-2-radial-bar-graph_69a6531826cc4f0009c65926) · [Rebble App Store](https://apps.rebble.io/en_US/application/69a6531826cc4f0009c65926)) |
| [TallBoy](https://github.com/SterlingEly/TallBoy) | Oversized vector digits; in development |
| [Monogram](https://github.com/SterlingEly/Monogram) | Monogram-style digits; deferred (2026-10-24) |
| [Pixel Sampler](https://github.com/SterlingEly/PixelSampler) | Reference app for Pebble fonts, colors and platforms; released ([Pebble App Store](https://apps.repebble.com/pixel-sampler_62bf6209f6d2473b895d2f03) · [Rebble App Store](https://apps.rebble.io/en_US/application/69dd7e9a7fe9ea0009fa1c56)) |

## License

Copyright © 2026 Sterling Ely.

- **Code** (the C and JavaScript source and the build files) is licensed under the GNU General Public License, version 3 or (at your option) any later version. The full text is in [`LICENSE`](LICENSE).
- **Images and written material** (icons, screenshots and the Markdown documents) are licensed under [Creative Commons Attribution-ShareAlike 4.0 International](https://creativecommons.org/licenses/by-sa/4.0/) (CC BY-SA 4.0).

Both licenses let anyone share and adapt the work, as long as they credit the author and release their version under the same terms.

Bar Graph 2 is a rebuild of the 2013–2014 Bar Graph, designed by Sterling Ely and implemented by Cameron MacFarland (see "History and credits"); Cameron's code was published without a license. The current code is new apart from a few standard Pebble boilerplate lines. The original's background image was Sterling's own drawing; it and the original's font file are no longer in the current files (they remain in the git history from before the rebuild).
