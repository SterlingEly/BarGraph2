# Bar Graph 2

A Pebble watchface that turns the time into a bar chart: hours on the left, minutes on the right, with labelled graduation lines and the date below.

**Status:** released. Version 2.0 is live on the [Pebble App Store](https://apps.repebble.com/6b37cae1efe9a20009ea2d26) and the [Rebble App Store](https://apps.rebble.io/en_US/application/6b37cae1efe9a20009ea2d26) (2027-01-01). The listing text is in [`STORE_LISTING.md`](STORE_LISTING.md).

> **Contributors and AI collaborators:** read [`PROJECT_CONTEXT.md`](PROJECT_CONTEXT.md) before changing code. It has the architecture, every per-platform measurement, the settings contract, what has been tested, what was tried and rejected, and where the work stopped.

---

## How it looks and works

The left bar fills to the current hour, one slot per hour; at 12 o'clock it is full. The right bar fills to the current minute, one slot per five minutes, creeping up a pixel or two each minute. Graduation lines cross both bars and stay visible inside the fill as thin gaps, so you can count slots wherever the fill stops, and zero-padded digits label every line. It is a watchface that looks like data visualization, because it is: the time is exact, but you read it the way you read a chart.

On rectangular watches the digits sit outside the bars; on round watches they sit in a column between the bars, and the lines run out to the edge of the circle. Spacing on every screen follows one system: a small unit x beside the digits, twice that before each bar and between the bars.

Development captures, from the 2013 original to the October 2026 layouts, are in [`docs/images/`](docs/images/README.md).

## Features

- Hour bar (12 slots, or 24 half-slots when the watch is set to 24-hour) and minute bar (12 slots of five minutes), with labelled graduation lines and the date below
- 32 color presets in four rows (Dark, Light, Color, Special), the same set Radium 2, TallBoy and Monogram offer; the default is Fire & Ice (red-orange hours, cyan minutes), and the 2013 Classic white on black is one tap away
- Twelve color settings on color watches (background, date, and for each bar its digits, lines, fill, tip and unfilled part), set one by one or by group from a 64-color palette
- "Show unfilled bars" and "Show tips", a pair: the empty part of each bar in a dim color, and the latest hour and minute marked at the top of each fill. On by default on the Time 2 and Round 2, off on other watches. Black-and-white watches show the unfilled part as a fine gray dot grid and have no tips
- "Cut lines into filled bars", on by default (color watches): lines inside a fill are cut in the background color, the classic look; off keeps each line in its own color
- A live preview at the top of the settings page: the face drawn by its own code, redrawn as you change colors and switches (sample data; see `tools/preview/README.md`)
- "Digits in the center", off by default (rectangular watches): the numbers between the bars, as on round watches, with the same bar width
- White on black or black on white on black-and-white watches
- "Buzz on Bluetooth loss", on by default: a double buzz when the phone disconnects, never during Quiet Time (the same switch as Radium 2 and TallBoy)
- Quick View: the bars squish above the timeline peek, their top staying put
- The face builds itself when it opens: the graduations climb from the 00 line and the bars rise to the time, about a second in all
- Layouts tuned for all seven Pebble platforms, on one spacing system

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

Layouts have been checked in the emulator on all seven platforms; development builds have been worn on real watches.

## Try it

- **CloudPebble:** import this repository (`main`) at https://cloudpebble.repebble.com, build, and run it in an emulator. No resources need adding; the face uses only system fonts.
- **Pebble SDK:** `pebble build`, then `pebble install --emulator basalt` (or any platform above).

Source: `src/main.c` (the watchface), `src/pkjs/index.js` (phone side), `src/pkjs/config.js` (settings page, on `src/pkjs/settings_kit.js`, the settings kit shared with Radium 2, TallBoy and Monogram), `appinfo.json` (manifest and message keys).

## History and credits

Sterling Ely designed Bar Graph in 2013 and has been its designer from the start. Cameron MacFarland built and released the original from his design, and in 2026 Sterling and Claude rebuilt, updated and improved it as Bar Graph 2. Thank you, Cameron.

- **April 2013 — design (Sterling Ely):** posted as "Watchface concept: Bar Graph" on the Pebble forums (thread 4872; the exact day is unknown, on or before April 24). Sterling also drew the face's background, the hour and minute labels and tick lines that the original drew its bars over.
- **April 2013 — first build (Cameron MacFarland, distantcam):** running on a watch by Wednesday, April 24 (his screenshot shows that date) and first committed on April 25, in [distantcam/pebble](https://github.com/distantcam/pebble/tree/master/bargraph), whose readme reads "From a design by Sterling B Ely on the pebble forums".
- **August 2013 — own repo:** moved to [distantcam/Watchface-BarGraph](https://github.com/distantcam/Watchface-BarGraph) on August 2. This repository is a fork of it, and Cameron's seven 2013–2014 commits are kept in its history.
- **February 2014 — store release:** ported to Pebble SDK 2.0 and listed on the Pebble App Store on February 20, 2014.
- **March 2014 — v2.1.1:** a settings page with an invert option, Cameron's last update.
- **The original is still listed:** [Pebble App Store](https://apps.repebble.com/bar-graph_5305a587b704cb4e7d0000e5) · [Rebble App Store](https://apps.rebble.io/en_US/application/5305a587b704cb4e7d0000e5).
- **March–April 2026 — Bar Graph 2 begins (Sterling Ely and Claude):** a first rebuild on March 8, then rewritten on April 1 to match the 2013 face, with the 144×168 layout locked to its geometry on April 7. Sterling designed and directed; Claude implemented. The current code is new.
- **October 2026:** every platform's layout set and approved, a color model and a settings page with 32 presets.
- **December 2026:** its own app ID, the shared presets, unfilled bars and tips, the launch animation, installs from the phone, unit-grid spacing, store screenshots and banners, and a live preview on the settings page.
- **1 January 2027:** Bar Graph 2 v2.0 released on the [Pebble App Store](https://apps.repebble.com/6b37cae1efe9a20009ea2d26) and the [Rebble App Store](https://apps.rebble.io/en_US/application/6b37cae1efe9a20009ea2d26).

The full dated timeline, with where each date comes from, is in [docs/timeline.md](docs/timeline.md).

## Releasing

How a release is made (build checks, store assets, both stores): [`docs/RELEASING.md`](docs/RELEASING.md).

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
