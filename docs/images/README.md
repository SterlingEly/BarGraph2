# Bar Graph 2 — images

Simulator captures from the Bar Graph 2 rebuild, plus the original Bar Graph v1 reference. The newest set, one per platform, is under "Current build, all platforms" at the end.
They are development and test captures, not store screenshots.

**About the dates.** Each date below is the day the image was uploaded during development. For the April files it comes from the upload record. The October files have no upload record, so their date comes from the date shown on the watch screen:
- "Sun, Oct 11" is the simulator's real clock.
- "Wed, Dec 30" is a forced test date (a debug flag in `main.c`), used on 2026-10-11 and 2026-10-12. These are marked "Oct 2026".

**About the file names.** The number after `v2.0-` is the capture's sequence number on that platform, not an internal version (internal versions are listed in `PROJECT_CONTEXT.md`). The April captures were saved as JPEG data, so they carry a `.jpg` extension (renamed from `.png` on 2026-12-03); the October captures are PNG.

**About the platform in file names.** The platform in each file name is the one it was saved under. Where the picture points to a different platform, the note says so.

## Reference

| File | Date | What it shows |
|---|---|---|
| `Bar_Graph_v1-01.jpg` | 2026-04-01 | The original Bar Graph v1 (2013–14) on aplite, showing "Fri, Mar 6" with the hour bar at 10 and minutes at about 11. This capture has compression artifacts. |
| `BarGraph-Pebble-Aplite_v1.0-01.png` | Apr 2026 | The same v1 screen as a clean 1-bit image. It was used as the side-by-side reference for every aplite iteration. |

## Rectangular layout iterations (aplite, 144×168)

| File | Date | What it shows |
|---|---|---|
| `BarGraph-Pebble-Aplite_v2.0-03.jpg` | 2026-04-01 | First v2 capture. The hour and minute bars are labelled 01–12 and 5–60. A dithered rendering artifact frames the screen, and the date reads "Wed Apr 1". |
| `BarGraph-Pebble-Aplite_v2.0-04.jpg` | 2026-04-01 | Short bars, labels without leading zeros and with dashes ("12-"), and a small bold date. |
| `BarGraph-Pebble-Aplite_v2.0-05.jpg` | 2026-04-01 | Bars pushed to the screen edges with a wide empty middle (the rejected "edge-hugging" reading of v1). This file is 200×228, so it is an emery-sized capture despite the aplite name. |
| `BarGraph-Pebble-Aplite_v2.0-06.jpg` | 2026-04-01 | Graduation lines run the full width and collide with the 1–11 labels. |
| `BarGraph-Pebble-Aplite_v2.0-07.jpg` | 2026-04-01 | First close match to v1: zero-padded labels 00–12 and 00–60, ticks, and a small bold date. |
| `BarGraph-Pebble-Aplite_v2.0-08.jpg` | 2026-04-01 | Refinement of v2.0-07. |
| `BarGraph-Pebble-Aplite_v2.0-09.jpg` | 2026-04-01 | Short outer nubs in place of long lines. |
| `BarGraph-Pebble-Aplite_v2.0-10.jpg` | 2026-04-01 | v1-style long tick lines with a large thin date, "Wed, Apr 1". |
| `BarGraph-Pebble-Aplite_v2.0-11.jpg` | 2026-04-01 | Very close to the v1 reference, with long lines and a large date. |
| `BarGraph-Pebble-Aplite_v2.0-12.jpg` | 2026-04-01 | Short outer nubs and a smaller date. |
| `BarGraph-Pebble-Aplite_v2.0-13.jpg` | 2026-04-07 | Outer nubs only, with a smaller date ("Tue, Apr 7"). |
| `BarGraph-Pebble-Aplite_v2.0-14.jpg` | 2026-04-07 | Back to v1-style long lines with a larger date. |
| `BarGraph-Pebble-Aplite_v2.0-15.jpg` | 2026-04-07 | Same layout as v2.0-14, with the minute bar nearly full. |
| `BarGraph-Pebble-Aplite_v2.0-17.png` | 2026-10-11 | Switch to system fonts: Gothic bold digits and a small Gothic date, "Sun, Oct 11". |
| `BarGraph-Pebble-Aplite_v2.0-19.png` | Oct 2026 | The Leco date font on aplite renders letters as empty boxes (only "30" survives). This is why aplite falls back to Gothic. |
| `BarGraph-Pebble-Aplite_v2.0-19b.png` | 2026-10-11 | Saved under the same aplite v2.0-19 name, but the Leco date renders correctly ("SUN, OCT 11"), so this is probably flint. |
| `BarGraph-Pebble-Aplite_v2.0-20.png` | 2026-10-11 | Leco date rendering correctly ("SUN, OCT 11"), so this is probably flint. |
| `BarGraph-Pebble-Aplite_v2.0-21.png` | Oct 2026 | Gothic 24 Bold fallback date, "Wed, Dec 30". |
| `BarGraph-Pebble-Aplite_v2.0-22.png` | Oct 2026 | Gothic fallback date after nudging it up. It was also uploaded as `BarGraph-Pebble-Basalt_v2.0-04.png` (byte-identical), so the platform is uncertain. |

## Other platforms

| File | Date | What it shows |
|---|---|---|
| `BarGraph-Pebble-Basalt_v2.0-01.png` | Oct 2026 | Basalt with the Leco date rendered as boxes. |
| `BarGraph-Pebble-Basalt_v2.0-03.png` | Oct 2026 | Basalt with the Gothic fallback date. |
| `BarGraph-Pebble-Diorite_v2.0-01.png` | Oct 2026 | Diorite with the Leco date rendered as boxes. |
| `BarGraph-Pebble-Diorite_v2.0-03.png` | Oct 2026 | Diorite with the Gothic fallback date. |
| `BarGraph-Pebble-Diorite_v2.0-04.png` | Oct 2026 | Diorite with the Gothic date nudged up. |
| `BarGraph-Pebble-Flint_v2.0-03.png` | Oct 2026 | Flint with the Leco 20 date ("WED, DEC 30"). This layout was approved. |
| `BarGraph-Pebble-Flint_v2.0-05.png` | Oct 2026 | Flint, a later capture of the same approved layout. |
| `BarGraph-Pebble-Emery_v2.0-02.png` | Oct 2026 | Emery (200×228): Gothic 18 Bold digits and a Leco 26 date. |
| `BarGraph-Pebble-Emery_v2.0-04.png` | Oct 2026 | Emery, the approved layout. |
| `BarGraph-Pebble-Chalk_v2.0-01.png` | Oct 2026 | Chalk (180×180 round), first attempt: bars side by side in the center with no labels, and the date rendered as boxes. |
| `BarGraph-Pebble-Chalk_v2.0-03.png` | Oct 2026 | Chalk with labels in a center column between the bars and a Gothic 18 date. |
| `BarGraph-Pebble-Gabbro_v2.0-01.png` | Oct 2026 | Gabbro (260×260 round), first attempt: bars side by side in the center with no labels. |
| `BarGraph-Pebble-Gabbro_v2.0-03.png` | Oct 2026 | Gabbro with center-column labels and a Leco 26 date. |
| `BarGraph-Pebble-Gabbro_v2.0-04.png` | Oct 2026 | Gabbro with wider bars and more space around the labels. |

## Current build, all platforms (2026-12-03)

Emulator captures of the current code (after the v2.27 unit-based layout and the 2026-12-03 fixes), one per platform, with the default settings and the emulator's real clock: "Thu, Dec 3", a little after 10:00. The minute bar is short because the minutes are 1–3. Basalt skips number 04 because that name was already used for an upload of the aplite v2.0-22 picture.

| File | Size | What it shows |
|---|---|---|
| `BarGraph-Pebble-Aplite_v2.0-23.png` | 144×168 | Aplite, black and white, Gothic date. |
| `BarGraph-Pebble-Basalt_v2.0-05.png` | 144×168 | Basalt, Gothic date. |
| `BarGraph-Pebble-Chalk_v2.0-04.png` | 180×180 round | Chalk, labels in a center column between the bars, Gothic date. |
| `BarGraph-Pebble-Diorite_v2.0-05.png` | 144×168 | Diorite, black and white, Gothic date. |
| `BarGraph-Pebble-Emery_v2.0-05.png` | 200×228 | Emery, larger digits and the Leco date. |
| `BarGraph-Pebble-Flint_v2.0-06.png` | 144×168 | Flint, Leco date. |
| `BarGraph-Pebble-Gabbro_v2.0-05.png` | 260×260 round | Gabbro, center-column labels and the Leco date. |

There are no captures yet of the color presets.
