# Bar Graph 2

A Pebble watchface displaying time as two vertical bar graphs — hours on the left, minutes on the right — with labeled tick marks.

**Current status:** In development, **internal v2.27** (2026-10-16). Layouts for all platforms were approved on 2026-10-12 (v2.22), the hierarchical color model with presets and a palette picker landed in v2.23, and v2.24–v2.27 refined the hour bar, the digit weight and the unit-based horizontal layout. Not yet submitted to the app store; the public release will be numbered 2.0 (the internal number is separate). [`STORE_LISTING.md`](STORE_LISTING.md) holds its store listing (while unpublished the file is the listing; once published, edits become update drafts).

> **AI collaborators and technical contributors:** Read [`PROJECT_CONTEXT.md`](PROJECT_CONTEXT.md) before making any code changes. It contains the authoritative architecture reference, build rules, known traps, and current TODO.

---

## The idea

The premise is simple: your watch face is a bar chart.

The left bar fills to the current hour; the right fills to the current minute, with labeled five-minute steps. At 12:00 in 12-hour mode the hour bar is full and the minute bar is empty. In 24-hour mode the hour scale runs from 00 through 24. Tick marks cross through the fill at each interval — visible as separators through both the filled and unfilled regions — so the scale is always readable no matter where the fill line sits. Labels sit next to the bars on the outer edges of rectangular screens and in a center column on round screens.

It's a watchface that looks like data visualization, because it is.

---

## Features

- **Hour bar (left) and minute bar (right)** with labeled tick marks
- **Tick separators** visible through both filled and unfilled bar regions
- **12h and 24h** display modes
- **Configurable colors** — hierarchical color settings with presets and a palette picker (v2.23), including an unfilled track and per-bar colors
- **B&W invert** option for aplite/diorite/flint
- **All 7 platforms** — Aplite, Basalt, Chalk, Diorite, Emery, Flint, Gabbro, with a center-column label layout on the round screens
- **No battery/step ring** in current builds. A ring was explored but is not in the current settings or watchface.

---

## Platforms

| Platform | Watch | Resolution | Color |
|----------|-------|------------|-------|
| Aplite   | Pebble Classic / Steel | 144×168 | B&W |
| Basalt   | Pebble Time / Steel | 144×168 | Color |
| Chalk    | Pebble Time Round | 180×180 | Color, round |
| Diorite  | Pebble 2 (SE and HR) | 144×168 | B&W |
| Emery    | Pebble Time 2 | 200×228 | Color, hi-res |
| Flint    | Pebble 2 Duo | 144×168 | B&W |
| Gabbro   | Pebble Round 2 | 260×260 | Color, round, touchscreen |

---

## History & credits

**2013 — Original design (Sterling Ely)**
The bar graph watchface concept was designed by Sterling Ely for the original Pebble.

**April–August 2013 — Implementation (Cameron MacFarland / distantcam)**
Cameron MacFarland built the original implementation.
- Early version: [distantcam/pebble](https://github.com/distantcam/pebble) (April 2013)
- Full release: [distantcam/Watchface-BarGraph](https://github.com/distantcam/Watchface-BarGraph) (August 2013 – March 2014)

**February–March 2014 — v1 app store listing**
Listed in the Pebble App Store after the SDK 2.0 port (store record created 2014-02-20); the configurable-invert update (v2.1.1) followed on 2014-03-05.
Original Bar Graph store pages (not Bar Graph 2): [apps.repebble.com](https://apps.repebble.com/en_US/application/5305a587b704cb4e7d0000e5) · [apps.rebble.io](https://apps.rebble.io/en_US/application/5305a587b704cb4e7d0000e5)

**March 2026 — Bar Graph 2 (Sterling Ely & Claude)**
A full rebuild for all modern Pebble platforms, forked from [distantcam/Watchface-BarGraph](https://github.com/distantcam/Watchface-BarGraph). Sterling Ely led design and direction; Claude (Anthropic) handled technical implementation. Adds a color model with presets, 12h/24h mode, tick separators through bar fill, and round platform support.

---

## Building

Build with the [Pebble SDK](https://developer.repebble.com/sdk/) on a clean checkout. The current design uses system fonts; the historical Arial assets and configuration generator are not required. CloudPebble project settings can differ from a standalone build; see [project context](PROJECT_CONTEXT.md) before changing the deployment project.

```
pebble build
pebble install --emulator basalt  # rectangular reference
pebble install --emulator chalk   # round layout
node tests/pkjs.js                # phone-side settings regressions
```

Source files:
- `src/main.c` — all drawing, event handling, settings persistence
- `src/pkjs/config.js` — config page HTML/JS (self-contained, no pebble-clay)
- `src/pkjs/index.js` — PebbleKit JS: settings relay and localStorage persistence
- `appinfo.json` — message keys, target platforms

See [`PROJECT_CONTEXT.md`](PROJECT_CONTEXT.md) for full build rules, CloudPebble-specific requirements, and known traps.

---

## Related projects

| Repository | Summary |
|------------|---------|
| [Radium 2](https://github.com/SterlingEly/Radium2) | Radial time display; released on Rebble store |
| [TallBoy](https://github.com/SterlingEly/TallBoy) | Oversized vector-drawn digits; all platforms |
| [Monogram](https://github.com/SterlingEly/Monogram) | Custom monogram-style digit watchface — **deferred** (2026-10-24); superseded by TallBoy on round |
| [Pixel Sampler](https://github.com/SterlingEly/PixelSampler) | Developer reference app for Pebble fonts, colors, and platform capabilities |

---

## License

MIT
