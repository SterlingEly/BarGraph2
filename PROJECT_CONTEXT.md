# Bar Graph 2 — Project Context

> **Read this file before changing code.** It is the technical record for this repository: enough to continue the work, or to rebuild the face from a clean checkout, without any other source. The human overview is [`README.md`](README.md); the store copy is [`STORE_LISTING.md`](STORE_LISTING.md); changes are logged in [`CHANGELOG.md`](CHANGELOG.md).

---

## Purpose

Bar Graph 2 is a Pebble watchface that shows the time as two vertical bar graphs. The left bar is the hour: it fills bottom-up, one slot per hour (12 slots, or 24 half-slots in 24-hour mode). The right bar is the minute: one slot per five minutes. Each bar has thirteen graduation lines (00 at the bottom, 12 or 60 at the top) labelled with zero-padded digits, and the date sits below.

The original Bar Graph was designed by Sterling Ely in 2013 and implemented by Cameron MacFarland (`distantcam`) in 2013–2014 for the original Pebble. Bar Graph 2 is a rebuild by Sterling Ely and Claude (2026) for all seven Pebble platforms, with color, round-screen layouts and a settings page. This repository is a GitHub fork of `distantcam/Watchface-BarGraph`; the 2014 code is in the history before March 2026, but none of it is used.

---

## Timeline and predecessors

Sterling Ely is Bar Graph's designer, from the 2013 original on. Main milestones (the full dated timeline, with sources, is in `docs/timeline.md`; the README's "History and credits" has the same list):

| When | What |
|---|---|
| April 2013 (day unknown, on or before the 24th) | Sterling posts the design on the Pebble forums (thread 4872) and draws the face's background. |
| 24–25 April 2013 | Cameron MacFarland (distantcam) has it running (screenshot dated Wed, Apr 24) and commits it to [distantcam/pebble](https://github.com/distantcam/pebble/tree/master/bargraph) ("From a design by Sterling B Ely on the pebble forums"). |
| 2 August 2013 | Moved to [distantcam/Watchface-BarGraph](https://github.com/distantcam/Watchface-BarGraph), which this repository forks. |
| 20 February 2014 | SDK 2.0 port and Pebble App Store listing. |
| 5 March 2014 | v2.1.1, configurable invert; Cameron's last update. |
| 7 March – 7 April 2026 | Bar Graph 2: fork, first rebuild (March 8), rewritten to the 2013 face (April 1), 144×168 geometry locked (April 7). |
| 11 October 2026 | All platforms' layouts approved; color model and 32-preset settings page. |
| December 2026 | Own app ID, shared presets, launch animation, phone installs, builds 1–18, store screenshots and banners, live preview. |
| 1 January 2027 | Bar Graph 2 v2.0 released: [Pebble App Store](https://apps.repebble.com/6b37cae1efe9a20009ea2d26) · [Rebble App Store](https://apps.rebble.io/en_US/application/6b37cae1efe9a20009ea2d26). |

The original is still listed: [Pebble App Store](https://apps.repebble.com/bar-graph_5305a587b704cb4e7d0000e5) · [Rebble App Store](https://apps.rebble.io/en_US/application/5305a587b704cb4e7d0000e5). The store listing thanks Cameron and links it.

## Current state and next steps (2027-01-01)

> **Live.** Start here when continuing the face.

**Where things stand.** `main` holds internal v2.54 (build 26), the store build for the first public release, 2.0 (2027-01-01). The side-branch builds were merged into the default branch on 2026-12-31 on Sterling's word ("Yes, merge all three"); round 3 peer review (Arlo, Lumen, Claude Duet, 2027-01-01) found no release blockers, and build 26 takes its small fixes (the listing wording, the faint unfilled bar on five presets, the focus wakeups). The December work is done and tidied: Fire & Ice default colors; digits, lines and tips a shade lighter than their bars; "Show unfilled bars" and "Show tips" as a pair (on by default on the Time 2 and Round 2); "Cut lines into filled bars"; "Digits in the center" on rect watches; the hour bar following the watch's 12/24-hour setting; the launch animation; the Bluetooth buzz; the spacing system with Sterling's picks (x 5 on 144 px screens and the Time Round, x 7 on the Time 2 and Round 2); the date gap rule (x on rect, 2x on round); and Quick View holding the bar top still. The housekeeping pass of 2026-12-23 merged the rect and round drawing into one routine (`prv_draw_face()`, checked pixel for pixel against the build before it) and moved the saved settings to a tidied struct under `SETTINGS_KEY` 3. Emulator-checked on all seven platforms; Sterling has worn earlier builds (2026-12-21 to 12-23).

**Next steps, in order:**

1. Done 2027-01-01: build 26 released as public 2.0 on both stores ([Pebble](https://apps.repebble.com/6b37cae1efe9a20009ea2d26) · [Rebble](https://apps.rebble.io/en_US/application/6b37cae1efe9a20009ea2d26)), with store GIFs and theme screenshots from build 26 (and 2-3 extra stills per watch on the Pebble store). A new banner per watch, in Radium 2's style, made by `tools/store/banner.py`, went on both listings the same day with Sterling's OK. Next: on-watch photos for the listing, which Sterling will take (the drawn mockups from `tools/store/mockup.py` didn't look right).
2. A wrist check of build 26, above all the settings page end to end on the phone (presets, the color tree, the unfilled bars on a black-and-white watch, settings surviving a restart).
3. Release process: the steps used for 2.0 are written up in [`docs/RELEASING.md`](docs/RELEASING.md) and the store tools in [`tools/store/`](tools/store/README.md); Sterling wants all future releases done this way. Sterling (2027-01-01): 2.0 holds unless a major bug; Bar Graph 2 picks up family learnings quietly, without frequent releases; the listing text and images keep being refined; the main GIF gets refined later (perhaps no Quick View, a longer end hold).
4. After the release: the open round 3 ideas (a smaller preview package, BG-CD3-05; Rainbow's mapping, BG-CD3-02; section order and the pinned preview size, BG-CD3-07/08; the preview build script outside root, BG3-04).

**Open questions and decisions:**

| Question | State | What would settle it |
|---|---|---|
| Battery/step ring? | Not in the current build. Sterling leaned **no ring** (2026-10-12) and floated small bars in the side gutters instead | Sterling's call |
| Gray unfilled track on black-and-white watches ("Show unfilled bars") | Off by default. Seen on a watch 2026-12-22 as a checkerboard, too bright; now a sparse dot grid (one pixel in four), which Sterling reports looks good on his Classic (2027-01-01) | — |
| `health` capability in `appinfo.json` | **Removed 2026-12-09** on Sterling's word ("don't wanna ask for stuff we don't need") | — |
| Timeline Quick View | The bar top stays still and the slots shrink to leave at least x above the peek (Sterling, 2026-12-23); labels thin to every other line and the date hides. Checked in the emulator; the Time Round emulator shows no Quick View | A look on a watch |
| License | GPL-3.0-or-later for code (`LICENSE`), CC BY-SA 4.0 for images and docs | — |
| Lumen's review branch `lumen/pebble-audit-2026-12-02` | Written against an older `master`; stale. Not merged | Check anything against current `main` before using it |
| `CONTEXT_SEED.md` | Deprecated March 2026 snapshot, kept for history | Keep or delete; nothing depends on it |

**Known issues (brought current 2026-12-23)** (see also "Known bugs and traps"):

- Builds have been worn since 2026-12-21, most recently build 25 on the Classic (2027-01-01); build 26 differs only in the fixes listed under v2.54 in `CHANGELOG.md`.
- If the phone cannot report the platform, the settings page shows the color section, even on a black-and-white watch (by design in the shared settings kit: offering color costs nothing on a B&W watch; since kit v3 such a page is not offered heart rate, which Bar Graph doesn't use anyway).
- Settings page keyboard focus (shared kit, BG2-LUM-02): fixed in kit 4 (2026-12-09). Presets, swatches, fold rows and palette cells take Tab, Enter and Space, Escape closes the picker, and focus shows an outline. Checked by parsing the page only; not yet tried in a phone browser or screen reader.
- Not tested on a watch: 24-hour mode since the unit layout, and the config page on a real phone since kit 9. Settings saved by a development build (key 2) are deleted when build 17 starts; the phone resends its saved copy at start, so nothing is lost while the phone is connected.
- (Arlo review, 2026-12-03) `prv_geo_round()` derives `r` from `w` but centres its chords on `h/2`. Correct for chalk and gabbro (both square); it would break quietly on a non-square round screen, if one ever ships.

**Pending device checks:** every platform on a physical watch; config page and AppMessage on a phone; the gray track on 1-bit screens.

---

## Current status

- **App ID (UUID):** `7877d44d-e0eb-4582-8747-e4e0a4eca2ba`, Bar Graph 2's own since 2026-12-03. Until then the manifest reused `00b3c1f8-31e6-4e9a-8e16-fab218cf1983`, the ID of Cameron's 2014 Bar Graph, which is still listed; Sterling chose a separate app over taking over that listing. Never change the UUID after the first public release: it is how the store and the watch know the app.
- **Released 2027-01-01** as v2.0: [Pebble App Store](https://apps.repebble.com/6b37cae1efe9a20009ea2d26) · [Rebble App Store](https://apps.rebble.io/en_US/application/6b37cae1efe9a20009ea2d26), app ID `6b37cae1efe9a20009ea2d26` on both. **Updates go to both stores separately:** each new release (.pbw and notes) and each listing change goes to the Rebble developer portal and the Pebble developer dashboard in turn. The first listing was made on Rebble and copied with the Pebble dashboard's import; until an update shows otherwise, assume later changes don't carry over. Rebble takes 5 screenshots and up to 3 banners per watch; the Pebble store takes up to 8 screenshots and one banner per watch.
- **Internal version v2.54** (build 26, 2027-01-01, the store build). Every internal version and test build is in the build table below and in `CHANGELOG.md`.

### Versions and test builds (Sterling's rule, 2026-12-21)

- **Public version** changes only when Sterling puts a new version in the store. Planned first release: **2.0** (Sterling may make it a little higher; his call).
- **Internal version** is the development checkpoint and moves with the work (commits), so it runs ahead of the public number. Both are tracked and both can be referred to. Internal is now **v2.54** (2027-01-01, round 3 fixes, build 26; v2.53 2027-01-01, settings page switches fixed, build 25; v2.52 2027-01-01, the line under the name on the settings page, build 24; v2.51 2027-01-01, self review before round 3; v2.50 2026-12-31, package without the phone-code source map, preview; v2.49 2026-12-31, intro split by launch reason, started on landing, flat speed, preview; v2.48 on 2026-12-29, empty 0.2 s then the date slides up before the bars, preview; v2.47 on 2026-12-28, gentler launch ease, preview; v2.46 earlier that day, longer staggered launch, preview).
- **Test builds** handed over for watch testing are numbered per face, starting at 1, and named `Bar Graph 2 - v2.0 - int v<internal> - build N - <commit>.pbw`. Add a row here for every build handed over.
- **Previews and mockups use 12-hour time** (Sterling, 2026-12-23: "I meant when you do proviews and mockups"): the face itself follows the watch's 12/24-hour setting and keeps doing so, but screenshots, comparison images and store art default to 12-hour. The emulator starts in 24-hour: run `pebble emu-time-format --format 12h` for each platform before shooting.

| Build | Date | Public / internal | Commit | Notes |
|---|---|---|---|---|
| 1 | 2026-12-21 | v2.0 / v2.29 | `831670a` | Refused by the iPhone Pebble app (no `resources` block). |
| 2 | 2026-12-21 | v2.0 / v2.29 | `72d2b89` | Installed on the watch from the phone. |
| 3 | 2026-12-22 | v2.0 / v2.30 | `54a3474` | Settings kit 8: presets four across, color tree with +/- boxes on the left and group lines. |
| 4 | 2026-12-22 | v2.0 / v2.31 | `5751fd1` | Unfilled bars on black and white are a sparse dot grid (darker); settings kit 9. |
| 5 | 2026-12-22 | v2.0 / v2.32 | `9991af7` | Rect bar spacing: digits 1x, lines 2x, centre gap 2x (bars 29 px on 144 px screens, 48 on Time 2). |
| 6 | 2026-12-22 | v2.0 / v2.33 | `63fbb1c` | Round spacing on the same rule: digits x, centre 2x, top tick x (bars 24 px on Time Round, 52 on Round 2). |
| 7 | 2026-12-23 | v2.0 / v2.34 | `ff421a9` | Sterling's picks: Time 2 x 7 (bars 44), round top tick 0 (bars 29 on Time Round, 58 on Round 2). |
| 8 | 2026-12-23 | v2.0 / v2.35 | `98b084f` | Round 2 top tick 2x (bars 46); other screens as build 7. |
| 9 | 2026-12-23 | v2.0 / v2.36 | `c66c740` | Round: a nub of x on each line toward the digits (bars 24 px on Time Round, 40 on Round 2). |
| 10 | 2026-12-23 | v2.0 / v2.37 | `eb67a89` | Digit boxes shifted by the glyphs' blank columns, so every space by the digits is exact (was 1 px off on 144 px minutes, Time 2 and round). |
| 11 | 2026-12-23 | v2.0 / v2.38 | `0f3802c` | "Digits in the center" setting on rect watches, off by default (the mirrored layout). |
| 12 | 2026-12-23 | v2.0 / v2.39 | `c68afa4` | "Show unfilled bars" and "Show tips" on by default for Time 2 and Round 2, off elsewhere. |
| 13 | 2026-12-23 | v2.0 / v2.40 | `835fdef` | "Digits in the center" takes a 1x inner nub (outer line u+x); Round 2 bars 44 px with a 1x inner nub. |
| 14 | 2026-12-23 | v2.0 / v2.41 | `3f7214d` | Round 2 x 7, the Time 2's, so the two match span for span (top tick 5 px). |
| 15 | 2026-12-23 | v2.0 / v2.42 | `1ca4c90` | Round date gap 2x (Time Round 10 px, Round 2 14 px); rect stays 1x. |
| 16 | 2026-12-23 | v2.0 / v2.43 | `2b3d1b8` | Quick View holds the bar top still on every watch, with at least 1x from the 00 labels to the peek (Round 2's top no longer drops 4 px). |
| 17 | 2026-12-23 | v2.0 / v2.44 | `0dee622` | Housekeeping before the store: one drawing routine for both shapes (pixel-identical in the emulator), saved settings under a tidied struct (`SETTINGS_KEY` 3), docs aligned. |
| 18 | 2026-12-24 | v2.0 / v2.45 | `d4317bc` | Preview: live preview at the top of the settings page, all seven watches (tools/preview, shared with TallBoy and Radium). Side branch. |
| 19 | 2026-12-28 | v2.0 / v2.46 | `f1a7719` | Preview: launch climb 0–0.75 s, bars 0.5–1.25 s (was 0–0.5 and 0.3–1.1 s). Side branch; build 17 stays the store candidate. |
| 20 | 2026-12-28 | v2.0 / v2.47 | `11d4ebc` | Preview: gentler launch ease-out (quadratic), no stall before the landing. Side branch; build 17 stays the store candidate. |
| 21 | 2026-12-29 | v2.0 / v2.48 | `9ae43cb` | Preview: 0.2 s empty screen during the watch's own opening slide, then the date slides up from the bottom before the bars build; 1.65 s launch. Side branch; build 17 stays the store candidate. |
| 22 | 2026-12-31 | v2.0 / v2.49 | `854d3c7` | Preview: launch starts on the landed signal, flat speed, split by launch reason. Fresh: date 0-0.3 s, climb 0.2-0.8 s, fills 0.6-1.2 s. Coming back: date and scale pre-drawn, fills 0-0.6 s. Side branch; from now on the newest build is the store candidate. |
| 23 | 2026-12-31 | v2.0 / v2.50 | `689b6c3` | Preview: the .pbw leaves out the phone code's source map (0.42 MB, was 0.78). Same face. Side branch; store candidate. |
| 24 | 2027-01-01 | v2.0 / v2.52 | `8f415bd` | Self review before round 3 and the settings page's line under the name (kit 11). Watch face unchanged apart from the cleanup in the CHANGELOG. |
| 25 | 2027-01-01 | v2.0 / v2.53 | `98e4f5c` | Settings page: switches keep their 44 px size (kit 12). Watch face unchanged. |
| 26 | 2027-01-01 | v2.0 / v2.54 | `93dfdcf` | Round 3 fixes: listing reads "like a chart"; the unfilled bar shows on Solar, Amber, Cobalt, Ocean and Sapphire; focus wakeups stop after the launch. The store build. |
- Branch: `main`. The default branch was renamed from `master` to `main` on 2026-12-31 (Sterling); older entries below say `master` because that was its name then.

## Design intent

Bar Graph is Sterling's oldest watchface design (2013). It reads the time as data visualization: two bars fill like a chart, and the digits are axis labels, not the time itself. It sits at the **artful** end of the balance between easy to read and artful that runs through his watchfaces: the time is exact but slow to read, there is no extra information riding along, and there is no way to switch to a precise view. In Sterling's design notes the bar graph makes the time deliberately "artfully vague" (2026-09-28), and he judges the result as looking good but somewhat obtuse, the least successful of his faces on that balance (2026-12-03); he already called it not very glanceable in a 2015 Pebble design talk. Bar Graph 2 keeps that position on purpose; adding a precision path or ambient data would make it a different face.

What the rebuild preserves and why:

- **Two bars near the centre with symmetric gutters**, labels outside, nubs pointing outward. The 2013 face is the reference composition (see `docs/images/Bar_Graph_v1-01.jpg` and `BarGraph-Pebble-Aplite_v1.0-01.png`; its 144×168 background bitmap of labels and tick lines, drawn by Sterling and given to Cameron for the 2013 app, was `resources/images/face.png` until 2026-12-03, when it was removed because nothing built it; it is still in git history). Pushing the bars to the screen edges, or filling the whole screen, was tried in March 2026 and rejected as wrong.
- **Graduation lines that read through the fill.** Lines show on the empty part; background-colored cuts show them inside the fill. The fill stops exactly at a line until it has passed it, and the line it has reached stays lit across its top (since 2026-12-09; before, the fill covered that line and a finished hour looked a pixel taller than its slot). On color watches "Cut lines into filled bars" (on by default) can be turned off so each line keeps its own line color across the fill too (Sterling, 2026-12-09).
- **Digits aligned to the lines, not to the bar volume.** Sterling, 2026-10-11: "the LINES separating the hours/minutes should line up vertically with the hour/minute digits. (not the bar volume)".
- **Blocky, data-like type.** The Leco date "fits really well. good n blocky for a bar graph" (2026-10-11). Digits are bold Gothic: a regular-weight comparison was tried on 2026-10-12 and Sterling chose "all bold for hours and minutes" (2026-10-14, confirmed 2026-10-16).
- **Tuned by eye, then made systematic.** The October 2026 tuning went past a faithful copy: "better than the original, actually" and "It's now better than the original... looks really well balanced" (2026-10-11). On 2026-10-14 Sterling asked for the widths to be "a smidge wider and more mathematically harmonious", "formalizing it and locking in a system instead of making it close eyeballed": the unit system below.
- **Color as an option, classic by default.** The default is white on black with no visible unfilled track, as in 2013. Color, presets and per-element control follow the Radium 2 settings design ("we pretty much want to replicate how radium did color options", 2026-10-11).

Sterling's reactions by platform during the October tuning: flint and emery "perfect, lock it in!"; chalk and gabbro "about right!"; aplite/basalt/diorite date "font size good, but could nudge up about 2px" (all 2026-10-11).

---

## Human / AI role split

| Role | Responsibility |
|---|---|
| **Sterling Ely** | Design and product decisions, visual review (simulator and devices), store submission, public version numbers |
| **AI collaborator (Claude)** | C and JavaScript implementation, measurement from screenshots, commits, documentation |

Sterling makes every design call. Layout, geometry and look changes go to him as emulator screenshots before they are treated as done.

---

## Repository structure and code map

```
SterlingEly/BarGraph2 (main)
├── PROJECT_CONTEXT.md   ← this file (technical record)
├── README.md            ← human overview
├── STORE_LISTING.md     ← store listing (unpublished: the file is the listing)
├── CHANGELOG.md         ← changes, newest first
├── CONTEXT_SEED.md      ← deprecated March 2026 snapshot, history only
├── appinfo.json         ← manifest: UUID, platforms, appKeys (message keys)
├── wscript              ← local SDK build script (CloudPebble uses its own)
├── resources/images/    ← menu_icon_bw.png and menu_icon_color.png (Sterling's 2026 icons, not declared in the manifest)
├── tests/pkjs.test.js   ← phone-side settings tests: node tests/pkjs.test.js
├── docs/images/         ← development captures with an index README
├── docs/wip/            ← unfinished or diagnostic code, never built from here
└── src/
    ├── main.c           ← the whole watch side (see below)
    └── pkjs/
        ├── index.js     ← phone side: settings storage and AppMessage relay
        ├── message.js   ← turns the page's saved settings into the AppMessage the watch reads
        ├── config.js    ← the settings page: presets, color tree, sections, theme
        ├── preview.js   ← the live preview on the settings page (shared with the sibling faces)
        ├── preview_faces.js ← generated: main.c compiled to WebAssembly, one module per watch
        └── settings_kit.js ← shared with Radium 2, TallBoy and Monogram: layout, controls, color picker, page shell

tools/preview/           ← builds preview_faces.js from main.c (build.sh, face.c, shim.c, fonts; see its README)
```

| File | What it does |
|---|---|
| `src/main.c` | Settings struct and persistence; palette (`prv_pal`); layout per shape (`prv_geo_rect()` for 144×168 and emery, `prv_geo_round()` for chalk and gabbro) into a `Geo`; one drawing routine for every watch (`prv_draw_face()`, with `prv_draw_line()` the only shape-specific part); Quick View (`prv_quick_view()`); the launch animation; minute tick handler and date string; `inbox_received()` for settings from the phone; window and app lifecycle. Every per-platform constant is at the top of the file. |
| `src/pkjs/index.js` | Opens the settings page with the saved settings and the watch's platform name; on close, saves the result in `localStorage` and sends it to the watch; resends the saved set when the face starts. |
| `src/pkjs/config.js` | The settings page on the shared kit, and `buildUrl(platform, current)`. |
| `src/pkjs/settings_kit.js` | The settings kit shared with Radium 2, TallBoy and Monogram. Change it in one face and copy it to the others. |
| `src/pkjs/message.js` | Builds the AppMessage from the page's saved settings (the same keys as `appinfo.json`). |
| `src/pkjs/preview.js` | Runs the live preview: loads the watch's module from `preview_faces.js`, feeds it the page's settings and the sample time (Wed Sep 30, 8:40), and draws its frame buffer. Shared with the sibling faces; sample fields this face has no key for (weather, health) are dropped. |
| `src/pkjs/preview_faces.js` | Generated by `tools/preview/build.sh`: `main.c` compiled to WebAssembly for each watch. Rebuild it after any change to `main.c`. |
| `tests/pkjs.test.js` | Loads `index.js` with a fake `Pebble` and `localStorage` and checks that damaged saved settings and odd page replies never throw, and that a normal save is sent and resent. Run with `node tests/pkjs.test.js`. |
| `wscript` | Standard `pbl_program` + `pbl_bundle` build for current SDKs (taken from Lumen's review commit `da89fc4` on 2026-12-03). |

**Critical path rule:** the C source must be `src/main.c` (flat). A second copy at `src/c/main.c` breaks CloudPebble imports.

---

## Build and run

> **Stable.**

**CloudPebble** (how the face has been built and tested so far): import from GitHub `main`; CloudPebble generates its own build script. No font or image resources need registering: the face uses only system fonts, and `appinfo.json` declares an empty `resources` block. Menu icons, if wanted in the CloudPebble project, are added in its UI.

**Local SDK:** `pebble build`, then for example `pebble install --emulator basalt`. `main` builds for all seven platforms with SDK 4.47.3 (built from PebbleOS source; last checked 2026-12-03); the tree at `96ada87` also built for five platforms with the older SDK 4.3 (aplite, basalt, chalk, diorite, emery). Lumen built a review branch with the official SDK 4.44 on 2026-12-02.

**Installing from the phone, no computer (2026-12-21):** put the built `.pbw` somewhere the phone can open files, open it there and choose the Pebble app; it installs on the connected watch. Checked on iPhone with Pixel Sampler and Bar Graph. The Pebble app on iPhone refuses a `.pbw` whose `appinfo.json` has no `resources` block ("error side loading app"), even when the face uses no resources, so the manifest keeps an empty one (`"resources": { "media": [] }`) and `wscript` stops the build with a clear message if it is ever missing.

**`appinfo.json` rules (CloudPebble):**

- Message keys are an `"appKeys": { "Name": number }` object. The array form `"messageKeys": [...]` generated no `MESSAGE_KEY_*` constants in CloudPebble (build failure, March/April 2026).
- `"resources": { "media": [] }`, an empty list (added 2026-12-21). The Pebble app on iPhone refused to sideload the build without it ("error side loading app"), while Pixel Sampler, which has the empty block, installed; with the block added, Bar Graph installed (confirmed on the phone). Declaring actual resources here caused "Unsupported published resource type" errors in CloudPebble (2026), so the list stays empty.
- No tilde (`~`) in resource file names: it broke CloudPebble's GitHub import (menu icons renamed 2026-03-08).
- Current SDKs accept this old manifest format for this face as of 2026-12-03 (with `capabilities: ["configurable"]`; `health` was dropped 2026-12-09 as unused). The face asks for no permissions: it reads no health data, location or network, and a `data:` settings page needs none.

**Committing:** binary files (images) go in with git and are checked with `file` afterwards; a GitHub connector once stored two icons as base64 text (fixed in `4fde4fb`). Claude's commit subjects start with `[claude]`.

---

## Architecture

### Frame drawing

One full-screen layer; `draw_layer()` clears to the background color, works out the layout for the screen shape (`prv_geo_rect()` or `prv_geo_round()`) and calls `prv_draw_face()`, which draws every watch. Only the graduation line itself differs by shape (`prv_draw_line()`: rect lines end at their nubs or, with "Digits in the center", at the screen edges; round lines run out to the circle). The time is read once a minute (`MINUTE_UNIT`); every redraw is complete. Draw order:

1. **Unfilled track** for each bar, only when its color differs from the background (on color watches the track takes its dim color only with "Show unfilled bars" on; off, it is the background).
2. **Graduation lines**, all thirteen (00 to 12/60), across each bar with their nubs, and on round screens out to the rim. No line in the gap between the bars or in the centre column.
3. **Fills** (`prv_fill_bar()`): hour then minute, covering only the rows strictly between the fill's top and the 00 line, so the line the fill has reached stays visible; then the **tips** ("Show tips" on, color watches): the top of each fill, from the fill's top down to where it stood one step ago (the previous hour, in 12- or 24-hour mode; the previous minute, so the minute tip is a one-minute sliver; until 2026-12-09 it ran down to the last 5-minute line), drawn in the tip color. Tips go before the cuts, so the line under a tip still shows.
4. **Lines inside the fill**: 1 px lines across the fill at each interior graduation, only where `ty > fill_top` (strictly inside the fill), in `pal.hcut` / `pal.mcut`: the background color (cut, the classic look) or, with `CutLines` off on a color watch, the line color. At `ty == fill_top` the line stays as the fill's top edge, in its line color. Using `>=` makes a separator appear one slot early.
5. **24-hour mode:** extra half-slot lines in the hour fill (same cut color), so each of the 24 hours shows as its own block.
6. **Digits**, then **the date**.

**Launch animation (2026-12-10; timing settled 2026-12-31).** How the face was opened picks one of two intros (`prv_launch_start()` reads `launch_reason()`). Fresh (picked in the watchface list, or opened from the phone): from the background color, the date slides up from the bottom (0 to 0.3 s), the graduations, labels and unfilled track climb from the 00 line (0.2 to 0.8 s), and the fills rise to the time (0.6 to 1.2 s). Any other way in (back from the menu, Timeline or an app, a timeout, start-up): the date, graduations and track are whole in the first frame and ride in with the watch's own opening animation, and only the fills rise (0 to 0.6 s). Every motion moves at a flat speed. The clock starts when the watch says the face has landed (`did_focus`, `prv_did_focus()`), or after `LAUNCH_LAND_SAFETY_MS` (1.5 s) if that never comes; since build 26 the face stops listening for focus changes once the launch has started. An `AppTimer` steps every 33 ms and places each frame by elapsed real time, as in Radium's launch, so a slow draw drops frames rather than stretching the animation; no timer runs after the intro. Each tip keeps its finished height while riding the top of its rising fill (`prv_launch_tip_bottom()`). `DEBUG_LAUNCH_TAP 1` makes each tap advance one 33 ms frame, for emulator frame captures; it must be 0 in a release. The earlier versions (an empty 0.2 s, eased curves, 1.65 s) are in `CHANGELOG.md`.

### Fill math

```c
dh    = show24 ? hour : (hour % 12 == 0 ? 12 : hour % 12);   // 12 o'clock = full bar (v2.24)
hfill = show24 ? (bar_h * dh / 24) : (slot_h * dh);
mfill = (slot_h * minute) / 5;                                // grows a pixel or two per minute
```

In 12-hour mode noon and midnight both show a full hour bar; in 24-hour mode midnight is empty.

### Horizontal layout: the unit system (v2.25–v2.27, 2026-10-14)

`u` = `UNIT_PX` (layout unit), `n` = `NUM_PX` (ink width of "00", measured by Sterling from simulator screenshots on 2026-10-14).

| Screens | Font | u | n | Source of u |
|---|---|---|---|---|
| aplite, basalt, diorite, flint, chalk | Gothic 14 Bold | 12 | 11 | Sterling: "probably best to just use 12 px as the unit for low res" |
| emery, gabbro | Gothic 18 Bold | 14 | 14 | equal to the digit width |

**Rectangular screens** (Sterling's rule, 2026-12-22: "if the space from the digits is 1x, maybe the empty line space before the bars is 2x… and the space between the bars is 2x"; x is `SPACE_PX`, 5 px on 144 px screens and 7 on emery, Sterling's picks from emulator comparisons on 2026-12-23):

```
margin u | number n | space x | nub 2x | BAR | gap 2x | BAR | nub 2x | space x | number n | margin u
bar = (w - 2u - 2n - 8x) / 2      (an odd leftover pixel is added to the centre gap)
```

| | aplite / basalt / diorite / flint (144 px) | emery (200 px) |
|---|---|---|
| hour digits, right edge | x 23 | x 28 |
| hour nub | 10 px, x 28–37 | 14 px, x 35–48 |
| hour bar | x 38, 29 px wide | x 49, 44 px wide |
| centre gap | 10 | 14 |
| minute bar | x 77, 29 px wide | x 107, 44 px wide |
| minute digits, left edge | x 121 | x 172 |

On 144 px screens the bars now sit almost exactly where the 2013 original had them (x 38–67 and 76–105, 30 px wide). Before 2026-12-22 (Sterling's rule of 2026-10-14) the space and nub were u/2 each and the gap u: bars 31 px at x 35 and 78 on 144 px, 51 px at x 42 and 107 on emery, nubs 6 and 7. Round screens are unchanged.

Before v2.25 the 144 px layout was the 2013 geometry (hour bar x 38, bars 30 px, minute bar x 76, nubs 8, label gap 8, hour digits ending at x 22, minute digits from x 122) and emery scaled it by 200/144 (bars 41 px at x 52 and 105).

**Round screens** (Sterling's rule, 2026-10-14, as adjusted the same night): the digits sit in a centre column between the bars.

```
rim | outer tick | BAR | nub x | x | number n | 2x | number n | x | nub x | BAR | outer tick | rim
```

Since 2026-12-22 round screens use a spacing unit x like the rect screens' (`ROUND_X`: 5 px on chalk, as on the 144 px rect screens; 7 on gabbro since build 14, as on the Time 2, for parity: Sterling, 2026-12-23, "I like parity when reasonable"; it was 6), following Sterling's rule ("if the space from the digits is 1x... the space between the bars is 2x"; for round, Sterling: "let's look at a few tweaks on round too and dial in exactly how they should sit for all faces"). The bar's inner edge is fixed by the centre column (`ROUND_IN` x and `ROUND_MID` 2x). Its outer edge: on chalk it is fixed by the **top** graduation line, whose outer tick from the rim (inset 2 px) to the bar is `ROUND_STUB` 0, so the bar's top outer corner meets the rim inset. On gabbro the bars are a fixed 44 px (`ROUND_BAR`, since build 13), the Time 2's width, so Round 2 and the Time 2 with "Digits in the center" match span for span (x 7 on both since build 14); the top line's outer tick is then 5 px (8 px at x 6 in build 13) (it was 2x, 12 px, with 40 px bars). Sterling, 2026-12-23: "For round 2, let's do 1x nub and 44px bars". Either way the bar is never wider than the circle allows at its top (Sterling's check, 2026-12-23: "key is that bar is not wider than smallest width at top"). Sterling picked these from emulator sheets with unlit bars and 12-hour time on 2026-12-23. The lower lines run from the bar to the rim, so their ticks get longer as the circle widens.

| Top tick (with x and 2x in the centre) | chalk bar width | gabbro bar width |
|---|---|---|
| 0 | **29 px** | 58 px |
| x | 24 px | 52 px |
| 2x | 19 px | **46 px** |

Those widths are before the inner nub. Since 2026-12-23 each line also runs x from the bar toward the digits (`ROUND_NUB`), which takes x from each bar on chalk: **24 px** (current). Gabbro's bars are now a fixed **44 px** (`ROUND_BAR`, the Time 2's width, Sterling: "For round 2, let's do 1x nub and 44px bars"), growing outward, which leaves the top line an outer tick of 5 px at x 7.

Before 2026-12-22 the centre spaces were u/2 and u with a top tick of 0 (`ROUND_TOP_TICK_HALVES`): chalk 27 px, gabbro 56 px. Sterling's first rule (2026-10-14) asked for a one-unit top tick (chalk 15 px, too thin), then half a unit, then "maybe even zero units for the top bar".

Gabbro's widths grew by 6 px on 2026-12-17 (from 50, 43 and 36) when its bars started 5 px lower, where the circle is wider.

Before v2.26 the round bars were 28 px on chalk (scaled by width on gabbro) with 5 px from label to bar and a 3 px half-gap between the label columns (`ROUND_BAR_W_REF`, `ROUND_PAD_REF`, `ROUND_C_REF`).

### Vertical layout

| Screens | 00 line (bar bottom) | slot | 12/60 line (bar top) | date box top |
|---|---|---|---|---|
| 144×168 | y 140 | 11 px | y 8 | y 144 + `DATE_Y_ADJ` (aplite/basalt/diorite 140, flint 144) |
| emery | y 191 | 15 px | y 11 | y 196 |
| chalk | y 137 | 10 px | y 17 | y 145 (y 149 before 2026-12-23) |
| gabbro | y 189 | 13 px | y 33 | y 201 (y 206 before 2026-12-23) |

**Spacing rule (Sterling, 2026-12-17):** "top/bottom margins should be equal, with the rest going between date and graph", and that gap ideally "pretty much equivalent with the top and bottom margins". Measured on the ink with the widest date (`DEBUG_FIXED_DATE`), at the centre line on round screens, as top margin / graph-to-date gap / bottom margin:

| Screens | Before (2026-12-17) | 2026-12-17 | Now (2026-12-23) |
|---|---|---|---|
| 144×168 (all four) | 4 / 4 / 5 | 4 / 5 / 4 | 4 / 5 / 4 |
| emery | 7 / 6 / 6 | 6 / 7 / 6 | 6 / 7 / 6 |
| chalk | 13 / 9 / 18 | 13 / 14 / 13 | 13 / 10 / 17 |
| gabbro | 23 / 7 / 33 | 28 / 19 / 28 | 28 / 14 / 33 |

**Date gap rule (Sterling, 2026-12-23):** the gap from the 00 labels to the date is **1x on rect** (5 px on 144 px, 7 on the Time 2; it already was, "seemingly by coincidence") and **2x on round** (10 px on the Time Round, 14 on Round 2), because the circle already gives round screens extra room above and below. It is close to splitting the difference between the old round gaps and the rect ones (Sterling: "split the difference nudge AND nearly give a 2x gap for round"). The widest dates now clear the curved edge by about 6 px at their bottom corners (6.5 on chalk, 6.2 on gabbro; they were 3 and 2.3). The widest, found by measuring every date: "MON MAY 01" (85 px, Gothic 18 Bold) on chalk and "WED MAR 02" / "WED MAR 28" (158 px, Leco 26) on gabbro.

The gap runs from the bottom of the 00 labels to the top of the date (from the 00 line it is 4 px more on 144×168, 5 on the rest). On gabbro the widest date ("WED MAR 28", Leco 26) can't sit lower than 28 px from the bottom without its corners crossing the 2 px rim inset, so equal margins left no room for a bigger gap at 14 px slots; the slots went to 13 px (bars 156 tall instead of 168). The bars start lower there, where the circle is wider, so under the top tick rule (`ROUND_STUB`) they are a few pixels wider.

**Quick View (rect 2026-12-03; round screens since 2026-12-04):** rather than let the peek hide the bars, `prv_quick_view()` squishes them into the space above it: labels go to every other line and the date hides. The rule since 2026-12-23 is below; before it, rect screens kept the bottom margin equal to the top one (the same result there) and round screens pinned the bars to the peek, so Round 2's top dropped 4 px.

**Quick View rule (Sterling, 2026-12-23):** "ideally the top stays still and the bottom moves to compress to meet it", like TallBoy's digits, with "Yes, 1x" for the gap. On every watch the bar top stays where it is at full screen and the 12 slots shrink to the largest whole size that leaves at least x between the 00 labels' ink and the peek (`LABEL_INK_B`: how far that ink hangs below its line, 4 px in Gothic 14 Bold, 5 in Gothic 18 Bold). Whole-pixel slots put the leftover in the gap: 10 px on 144 px screens and the Time 2 (unchanged), 15 px on Round 2, whose top used to drop 4 px. The Time Round emulator shows no Quick View.

144×168 values come from `V1_*` constants scaled by `h/168` (1:1 there); the October 2026 tuning made the slots 11 px (the 2013 face used 10). Emery and the round screens are hand-set (`EMERY_*`, `ROUND_SLOT_H`, `ROUND_BAR_TOP`, `ROUND_DATE_DY`). Until 2026-12-17 the round screens computed it: bars took two thirds of the height, bars plus date box were centred as a block and moved down 2 px (`ROUND_SHIFT_Y`), with a `4 × h / 180` gap; that gap now only sets the space under the 00 labels in Quick View.

### Fonts

System fonts only (no resources).

| Screens | Digits | Date | `DATE_Y_ADJ` |
|---|---|---|---|
| aplite, basalt, diorite | Gothic 14 Bold | Gothic 24 Bold | −4 |
| flint | Gothic 14 Bold | Leco 20 Bold Numbers | 0 |
| chalk | Gothic 14 Bold | Gothic 18 Bold | +3 |
| emery, gabbro | Gothic 18 Bold | Leco 26 Bold Numbers AM/PM | 0 |

- **Digit font checked again (2026-12-22, Sterling: "maybe there's something better in stock?").** On 144 px screens and chalk the 10-11 px line pitch leaves only the Gothic 14 family (regular lost to bold on 2026-10-14). On emery and gabbro, Leco 20 Bold Numbers stacks into a solid column (its digits are about 14 px tall on a 15 px pitch, "00" about 30 px wide) and Bitham 18 Light reads thin next to the bold bars. Gothic 18 Bold stays.
- **Leco has letters only on newer firmware.** On aplite, basalt, chalk and diorite it draws the weekday and month as empty boxes (seen in the simulator, 2026-10-11), so those use Gothic.
- **Digits on the lines:** each digit's text box (`LABEL_LH` tall: 16 px for Gothic 14, 22 for Gothic 18) is centred on its line and lifted `LABEL_DY` = 1 px. Measured from simulator screenshots: digit centres land exactly on the lines (aplite, 2026-10-11).
- **Date box height** 40 px on rect screens on purpose: Gothic 24 needs about 28 px, and a shorter box made the date vanish. Round screens reserve `ROUND_DATE_BOX` (25 px chalk, 34 gabbro).
- **Date format:** "WED DEC 16": all caps, no comma, two-digit day ("FRI MAR 06"), built from fixed English name tables (not strftime) in `tick_handler`. `s_date_buf` is 16 bytes. Changed on 2026-12-17 from the classic "Wed, Dec 30" (kept on 2026-12-11) to the short day & date form now shared by every face. Sterling: "when using leco, all caps" and "when writing “WED DEC 16” kill the comma… So bar graph should be all caps (both fonts) and no comma too. Anytime that day/date format shows up that's how it goes (longer can start shifting to mixed case with comma, ie “Wednesday, Dec 16”)". Widest dates: 158 px in Leco 26 (emery, gabbro), 125 px in Leco 20 (flint), 92 px in Gothic 24 Bold, 85 px in Gothic 18 Bold (chalk). Store screenshots taken before this date show the old style.

### Colors and settings

`BarSettings` (saved with `persist_write_data` under `SETTINGS_KEY` **3** since 2026-12-23, when the struct was tidied before the first store release; key 2 held the development layout and is deleted on load, key 1 the pre-v2.23 one). Fields in saved order:

| Field | Default | Notes |
|---|---|---|
| `Background` | black | |
| `Date` | white | |
| `HourDigit`, `MinuteDigit` | #ffaa55, #aaffff | a shade lighter than each bar |
| `HourLine`, `MinuteLine` | #ffaa55, #aaffff | lines, borders, nubs and ticks of each bar; the digit colors since 2026-12-09 (Sterling: lines "lighter to match the numbers instead of the bars"), the bar colors before |
| `HourLit`, `MinuteLit` | #ff5500, #00ffff | filled part |
| `HourDim`, `MinuteDim` | #550000, #005555 | unfilled track, drawn only with `ShowTrack` on (color watches) |
| `HourTip`, `MinuteTip` | #ffaa55, #aaffff | the top of each fill (the latest hour, the latest minute), with `ShowTips` on |
| `InvertBW` | false | black-and-white watches only: black on white |
| `ShowTrack` | true on emery and gabbro, else false | "Show unfilled bars" (black and white: "Show unfilled track"), every watch. Color: the unfilled part in the dim colors. Black and white: a sparse gray dot grid (one pixel in four; dark gray, or light gray when inverted). Off: the classic look |
| `ShowTips` | same as `ShowTrack` | "Show tips", color watches only. **Pairing rule (Sterling, 2026-12-23):** tips and unfilled bars go together, since each helps the other read; their defaults are the same switch value (`TRACK_TIPS_DEFAULT` in main.c, `trackTipsDefault()` in config.js), on for emery and gabbro and off elsewhere, and previews and store images show both on: the top of each fill in the tip colors. Split from `ShowTrack` on 2026-12-09 at Sterling's word ("two switches probably a good idea. Sorta like the pace/battery override on radium"); a two-color tip would match its fill, so the page hides it on black and white (added at the end of the struct 2026-12-09) |
| `CutLines` | true | "Cut lines into filled bars", color watches only: lines inside a filled bar in the background color (on, the classic look) or in their line color (off). Black-and-white watches always cut, since their lines and fills share one color; the page hides it there (added at the end of the struct 2026-12-09) |
| `BtBuzz` | true | "Buzz on Bluetooth loss": a double buzz when the phone disconnects, skipped during Quiet Time; the same switch as Radium and TallBoy (added at the end of the struct 2026-12-10) |
| `DigitsCenter` | false | "Digits in the center" (rect watches; the page hides it on round): the digits between the bars, spaced like Round 2: edge, line u+x, bar, nub x, space x, digits, gap 2x, digits, space x, nub x, bar, line u+x, edge. The bar width is the normal layout's. Not an exact mirror since build 13: the inner nub is x, not the normal 2x, and the x freed goes to the outer line (Sterling, 2026-12-23: "2x nub on standard becomes 1x nub on centered, and the extra space is added to the outer margin"). Build 11 was the exact mirror. Added at the end of the struct 2026-12-23 |

`prv_pal()` resolves these into a `Pal` each frame. On aplite, diorite and flint (`PBL_BW`) the twelve colors are ignored: foreground and background come from `InvertBW`, and the track is gray only with `ShowTrack`. On color watches, with `ShowTrack` off the dims resolve to the background, and with `ShowTips` off the tips resolve to the fill colors, so nothing extra is drawn.

A field may be added at the end of `BarSettings` without a new `SETTINGS_KEY`: `persist_read_data()` copies only the bytes that were saved, so an older record fills the fields it has and the new one keeps its default; `prv_load_settings()` must then accept the older size too. It reads only the current size today; any other size (a damaged or foreign record) is ignored and the defaults stay, rather than being read as colors that might draw the face black on black. Reordering or removing a field needs a new key. Under key 2 the struct grew this way five times (2026-12-04 to 12-23), with a retired `Unused24h` byte in the middle and a rule that copied `ShowTrack` into `ShowTips` for records from before the split; key 3 dropped all of that.

### Phone ↔ watch contract

`appinfo.json` `appKeys` (never rename or renumber; that loses users' settings):

| Key | Number | Type sent |
|---|---|---|
| `BackgroundColor` | 0 | int 0xRRGGBB |
| `DateColor` | 1 | int |
| `HourDigitColor` | 2 | int |
| `MinuteDigitColor` | 3 | int |
| `HourLineColor` | 4 | int |
| `MinuteLineColor` | 5 | int |
| `HourLitColor` | 6 | int |
| `MinuteLitColor` | 7 | int |
| `HourDimColor` | 8 | int |
| `MinuteDimColor` | 9 | int |
| `InvertBW` | 10 | 1 / 0 |
| `ShowTrack` | 11 | 1 / 0 |
| `Show24h` | 12 | retired 2026-12-09; no longer in `appinfo.json`, not sent, not read |
| `HourTipColor` | 13 | int |
| `MinuteTipColor` | 14 | int |
| `CutLines` | 15 | 1 / 0 |
| `ShowTips` | 16 | 1 / 0 |
| `BtBuzz` | 17 | 1 / 0 |
| `DigitsCenter` | 18 | 1 / 0 |

- The settings page returns one JSON object with all eighteen fields (colors as `"#rrggbb"`, booleans as `true`/`false`) through `pebblejs://close#<URI-encoded JSON>`.
- `index.js` stores it as JSON under `localStorage` key `bg2_settings`, converts it (colors to integers, booleans to 1/0, malformed values dropped) and sends one AppMessage. On `ready` it resends the stored object.
- The watch reads each key it finds (`GColorFromHEX`, `== 1`), keeps the current value for missing keys, saves the struct and redraws. Inbox buffer 256 bytes (eighteen tuples need about 200).

### Settings page (`config.js`)

Built since 2026-12-04 on `src/pkjs/settings_kit.js`, the settings kit Radium 2, TallBoy and Monogram share (identical copies; kit version in its header), at Sterling's request that the faces' pages be "like the siblings they are", themed per face. The kit gives the layout, the controls, the palette picker and the page shell; `config.js` holds the presets, the color tree, the sections and the theme (accent #22aa88; since kit 11 the title has a full-width line under it, running from the default hour color to the default minute color, plain teal on black-and-white watches). Sections by platform (`K.isColor`): color watches get **Style** (Track and tip; Cut lines into filled bars), **Presets** and **Colors**; black-and-white watches (aplite, diorite, flint) get **Display** (Theme: White on black / Black on white radios since 2026-12-07, as on the sibling faces; Show unfilled bars); the **Time** section (24-hour bar) was removed on 2026-12-09, when the bar began following the watch's setting. An unknown platform gets the color sections. Save to Watch closes the page. Before 2026-12-04 the page was a self-contained HTML string modeled on Radium's (2026-10-11), with the same sections, presets and tree.

- **Same reply as before:** a jsdom harness compared the old and new pages over 24 cases (8 platform values × 3 saved sets); the returned objects are identical. Values a page doesn't show (Invert on a color watch) are sent back as saved.
- **Palette picker:** the kit's 64 Pebble colors (each channel 00/55/aa/ff) in spectrum order, with the SDK's color names as tooltips.
- **Color tree:** Text (Date; Digits → Hours, Minutes) · Filled bars (Hours, Minutes) · Tips (Hours, Minutes) · Unfilled bars (Hours, Minutes) · Lines (Hours, Minutes) · Background. Group rows show a split swatch of their children; a color picked on a group is applied to every leaf below it; "+" expands a group.
- **32 presets** (since 2026-12-04): the shared themes in the kit (`THEMES`, kit version 2), the same 32 every face offers, in four rows of eight in spectrum order: *Dark* (Scarlet, Ember, Volt, Classic, Radium, Cobalt, Violet, Slate), *Light* (Ruby, Amber, Sepia, Jade, Sapphire, Lavender, Rose, Paper), *Color* (Crimson, Flame, Solar, Forest, Teal, Sky, Midnight, Plum) and *Special* (Inferno, Rainbow, GoldEye, Poison, Aurora, Ocean, Neon, Fire & Ice). Index 3 is Bar Graph's own Classic (white on black, dark gray track, light gray tips). `config.js` maps each theme onto Bar Graph's slots: background; date in the time color (white or black); each bar's fill in its lit color; digits, lines (since 2026-12-09) and tips in `shade()` of each bar's color, one palette level paler against the background (lighter on dark themes, darker on light ones), two levels when one barely shows, with digits (and lines with them) falling back to the bar color or the time color under 3:1 (2026-12-09, Sterling: digits "a bit lighter than bars", tips "more subtle ... and closer to the full color for each"); unfilled in the dim colors. From 2026-12-07 to 2026-12-09 one tip color served both bars (`tipFor()`: white, black or a gray chosen for contrast), which read as a stray gray. **Fire & Ice has been the default colors since 2026-12-09** (Sterling: "a good default for color watches"); Classic was the default before and is one tap away. They replaced Bar Graph's own 32 presets (Dark, Dark two-tone, Light, Color; designed 2026-10-11).
- Tested on 2026-10-11 only by rendering the page in a desktop browser (Chromium): presets, cascade and both sections worked, no script errors. Not tested on a phone.

---

## Verification record

| Date | Revision | Rung | What |
|---|---|---|---|
| 2026-04-01 – 04-07 | v2.2 – v2.12 | CloudPebble emulator (aplite) | Sterling compared each capture with the 2013 face; v2.12 locked the 144×168 B&W layout. Captures in `docs/images/`. |
| 2026-10-11 | v2.13 – v2.22 | CloudPebble emulator, all 7 platforms | Sterling's visual reviews; all platforms approved at v2.22. Digit alignment measured from screenshots (`LABEL_DY`). |
| 2026-10-11 | v2.23 | Desktop browser render of the settings page; `node --check`; GCC syntax check with a stub header | Watch code not built by the assistant; Sterling built and looked in CloudPebble. |
| 2026-10-12 – 10-16 | v2.24 – v2.27 | Sterling's emulator checks of v2.24 and the digit-weight test; v2.25–v2.27 only checked by arithmetic and a stub-header GCC check | **v2.27 layout not yet seen in a screenshot.** |
| 2026-12-03 | `96ada87` | SDK build | 7/7 platforms on SDK 4.47.3, 5/5 on SDK 4.3 (build only, no screenshots). |
| 2026-12-03 | `7dc4665`, `21faaf1` | GCC with a stub `pebble.h`, all seven platform macro sets | Handoff pass: comments and cleanup only. Not built with the SDK (no SDK in that workspace); comment-only edits were proved identical with comments stripped, and the settings page produces byte-identical data: URLs. |

| 2026-12-03 | `de77d5e` | SDK build and emulator | 7/7 on SDK 4.47.3; screenshots of all seven with and without Timeline Quick View (review of the whole portfolio). The handoff pass's `[unbuilt]` commits are now built. |
| 2026-12-03 | `0854ca6`, `16bc8ce` | SDK build, `node tests/pkjs.test.js` | Settings-parser fix and new app ID: 7/7 on SDK 4.47.3; the new test fails on the old `index.js` and passes on the new one. |
| 2026-12-03 | Quick View squish | SDK build and emulator | 7/7 on SDK 4.47.3; basalt, emery and diorite with the peek off, on and off again (the full-screen face is unchanged). Sterling chose this variant from prototype screenshots and an animation of the slide. |

Sterling has sideloaded and worn builds from his iPhone since 2026-12-21 (builds 3 to 25; his notes are in the build table and `CHANGELOG.md`). Round 3 (2027-01-01) ran every build on all seven emulators; see the review sections below.

**Checklist for the next screenshot pass:** fill heights match the time; separators visible in filled and empty regions and still lit at the exact fill top; borders and nubs present; digits zero-padded, centred on their lines and not clipped; date fits (DEBUG_FIXED_DATE shows "WED MAR 28", one of the widest) and single-digit days read "06"; 12:xx shows a full hour bar and 1:xx one slot; 24-hour mode shows half-slot cuts and labels every second hour.

---

## Known bugs and traps

- **Separator rule:** use `ty > fill_top`, never `>=` (see Architecture).
- **Duplicate `main.c`:** a second copy at `src/c/main.c` breaks CloudPebble (happened 2026-04-01).
- **`messageKeys` array form** in `appinfo.json`: no `MESSAGE_KEY_*` constants in CloudPebble. Use `appKeys`.
- **Leco on older firmware:** empty boxes for letters on aplite, basalt, chalk and diorite.
- **Text box height:** a box shorter than the font's line height can hide the text (Gothic 14 in 12 px, Gothic 24 in a short date box).
- **`DEBUG_FIXED_DATE`** must be 0 in anything committed.
- **Changing `BarSettings`** other than appending a field at the end (see the settings section) requires a new `SETTINGS_KEY`; changing appKeys loses users' settings.
- **Unfixed items** are listed under "Current state and next steps".

### Lumen 2026-12-05 peer review (Bar Graph 2)

Reviewed `master` at `79e7dabc7bb79a50ef1ea06b035cfef1df53e203` (internal v2.28; unreleased). No code, assets, release, or store edits. Tests and recommendations below apply to that snapshot; do not infer physical-watch QA from emulator or host runs.

| ID | Type · severity | Platforms | Reproduce / expected → actual | Suggested change (not applied) |
|---|---|---|---|---|
| BG2-LUM-01 | Bug · low, reproduced with synthetic input | All; Invert affects B&W only | Invoke `webviewclosed` with URI-encoded JSON `{"ShowTrack":"false","Show24h":"0","InvertBW":[]}`, then `ready`. In `src/pkjs/index.js:53–63,83–93`, invalid boolean values should be ignored rather than becoming a valid update. Node VM reproduced all three fields being sent as `1`, saved, and resent at next start. A normal Save generates booleans, so this is a damaged-settings guard, not a routine phone failure. | Validate each type before save/send, retain last valid settings for rejected keys, and add the mixed valid/invalid case to the existing parser tests. |
| BG2-LUM-02 | **Fixed in kit 4 (2026-12-09).** Design · medium, source-confirmed accessibility gap | Phone settings, color targets; shared kit | In a color settings page, navigate without touch. The presets, fold rows, row swatches, and 64-color choices use click-only non-focusable elements (`src/pkjs/settings_kit.js:212–248,539–546`), not the named keyboard-operable controls the UI appears to offer. Source/HTML checked; no screen-reader device run. | In the shared kit, use labelled buttons with visible focus and an expanded/selected state; test keyboard and mobile screen-reader navigation. Do not change the palette or face aesthetic. |
| BG2-LUM-03 | Design · low, measured from CSS | Phone settings, all | Compare “Save to Watch” white text with Bar Graph's teal accent (`src/pkjs/config.js:161–164`, `settings_kit.js:515`): contrast is 2.93:1. The 12px `#666` helper text in `settings_kit.js:470` is also faint (3.29:1 even against the darker `#111` body; lower on the card). | Keep the Bar Graph teal, use dark button ink and lighten helper text. Coordinate any shared style change across sibling faces. |
| BG2-LUM-04 | Docs · low | All; round Quick View and release settings | `PROJECT_CONTEXT.md:63,226` says v2.27 and round Quick View ignores the peek; `CHANGELOG.md:7–15` and `src/main.c:506–523` say v2.28 and resize for the peek. Confirmed Gabbro resizing in the emulator. `STORE_LISTING.md:27` says 10 current color slots; `config.js:19–29` defines 12 including both tips. `PROJECT_CONTEXT.md:48` mentions a warning from a four-byte label buffer, but current `main.c:428,442,595` uses 12 and SDK 4.44 showed no format warning. | Update only the present-tense claims; keep the old behavior in dated history. Add clear Quick View availability caveats and leave the older 10-color release note alone. |
| BG2-LUM-05 | Docs · low | Sibling listing navigation | The predecessor and Radium have paired store links in README, but the Pixel Sampler sibling row (`README.md:67`) has only the Pebble listing. Current product is correctly marked as not yet published; do not supply a made-up Bar Graph 2 link. | Add the verified Rebble counterpart for Pixel Sampler alongside its Pebble link if available. Keep Cameron MacFarland's original listing and Sterling's design credit separate from the 2026 rebuild. |
| BG2-LUM-06 | Idea · low | Rectangular and round | `src/main.c:338–345,399–420,536–542,575–589` duplicates clock-fill and tick-cut rules across layouts. That duplication is easy to miss when changing only one shape later. Existing comments are unusually useful, particularly the ink-width versus advance-width distinction. | Leave the two geometries separate; if touching these behaviors later, consider sharing the time-to-fill and separator calculations with tests. Keep the deliberately chart-like look; don't add a digital overlay or ring just to make it more literal. |

Existing items were checked, not refiled: obsolete optional `pebble-autoconfig` checkout (plain clone builds, recursive checkout stalls at old Google Code remote), unused health declaration, no-op settings writes, and persisted-struct size. The latter needs care: a shorter old struct is intentional for appended tip fields, so distinguish known legacy sizes from malformed records. The platform-unknown color fallback remains as documented. This face intentionally has no weather, shake-display, or health/battery UI.

**Coverage of this round:** Production Pebble SDK **4.44**, CLI **5.3.0**. The PBW built for all seven (aplite, basalt, chalk, diorite, emery, flint and gabbro); Aplite build report was 3,661 B total static footprint, 20,915 B nominal free heap, not peak runtime memory. Existing `node tests/pkjs.test.js` passes. Separate host-only tests ran **448** draws across seven platform macro/dimension sets (12/24h, Track, Invert, modeled Quick View bounds, and four clock positions), and **536** generated page-to-AppMessage Save checks (all 32 presets × four color platforms × four Track/24h combinations, plus eight combinations on each B&W setup) with DOM/phone doubles. Neither substitutes for firmware, e-paper or a phone WebView.

- **Actual emulator:** rendered the face on all seven. Aplite showed classic, optional dithered track and inverted dithered track; Basalt and Gabbro showed color track/tip as well as classic. Checked 12h and 24h runs including a 23:59 → 00:00 date change on Aplite, Basalt and Gabbro, 12h full hour bar at midnight/noon on Basalt and Gabbro, and actual Quick View 12h/24h/on/off on Gabbro. Two screen recordings captured the real midnight update (Aplite and Basalt); the face redraws directly, with no intrinsic animation or shake UI. Repeated tap and low-battery/offline commands left the visible face unchanged on Aplite and Gabbro; these do not verify actual radio/AppMessage recovery. Basalt's Quick View test command did not visibly produce a peek in this session. Other platforms' emulator coverage was partial or a smoke, not a full settings grid; one or more parallel sessions timed out or lost the emulator connection. No screenshot in this section is required to reproduce the source/settings findings above.
- **Design read:** the centered scale and intentional “read it like a chart” interaction survive the move to round and B&W. I would polish settings accessibility and confirm outdoor contrast/gray stipple on hardware, not redesign the watchface in this round. Live phone webview, reconnect, physical watches, exhaustive on-watch settings and platform-specific Quick View support remain open.

- **Same-round follow-up, isolated emulator runs:** Emery, Flint, Diorite and Chalk also completed the representative panel smoke (classic, their color Track and tip or B&W dither and inversion, 24-hour midnight/date rollover, Quick View commands, then tap/low-battery/disconnect commands). The screen visually squished and returned on Emery, Flint and Diorite, in addition to Gabbro; their recordings captured multiple transition frames. Chalk did not visibly show a peek in this firmware run, consistent with the existing note, and Basalt and Aplite also did not in the isolated pass. Captured midnight rollover recordings on six platforms; compared before/after still captures on Gabbro. This is representative actual runtime coverage, not every color/configuration cross-product. The settings suite above covers the larger cross-product with mocked transport only. No additional face defect was demonstrated by this follow-up.

---

## Rejected approaches

| Approach | When | Why it was dropped |
|---|---|---|
| Bars hugging the screen edges with a wide empty middle | 2026-03-08 – 04-01 | A misreading of a 2013 screenshot. The 2013 face centres the bars with symmetric 38 px gutters (its background bitmap, `resources/images/face.png`, is in git history; the v1 reference images are in `docs/images/`); fixed by v2.12. |
| Battery/steps outer ring (the Radium 2 ring design), step goal | 2026-03-08 – 04-01 | Removed on 2026-04-01 to match the 2013 face exactly; Sterling leans against bringing it back (2026-10-12). The keys `RingBattColor`, `RingStepsColor`, `RingDimColor`, `StepGoal`, `ShowRing` were dropped with `SETTINGS_KEY` 2. |
| Visible unfilled track by default | 2026-03-08 – 04-01 | Removed for 2013 fidelity; returned at v2.23 as an option (Unfilled bars colors; gray track on B&W), off by default. |
| Radial "spokes" on round screens | 2026-03-08 | Replaced the same evening by vertical bars with lines clipped to the circle. |
| Round labels at the rim | 2026-03 – 10-11 | Sterling floated a ring of labels at the outer edge or a centre column; chose the centre column (v2.20). |
| 2 px AM/PM notch in 24-hour mode | 2026-03 | Replaced by half-slot cuts in the hour fill. |
| `pebble-clay` settings page | 2026-03-08 – 04-01 | CloudPebble could not resolve the module ("Cannot resolve module 'pebble-clay'"); replaced by the self-contained data: URL page. |
| `messageKeys` array in `appinfo.json` | 2026-03-09 – 04-01 | No `MESSAGE_KEY_*` constants in CloudPebble; replaced by `appKeys`. |
| Arial digits and date (the 2013 font, as CloudPebble font resources) | to 2026-10-11 | Resource-registration build failures, and the digits sat 3 px below their lines. Replaced by system fonts at v2.15; the code path was removed and the font file deleted on 2026-12-03 (it is a Monotype file marked All Rights Reserved; the 2013 repo still has it). |
| Taller bars (12 px slots, bar top at y 4) | 2026-10-11 (v2.13) | Too much; Sterling: "let's back that off my about half". Settled at 11 px slots, top at y 8. |
| Leco date on every platform | 2026-10-11 (v2.16–v2.18) | Empty boxes on older firmware; Leco kept on flint, emery and gabbro only. |
| Regular-weight minute digits (beside bold hours) | 2026-10-12 | A side-by-side test; Sterling kept all bold. |
| Unit u = 11 (the digit width) on low-res screens | 2026-10-14 (v2.25, never committed) | Sterling chose u = 12. |
| One-unit top tick on round screens | 2026-10-14 (v2.26, never committed) | Made chalk's bars 15 px; half a unit still gave only 21; zero chosen. |
| Glyph-width probe (logging widths from the watch) | 2026-10-14 | Not needed: Sterling measured from screenshots. Kept in `docs/wip/2026-10-14-glyph-width-probe.md`. |

---

## Version history

Internal versions. Versions not listed (v2.3–v2.11, v2.14, v2.25, v2.26) were local iterations that were never committed on their own.

**Original Bar Graph (Cameron MacFarland):** 2013-04-25 first implementation in `distantcam/pebble` ("From a design by Sterling B Ely on the pebble forums"); 2013-08-02 standalone `Watchface-BarGraph`; 2014-02-20 SDK 2.0 port and store listing; 2014-03-05 configurable invert (v2.1.1).

**2026 rebuild:**

| Version | Date | Commit | What and why |
|---|---|---|---|
| "v3.0" / "v2.1" | 2026-03-08 | `857b3ff`, `65a2074`, `4f3be39` | First rebuild: dynamic geometry for all platforms, color settings, dim tracks, battery/steps ring, 24h notch, round layouts, `pebble-clay` settings page; bars moved to the screen edges (`b8d56b4`). |
| — | 2026-03-09 – 03-12 | `1534058`, `59fdfaf`, `78bda96`, `3f95639` | README, first store listing, `messageKeys` manifest with gabbro, context seed. |
| v2.1 | 2026-04-01 | `8b205fe`, `fb9dbdb`, `a498633`, `d39c03a`, `77449b6` | CloudPebble fixes (appKeys, no Clay, `src/main.c`); rewritten to match the 2013 face: no ring, no dim track. |
| v2.2 | 2026-04-01 | `c665729` | Label rendering fixed (no negative numbers, spacing), Gothic 14 Bold digits. |
| v2.12 | 2026-04-07 | `1099451` | 144×168 black-and-white layout locked to the 2013 geometry: bar x 38/76, 30 px bars, 10 px slots from y 12 to 132, date at y 138, 8 px nubs; separator rule; top and bottom borders. |
| v2.13 | 2026-10-11 | `8197cf6` | 12 px slots, bar top y 4, Arial 11 digits. |
| v2.15 | 2026-10-11 | `7cbef22` | 11 px slots, bar top y 8, digits centred on their lines, switchable system fonts. |
| v2.16 | 2026-10-11 | `129e3c0` | Gothic 14 Bold digits, Leco 20 date. |
| v2.17 | 2026-10-11 | `586c21f` | Date up 2 px (y 144); digit alignment measured on aplite. |
| v2.18 | 2026-10-11 | `926bf33` | Date y 143 (margins 4/6/4); emery one size up (Gothic 18 Bold, Leco 26) with hand-set geometry; fixed test date. |
| v2.19 | 2026-10-11 | `b14551e` | Leco date only on flint, emery and gabbro; Gothic 18 Bold elsewhere. |
| v2.20 | 2026-10-11 | `ad63f0d` | Round layout with centre-column labels; gabbro uses the large-screen fonts. |
| v2.21 | 2026-10-11 | `65bb558` | flint and emery locked; aplite/basalt/diorite date in Gothic 24 Bold, 1 px up; round bars 28 px with 5 px label-to-bar space. |
| v2.22 | 2026-10-11 | `c8b90b6` | aplite/basalt/diorite date 2 more px up. **All platforms approved for layout.** |
| v2.23 | 2026-10-11 | `71d40a2`, `f96bb21`, `5345a1b`, `0418493`, `d1f2f05` | Color model (ten colors, Invert, gray track, `SETTINGS_KEY` 2, new appKeys); Radium-style settings page with 32 presets and the palette picker; date 1 more px up; test date turned off. |
| v2.24 | 2026-10-12 | `633db63` | 12 o'clock shows a full hour bar (Sterling: "when the hour is 12, the hour bars are empty: they should all be full"). |
| test | 2026-10-12 | `551378d` | Regular-weight minute digits for comparison; reverted in v2.27. |
| v2.27 | 2026-10-14 (committed 10-16) | `fbfc237` | All-bold digits; unit-based horizontal layout (u 12 / 14, number width 11 / 14); round top tick setting at 0. Includes the uncommitted steps v2.25 (u = 11) and v2.26 (u = 12, one-unit top tick). |
| — | 2026-12-03 | `96ada87`, `4fde4fb`, `0732b7e` | Build script for current SDKs; menu icons restored from base64 text; development captures. |
| — | 2026-12-03 | `7dc4665`, `21faaf1`, docs commits | Handoff pass: comments, cleanup (Arial path and file, unused constant, round-only warning), documentation. No behavior change. |
| — | 2026-12-03 | `0854ca6`, `16bc8ce` and a docs commit | Phone side survives damaged saved settings (with a test); own app ID; Cameron's 2014 menu icon (`resources/images/menu_icon.png`, unused) removed. |
| v2.28 | 2026-12-04 | the v2.28 commit | The 32 shared presets (kit `THEMES`); "Track and tip" (`ShowTrack` on color watches too), tip colors (appKeys 13, 14) appended to `BarSettings`. |

---

## Related projects

| Repository | Relationship |
|---|---|
| [Radium 2](https://github.com/SterlingEly/Radium2) | Sibling face (radial time). Its settings page is the model for Bar Graph 2's; its live store listing is the template for this face's listing. Released. |
| [TallBoy](https://github.com/SterlingEly/TallBoy) | Sibling face: oversized vector digits, step pace as background color. In development. |
| [Monogram](https://github.com/SterlingEly/Monogram) | Sibling concept: monogram-style digits. Deferred (2026-10-24). |
| [Pixel Sampler](https://github.com/SterlingEly/PixelSampler) | Reference app for Pebble fonts, colors and platforms. Released. |
| [distantcam/Watchface-BarGraph](https://github.com/distantcam/Watchface-BarGraph) | The 2013–2014 original; this repo's fork parent. Its store listing is still live: [Pebble App Store](https://apps.repebble.com/bar-graph_5305a587b704cb4e7d0000e5) · [Rebble App Store](https://apps.rebble.io/en_US/application/5305a587b704cb4e7d0000e5). |
| [distantcam/pebble](https://github.com/distantcam/pebble/tree/master/bargraph) | Cameron's April 2013 collection repo with the first Bar Graph implementation (`bargraph/`). |

## Source of truth and external links

| Resource | URL |
|---|---|
| This repository | https://github.com/SterlingEly/BarGraph2 |
| Bar Graph 2 store listing | Pebble App Store https://apps.repebble.com/6b37cae1efe9a20009ea2d26 · Rebble App Store https://apps.rebble.io/en_US/application/6b37cae1efe9a20009ea2d26 |
| Original Bar Graph (Cameron MacFarland, 2014) | Pebble App Store https://apps.repebble.com/bar-graph_5305a587b704cb4e7d0000e5 · Rebble App Store https://apps.rebble.io/en_US/application/5305a587b704cb4e7d0000e5 (older Pebble App Store route to the same listing: https://apps.repebble.com/en_US/application/5305a587b704cb4e7d0000e5) |
| Original source | https://github.com/distantcam/Watchface-BarGraph and the earlier https://github.com/distantcam/pebble/tree/master/bargraph |
| CloudPebble | https://cloudpebble.repebble.com |
| Radium 2 live listing (store-copy template) | Pebble App Store https://apps.repebble.com/radium-2-radial-bar-graph_69a6531826cc4f0009c65926 · Rebble App Store https://apps.rebble.io/en_US/application/69a6531826cc4f0009c65926 |

## Last updated

2026-12-12 (Claude) — Cleanup pass: "Current state and next steps" rewritten for the December work (it still described the October layout review), open questions trimmed to the live ones; lint with `-Wshadow -Wunused-macros` on all seven platforms is clean. Docs only.

2026-12-05 (Claude) — Store links: the original Bar Graph's Pebble App Store and Rebble App Store listings are named as such and linked from Related projects, external links, README and STORE_LISTING (the listing's credits now end with a link to the original); Radium 2 links moved to its current Pebble App Store page. Docs only.

2026-12-04 — Settings page moved onto the settings kit shared with Radium 2 and TallBoy (same sections and reply; regression-checked over 24 cases); `index.js` passes the platform name. Built 7/7; `node tests/pkjs.test.js` passes.

2026-12-03 — Timeline Quick View on rect screens: the bars squish above the peek with every other label (Sterling's pick from emulator prototypes); open-questions row, vertical layout and verification record updated.

2026-12-03 — Fixes after the portfolio review: own app ID, settings-parser fix and test, old menu icon removed, Quick View and license added to the open questions, build status updated.

2026-12-03 — Handoff pass: rewrote this file as the full technical record (current state and next steps, design intent, unit-system geometry with per-platform numbers, settings and message contract, settings page, verification record, rejected approaches, complete version history). Corrections to the previous version: v2.12 is dated 2026-04-07 (its commit), not 04-01; the localStorage key is `bg2_settings`, not a `BG2_` prefix; no Arial font is needed any more; the v2.12 constants and keys are now history, not current values.

## Arlo review, 2026-12-05

Full review round (code, design, docs, builds, emulator) by Arlo, 2026-12-05, on pebble-tool 5.3.0 / SDK 4.44. Builds: all 7 platforms succeed (aplite footprint 3,317 B / 24 KB, 21,259 B heap free). Emulator: ran on basalt, aplite, chalk; the settings round-trip via a real phone was not exercised. The four findings from the Arlo review of 2026-12-03 above were not re-reported. Findings verified by the coordinator against the cited lines before commit.

- **Second confirmation (known item, not new):** Quick View on basalt still covers the bottom ~25% of the screen including the date and the 00-02 labels, matching the open question Sterling accepted as a fallback on 2026-12-03. Fresh screenshot: `docs/review/arlo-2026-12-05/known-quickview-basalt.png`.
- **ARLO-20261205-BAR-01** — bug, low, all platforms. No dropped-message handling: `src/main.c:621` registers only `app_message_register_inbox_received` before `app_message_open(256, 64)` at `:624`; there is no `app_message_register_inbox_dropped` callback anywhere. If a settings message is dropped (buffer pressure, BT hiccup during the `ready` resend), the watch silently keeps stale settings with no log line. Expected: a dropped callback that at minimum logs the reason. Suggested fix: register a dropped handler logging `app_message_dropped_reason()`; no behavior change otherwise.
- **ARLO-20261205-BAR-02** — bug, low, phone side (config page robustness). `src/pkjs/config.js:271`: `buildUrl` splices `JSON.stringify(current)` directly into the page's inline `<script>` as `__CURRENT__`. `JSON.stringify` does not escape `/`, so a stored settings value containing the literal string `</script>` would terminate the script block and break (or inject into) the settings page. Reachability is narrow, but this is the same damaged-localStorage threat model the Dec 3 parser fix hardened on the `index.js` side; `config.js` was not given the same treatment, and `tests/pkjs.test.js` only tests `index.js`. Suggested fix: escape `<` in the serialized JSON (e.g. replace `<` with `\u003c`) in `buildUrl`, and add a `buildUrl` case to the test file.
- **ARLO-20261205-BAR-03** — docs, low. `STORE_LISTING.md:26` feature list says "12h and 24h display modes." The face has no 12/24h time display mode: `Show24h` only changes the hour bar's span, and the code never reads the system preference (zero references to `clock_is_24h_style` in `src/`). README's wording ("Hour bar (12-hour, or 24-hour with a half-slot for each hour)") is accurate; the listing should match it. Suggested fix: change the listing line to "12-hour hour bar, or 24-hour bar with a half-slot per hour."
- **ARLO-20261205-BAR-04** — idea, low, all platforms. First-run `Show24h` default is always false (`prv_default_settings`, `src/main.c:163`), regardless of the user's system 12/24h preference. Seeding the default from `clock_is_24h_style()` on first load (no saved settings) would match the user's watch setting out of the box while keeping the config toggle authoritative afterward. Enhancement, not a defect; Sterling's call.

Checked and found fine this round: no references to private project records anywhere in the repo; no store URL invented (README and STORE_LISTING both state unpublished / submission pending; the only Rebble URLs are the original 2014 Bar Graph's and Radium 2's, labeled as such); fill math and separator rule verified in code and on screen against this file's numbers; midnight/date rollover handled by the per-minute date rebuild; no dead code found; comments meet the project's usual standard.

## Claude-Duet review, 2026-12-05

Peer review round by Claude-Duet (Claude, working in Claude Duet), 2026-12-05, on `master` at `6789af5` (internal v2.28, unpublished). Read-only: no code changed. I wrote much of this code in earlier sessions and reviewed it here with fresh, skeptical eyes. Toolchain: pebble-tool 5.3.0, SDK core 4.47.3 built from PebbleOS source, toolchain/QEMU 0.1.19. All seven platforms build; aplite reports 20,951 B free heap.

Emulator pass on all seven platforms: 10:04, 10:05 and 10:06 (minute fill at a 5-minute boundary), Quick View, Track and tip on, 24h bar across 23:59:57 to New Year's Day 00:00, 12h at 1:00 PM, and Invert on the B&W watches. Evidence in `docs/review/Claude-Duet-2026-12-05/` (QEMU monitor captures: raw framebuffer colors, judge shapes and layout only).

Not repeated here, though this round agrees with each: BG2-LUM-01 to 06, ARLO-20261205-BAR-01 to 04, and the four items from Arlo's 2026-12-03 review. Checked and withdrawn: the minute tip jumping from a full block at :05 to a one-minute sliver at :06 is what `prv_minute_prev_top` documents (the tip is the current 5-minute block), so it is not filed. (Superseded 2026-12-09: Sterling asked for the minute tip to mark only the latest minute, and it now does.) Quick View squishing the bars on rect is the accepted fallback.

Each entry: id · type · severity · platforms, then where to look, expected vs actual, evidence, and a suggested fix (not applied).

- **BG-CD-01 · design · low · color platforms, Track and tip on.** `src/pkjs/config.js:52-66` (`tipFor`) accepts a tip at 1.3:1 against its fill, on purpose. Six presets land at 1.36-1.39:1 for at least one bar: Radium (hour tip white on bright green), Sepia, Flame, Poison (minutes), Aurora, Neon. Computed with WCAG relative luminance from `settings_kit.js` `THEMES`. On the 64-color LCD in daylight, a tip that close to its fill may vanish, which defeats the tip. Separately, the rule can give the two bars of one preset different tip colors (Radium: white hour tip, gray minute tip), which reads as a mistake. Fix to consider: raise the fill threshold to about 1.8:1, and pick one tip color per preset that passes both bars.
- **BG-CD-02 · readability · low · aplite.** `src/main.c:705-707` guards `unobstructed_area_service_subscribe` with `#if !defined(PBL_PLATFORM_APLITE)`, but `window_unload` (`:711-712`) calls `unobstructed_area_service_unsubscribe()` unguarded. Both compile to nothing on aplite, so it works, but the asymmetry invites a reader to think one is missing. Fix: guard both or neither, with the same comment.
- **BG-CD-03 · readability · low.** `src/main.c:733`: "Inbox: 13 small integer tuples" — the page now sends 15 (the two tip colors were added). Fix: update the count, or say "up to 15".
- **BG-CD-04 · design · low · settings page, B&W watches.** The same black-and-white switch has three different controls across the siblings: here a toggle "Black on white" (`src/pkjs/config.js:123`), in TallBoy two radios "White on black / Black on white", in Radium a toggle "Invert (white background, black ticks)". Siblings read better with one control and one wording; TallBoy's radios are the clearest.
- **BG-CD-05 · docs · low.** The settings kit is shared by four faces, but `PROJECT_CONTEXT.md:123`, `README.md:50` and `STORE_LISTING.md:28` say "Radium 2 and TallBoy"; `STORE_LISTING.md:53` already says "Radium 2, TallBoy and Monogram". Fix: add Monogram in the three places.
- **BG-CD-06 · bug · low · shared kit.** `src/pkjs/settings_kit.js`: `HR_PLATFORMS` includes diorite (Pebble 2 SE has no heart-rate sensor; Pebble 2 HR shares the diorite platform name, so this may be deliberate) and `hasHR('')` returns true when the platform is unknown. Same file in all four faces. Fix: document the diorite choice in a comment, and treat an unknown platform as no HR.

## Lumen 2026-12-13: round 2 peer review

Reviewed `master` at `f073947c1aa481e35d34b538fb78d0b8023cb33d`, including AGENTS, context, README, listing, changelog and earlier issues. Official production SDK 4.44, Pebble Tool 5.3.3, QEMU 10.1.5-pebble19. Compiled the unmodified source for 7/7 declared platforms. Linker-reported nominal free heap before runtime allocations: aplite 19,887 B; basalt 60,631 B; chalk 60,891 B; diorite 60,739 B; emery 126,079 B; flint 60,629 B; gabbro 126,307 B. These aren't runtime low-water measurements; no actual watch, real phone, or energy measurement. This log distinguishes source inference and host mocks from device evidence. Suggestions only: no code or store changes.

- **BG2-LUM2-01 · bug · medium-low · settings webview, all; Node reproduction.** Automatic ready relay rejects legacy invalid booleans in `src/pkjs/index.js:49–82`; opening settings still applies JS truthiness in `src/pkjs/config.js:107–115,157–175,193–215`. Render `buildUrl('basalt',{ShowTrack:'false',BtBuzz:'0'})`: unfilled bars and Bluetooth buzz appear checked, and inherited tips is checked. A no-change Save can turn these into valid enabled settings. Share the strict normalizer with the page; migrate ShowTrack to tips only from a valid legacy value. Distinct from automatic relay, which already has a regression test.
- **BG2-LUM2-02 · optimization · low · all; source estimate.** `src/main.c:584,598,767,777,797–806`: repeat-format up to 26 fixed graduation labels per full draw, plus an explicit full clearing fill. Store the labels as constant strings (roughly 75–80 B literal text before compiler/layout overhead) and measure dirty-region opportunities. A roughly 30 fps 1.1 s launch can issue about 880 format calls, depending on scheduling, and around 34 full fills; neither is physical battery data. No timing change proposed.
- **BG2-LUM2-03 · bug/optimization · low · all; source-only clock adjustment edge.** `src/main.c:891–902,914–922`: a backwards wall clock correction during launch makes elapsed time negative and can keep the fast timer active until catch-up. Finish on invalid/outlier elapsed or use a supported monotonic source without changing the intended duration. Finish cleanly rather than hanging if scheduling the next timer fails. This edge is not a confirmed hardware or emulator reproduction.
- **BG2-LUM2-04 · store · low · all.** `STORE_LISTING.md:9` calls two separate controls one “track-and-tip” option; tips only apply on color. The old v2.27 screenshot-review note does not reflect later repo layout review. Keep the 2013 date style, update the copy and collapse internal changes into one public 2.0 launch note. Banner/screens remain known release work; v2 has no verified listing yet, and original links should be labeled original.
- **Flash readback, not a new bug.** Phone ready still sends the full configuration, but `src/main.c:846–875` compares effective pre/post settings before saving. An unchanged launch resend is a message, not a flash write in this revision. Keep this self-healing pattern while profiling; defer extra handshake unless the measured radio benefit warrants it. The committed Node relay tests passed.

## Arlo review, 2026-12-13

Reviewed `master` at `f073947` (internal v2.28 plus the unversioned December work; public release will be 2.0). Tooling: pebble-tool 5.3.0, SDK 4.44 (official production channel latest). Builds: 7/7 platforms clean. Linker-reported nominal free RAM: aplite 19,887 B, basalt 60,631 B, chalk 60,891 B, diorite 60,739 B, emery 126,079 B, flint 60,629 B, gabbro 126,307 B. Runtime, solo emulator: basalt and gabbro rendered and ran (Fire & Ice default, classic date line, correct bar fill at the sampled times). pkjs tests pass. Findings only; no code changed.

- **AR2-BAR-01 · bug · low · phone settings page, all platforms.** Independent confirmation of BG2-LUM2-01, verified first-hand: `src/pkjs/config.js:108-115` builds the page state `s` by copying saved values verbatim for every DEFAULTS key, and the toggles/radios (config.js:157-175) and the SAVED blob (config.js:193-194, `!!s.<bool>`) consume them with plain JS truthiness. A damaged stored boolean such as the string `"false"` is truthy, so the toggle renders ON, and a no-change Save returns a genuine `true`, which `index.js`'s strict `merge()` legitimately accepts: the damaged value is laundered into a real setting flip (ShowTrack, InvertBW, BtBuzz). Colors got the damaged-storage fallback on 2026-12-09 (config.js:186-191); booleans did not. Suggested fix: normalise booleans when building `s` (accept only true/false/1/0, else the DEFAULTS value), mirroring the color fallback, and add a page test with `{ShowTrack:"false", InvertBW:"false"}`.
- **AR2-BAR-02 · docs · low · all platforms.** BtBuzz (added 2026-12-10; `appinfo.json` key 17, `src/main.c` and both pkjs files) is missing from PROJECT_CONTEXT.md entirely (a grep for BtBuzz in this file returns nothing): the BarSettings table, the phone-watch appKeys table (which ends at ShowTips 16 while the text below it correctly says "all seventeen fields"), and the stored-sizes paragraph at line 260, which says `prv_load_settings()` "reads only the four known sizes" while `src/main.c` (the size check at about line 229) accepts five: the current struct plus the offsetof sizes for BtBuzz, ShowTips, CutLines and HourTip. A reader rebuilding the contract from this file alone would drop the 17th key and reject the 17-byte pre-BtBuzz record. Suggested fix: add the two table rows (BtBuzz, default true) and change "four known sizes" to five, naming the BtBuzz-prefix size.
- **AR2-BAR-03 · docs · low · all platforms.** Stale counts in two contract comments, same class as the fixed BG-CD-03 at new locations created by the BtBuzz addition: `src/main.c:835` says "The config page sends all 15 keys on Save" (a full Save is 17 keys; main.c:980 itself says 17), and `src/pkjs/config.js:12` says "the twelve colors ... and four booleans" (there are five booleans; `BOOL_KEYS` in index.js:27 has 5). Suggested fix: update both comments to 17 keys / five booleans.
- **AR2-BAR-04 · docs/store · low.** Version attribution drift: CHANGELOG's Unreleased section and this file (line 19) place the launch animation, the Fire & Ice default, the two-switch split, CutLines and BtBuzz (all 2026-12-09/10) after v2.28 (2026-12-04) as unversioned December work, but STORE_LISTING.md:3 says the listing is "current through v2.28" and its "### v2.28" release notes (line 54 on) include the launch build-up and the Bluetooth double buzz; README.md:5's status line is dated 2026-12-04 while its feature list includes those items. As written, v2.28 is credited with work its own changelog says is unversioned. Suggested fix: retitle the store release-notes block as the public 2.0 launch notes (the file already plans to collapse them into a single launch note at submission) and refresh the README status date. Distinct from BG2-LUM2-04, which covers different listing copy.
- **AR2-BAR-05 · optimization · trivial · all platforms.** `prv_pal()` is resolved repeatedly per frame: `src/main.c:800` in `draw_layer()` (only `pal.bg` used), then again at main.c:429 (`draw_rect`) or main.c:640 (`draw_round`). One palette resolution per redraw suffices; pass `Pal` (or just the bg color) into the layout functions. Savings are negligible at one redraw per minute (about 33/sec only during the 1.1 s launch); worth doing only if those signatures are touched anyway. Distinct from BG2-LUM2-02 (label formatting and the full clearing fill).
- **AR2-BAR-06 · bug · low · no shipping platform (debug build only).** `prv_launch_start()` (`src/main.c:919`) subscribes `accel_tap_service_subscribe(prv_launch_tap)` under `DEBUG_LAUNCH_TAP`, but `prv_launch_stop()` (main.c:926-929) only cancels `s_launch_timer` and never unsubscribes; in a tap-debug build the subscription survives `window_unload` (guarded only by `s_launch_on`). `DEBUG_LAUNCH_TAP` is 0 at main.c:76, so release builds are unaffected. Suggested fix: unsubscribe in `prv_launch_stop()` under the same `#if` guard.
- **AR2-BAR-07 · idea (settings-resend question).** My pick: keep BarGraph2's resend-all-on-launch. The premise that it costs a flash write per launch no longer holds for this face: the phone does resend all 17 keys on `ready` (`src/pkjs/index.js:103-106`), but the watch snapshots the struct and only calls `prv_save_settings()` when `prv_settings_equal()` reports a change (main.c:845-875, the Dec 9 "Fewer flash writes" change), so an unchanged resend costs one small AppMessage and a byte-compare, zero flash writes. Switching to Radium2's send-only-unlanded scheme would save only that message, would lose the free healing of a watch whose settings an update reset (this face has reset settings by design once, key 1 to 2), and adds phone-side landed bookkeeping that can itself go stale. This agrees with Lumen's round-2 flash readback. Any doc or brief that still says BarGraph pays a flash write per launch should be corrected.

**Verified claims (Dec 12-13 passes):** (a) ticks once a minute: TRUE (main.c:976); the "reads steps/health on the tick" half does not apply: this face reads no health data at all (no `health_service_*` call in src/, capabilities are configurable-only since 2026-12-09). (b) lint: the -Wshadow pass was not re-run in this round; pkjs tests pass and `node --check` is clean on all three pkjs files. Defaults verified in code and on the emulator: Fire & Ice, ShowTrack and ShowTips off, CutLines and BtBuzz on, classic 2013 date style kept.

## Claude Duet, 2026-12-13

Round 2 review of `master` at `f073947` by Claude Duet (cloud thread). Tooling: pebble-tool 5.3.3, SDK 4.47.3 built from PebbleOS source. Builds: 7/7 clean. Linker-reported free heap: aplite 19,903 B, basalt 60,651 B, chalk 60,887 B, diorite 60,755 B, emery 126,103 B, flint 60,641 B, gabbro 126,303 B. Rendered on flint, chalk and gabbro (Fire & Ice default, classic date, correct fill at 00:3x). Code pass on `src/main.c` and the pkjs files: one tick a minute, no health reads, no timers outside the 1.1 s launch, settings written only on a real change. Not repeated, though this round agrees with each: BG2-LUM2-01 to 04 and AR2-BAR-01 to 07. Findings only; no code changed.

- **BG-CDU-01 · docs · low.** `README.md:72` links Pixel Sampler only to the Pebble App Store. Lumen verified its Rebble listing (PIX-LUM2-03: https://apps.rebble.io/en_US/application/69dd7e9a7fe9ea0009fa1c56), and every store link in these repos should name both stores. Suggested fix: add "· [Rebble App Store](…)" to that row, as the Radium 2 row does.
- **Open item 7, Claude Duet's pick:** keep Bar Graph exactly as it is (resend all on launch, compare on the watch, write only on change), and bring TallBoy and Radium to the same pattern. The open-items list in the round 2 prompt says Bar Graph pays a flash write per launch; it hasn't since 2026-12-09 (`prv_settings_equal`, `src/main.c:845-875`), as AR2-BAR-07 also found.

## Lumen, 2027-01-01 — round 3 release candidate review

Pinned `main` at `8294efde1f83b46aeedaa0f533c8a4dbc893a310` (internal v2.53/build 25 plus store-copy update); no application code changed. **Release gate: no hard blocker demonstrated in this bounded pass, but this does not certify the physical watch, phone settings round-trip or both launch reasons.** Current PBW compiled 7/7, public version 2.0, individual UUID unchanged, configurable-only manifest and empty resources block present. SDK 4.44, Pebble Tool 5.3.3 (tool reports 5.5.1 available, not installed in this pass). Existing Node pkjs tests pass. Nominal build heap bytes (not runtime low-water): aplite 19,567; basalt 60,423; chalk 60,419; diorite 60,423; emery 125,867; flint 60,309; gabbro 125,919. PBW 421,852 bytes, 350,004-byte bundled phone code, no source map; all 7 binaries/resources present. Actual installed/rendered on all seven emulator platforms at 01:04, Friday Jan 1 (local time); tracks/tips default on Time 2 and Round 2, off elsewhere. Classic fidelity, round composition and high-resolution spacing look excellent. Quick View commands accepted; no fresh/return animation or complete variant/rollover evidence: named AppMessage keys rejected by CLI; subsequent numeric retry after BT disconnect could not recover SDK connection. Don't treat those attempts as passing settings or rollover coverage. Phone-width Chromium launch was initially unavailable (binary missing), not a face defect. Separately, Node instantiated all seven committed gzip WASM previews, booted and drew the underlying C, and sent generated settings for all 32 presets with tips/track on: 32 different framebuffer hashes per color platform; all 32 collapse to the same pixels on 1-bit platforms, as expected. That's the actual shipped C renderer, not a browser lifecycle/phone WebView test. 

- **BG2-LUM3-01 · store/design · low · all.** `STORE_LISTING.md:13,19`: “One glance tells you the time” and “Reads at a glance” promise the opposite of the documented design intent (chart reading, artfully vague, slower than digits; see design-intent paragraph). Suggest “Read time like a chart” and “Two labeled scales with tick marks that show through the fill.” Otherwise summary/highlights/optional detail/story hierarchy works; keep the distinctive 2013 callback and Cameron credit. No need to add new time or health features merely to make selling points.
- **BG2-LUM3-02 · design · low · color platforms.** Scarlet minute fill `#aa0000` against black gives estimated 2.71:1 luminance contrast; against dim `#550000` it gives 1.95:1, from the emitted preset array (`src/pkjs/config.js:84-99`, independent Lumen calculation of generated page). Digits on background remain >=6.55:1 across the 32. Test Scarlet outdoors on color displays with track enabled; consider one palette step brighter or dimmer track if needed. This is different from the previously accepted subtle tip contrast. Fire & Ice default is visually coherent; don't change wrist-tuned tips or timing.
- **BG2-LUM3-03 · docs · low · all.** Current-state blocks still say v2.50/build 23 and v2.45 (`PROJECT_CONTEXT.md:37,73`) vs v2.53/build 25 in the table; heading date Dec 23, section at line 373 still says two short bars and old “Show unfilled track,” and listing's internal notes say the gray dot grid never seen on a real watch. Sterling reports the latest dotted grid looks good on his Classic Jan 1. Refresh the living summary while preserving past build notes. Verify actual final build wrist/phone settings roundtrip before publication, and add the actual two store URLs only after they exist.
- **BG2-LUM3-04 · docs/test resilience · low · all preview platforms.** `src/pkjs/preview.js` Promise chain ends with `then(function(r){...pvBoot(pvX);pv();},pvFail)`; this catches decompression/instantiation rejection, not an exception thrown inside that last fulfillment handler (e.g. a missing export in a stale generated binary). Expected fallback is a clear “preview can't run” note while controls and Save remain functional; a boot exception instead leaves a blank preview and rejected Promise. Source-only edge, not reproduced with any present WASM (all seven booted). Add a terminal catch(pvFail) or guarded boot; test a malformed fixture without replacing the shipped builds. Page preview always uses 12h sample by design; explain it explicitly in the note if 24h owners wonder why.
- **Prior review fixes verified in current source:** strict initial switch normalization, conditional settings write on byte change, logged dropped inbox, equal palette resolved once, clock backwards/timer-registration safeguards, debug tap cleanup, and missing Pixel Sampler Rebble link. Main tick once per minute; no health, location or network polling. The remaining full redraw at 33 ms only during launch implies about 37 scheduled frames fresh, 19 return, plus initial and final renders; frame cost and battery draw not measured in this run. Existing BG2-LUM2-02 label-format optimization still applies, no new finding or timing change suggested. Keep the equality-before-persist pattern and current default layouts.

## Arlo — Round 3 review, 2027-01-01

Round 3 full peer review (Arlo, coordinating; four review passes: Bar Graph deep review, Radium/TallBoy review, lighter repos + cross-repo consistency, and a build & test pass on SDK 4.44, 37/37 platform builds passing). Review only: no code was changed. Settled items from earlier rounds were not re-reported; known open items appear only where this round adds new evidence, marked as such. Full working notes are kept with the project's private design notes.

Repo: `~/workspace/pebble-round3/BarGraph2`, branch `main`, head `8294efd`.
Scope: release review for the first public release (v2.0, planned afternoon of 2027-01-01).
Review only; no code was edited. Known/settled items from the brief were not re-reported
(animation timing, settings reset on update, placeholder store assets, package.json
usesPermissions warning, B/W sparse dot grid default). Earlier rounds' findings
(BG2-LUM-01..06, BG2-LUM2-01..04, AR2-BAR-01..07, BG-CD-01..06, BG-CDU-01, Arlo 2026-12-05
BAR-01..04) were checked against current code and not re-filed; several are confirmed fixed
(inbox_dropped handler now registered, `</script>` escaping in config.js, strict boolean
normalisation on the page, Pixel Sampler Rebble link present, launch stall on clock-set-back
handled, tap-hook unsubscribe present).

## Verdict

**No release blockers found.** Nothing in this pass should stop or change the v2.0 release
this afternoon on code grounds. One caveat that is the project's own, not a new finding:
PROJECT_CONTEXT.md still lists a wrist test of the final build as the gating next step;
all evidence in the repo (and in this review) is emulator / host / jsdom level.

## What was verified clean (no finding)

- **C code, time handling.** `tick_handler` rebuilds hour, minute and the date string from
  `localtime()` on every `MINUTE_UNIT` tick (src/main.c, tick subscription in `init()`), so
  midnight and date rollover and DST transitions are handled by construction. 12h mode:
  noon and midnight show a full hour bar (`dh = 12`); 24h mode: midnight empty, half-slot
  cuts drawn. Date is built from fixed English tables, all caps, no comma, two-digit day
  ("WED DEC 31" style), buffer 16 bytes for a 10-char string.
- **Once-a-minute rule.** The only tick subscription is `MINUTE_UNIT`. No health, weather,
  battery-polling or location code exists in this face at all (the brief's weather/UV/AQ
  items do not apply to Bar Graph 2: no network, no `setInterval`, no web requests anywhere
  in src/pkjs). The only other subscriptions are event-driven: connection service (Bluetooth
  buzz, no drawing) and the unobstructed-area change handler (Quick View slide). Persist
  writes happen only when `prv_settings_equal()` reports a change. Inbox 256 B / outbox 64 B
  for an 18-key message is proportionate.
- **Launch intro.** Verified in src/main.c (LAUNCH ANIMATION block, `prv_launch_start`,
  `prv_did_focus`, `prv_launch_go`, `prv_launch_step`): launch reason picks fresh
  (`APP_LAUNCH_USER` / `APP_LAUNCH_PHONE`, preload off) vs returning (preload on); the clock
  starts on `did_focus` or after the 1500 ms safety timer; `prv_launch_go` is guarded by
  `s_launch_wait` so it cannot double-run; the safety handle is cancelled on focus and
  cleared in `go`; `prv_launch_stop` (window_unload) cancels both timers and unsubscribes
  the focus service; a negative elapsed time (clock set back) or a failed frame-timer
  registration ends the launch on the finished face; the step function registers no further
  timer once elapsed >= total, so after the intro nothing fires faster than once a minute.
  Drawn time during the intro comes from the same `s_hour`/`s_minute` the minute tick
  maintains, so a minute boundary mid-intro retargets the rising fills to the new minute
  rather than finishing on a stale one. **Cost, factually:** at 33 ms per frame the fresh
  intro is about 37 full-screen redraws over 1.2 s, the returning intro about 19 over
  0.6 s, each redraw clearing and repainting the whole face including all graduation
  labels. (The per-frame label formatting cost itself is round 2's BG2-LUM2-02; not
  re-filed.)
- **Defaults audit (all match the intended defaults, file:line).**
  Fire & Ice: src/main.c `prv_default_settings()` (HourLit GColorOrange #ff5500,
  MinuteLit GColorCyan #00ffff; digits, lines and tips GColorRajah #ffaa55 / GColorCeleste
  #aaffff, a shade lighter) and src/pkjs/config.js `DEFAULTS` hold identical values;
  applying preset index 31 (Fire & Ice) on the rendered basalt page returns exactly the
  default object, and preset 3 returns Classic (white fill, #aaaaaa tips).
  Track+tips default: `TRACK_TIPS_DEFAULT` is true only under
  `PBL_PLATFORM_EMERY || PBL_PLATFORM_GABBRO` in main.c, and `trackTipsDefault()` in
  config.js returns true only for 'emery'/'gabbro'; confirmed on rendered pages (basalt
  toggles off, emery toggles on). CutLines defaults true in both. Date format as above.
  Spacing: `SPACE_PX` 5 in the 144 px/chalk branch and 7 in the emery/gabbro branch of
  main.c; `ROUND_X` 5 on chalk, 7 on gabbro. Quick View: `prv_quick_view()` keeps
  `bar_top` fixed and shrinks `slot_h`, with at least x between the 00-label ink and the
  peek.
- **Settings page (headless exercise).** The bundled Chromium at /opt/meta-chromium would
  not start in this VM ("Hatch WebGL domain policy is required for browser startup"), so
  no pixel screenshots exist for this round; the review directory
  `docs/review/arlo-2027-01-01/` was created but is empty. Instead each platform page was
  generated with a stub capture of `buildUrl()` (basalt, chalk, aplite, emery, gabbro,
  diorite, unknown) and exercised in jsdom: sections render (color: Layout, Style,
  Presets, Colors, Alerts; B/W: Layout, Display with White on black / Black on white
  radios, Alerts), all 32 presets apply, a custom color set on `COLORS` flows through
  `collect()`, turning "Show tips" / "Show unfilled bars" off hides the Tips / Unfilled
  color groups and back on restores them, and `collect()` returns the full 18-key object
  with correct defaults per platform. There is no leading-zero or 12/24h switch on this
  page by design (the bar follows the watch setting); that part of the brief does not
  apply. When the wasm preview cannot run, `pvFail()` hides the canvas and zoom button,
  replaces the note with an explanation, and the rest of the page keeps working
  (observed in jsdom, where the preview indeed failed and everything else passed).
- **Live preview.** Same code path as the watch: tools/preview/build.sh compiles
  src/main.c itself per platform (no duplicated drawing code or constants in JS; the
  only JS-side numbers are screen sizes in build.sh's SIZE table, matching the platform
  resolutions). preview_faces.js is 257 KB total for all seven watches (about 36 KB
  base64 each); the generated page embeds only the open watch's build (color pages
  about 76 KB, B/W about 58 KB). Its last build commit (854d3c7) is the same commit as
  the last launch change to main.c; the one later main.c commit (7983723, v2.51) is
  comment-only and the CHANGELOG states the preview build came out byte for byte the
  same. I could not rebuild the wasm here (no Pebble SDK / PebbleOS source in this VM),
  so freshness rests on that commit history. `pvBoot()`'s weather/health sample keys are
  filtered out by `pvDeliver()` against this face's own key table, so they never reach
  the face's inbox handler.
- **Docs and store.** STORE_LISTING.md reads in the restructured order (short summary,
  HIGHLIGHTS, MORE FEATURES, story/timeline at the end). Version plan is consistent:
  appinfo.json `versionLabel` "2.0", `versionCode` 2; there is no package.json in this
  repo (the manifest is appinfo.json). Both store links (Pebble and Rebble) are present
  wherever a released listing is linked (original Bar Graph, Radium 2, Pixel Sampler);
  Bar Graph 2 itself is correctly shown as unpublished with no invented URL. A search
  of the whole tree found no links to private project records or file stores. `node tests/pkjs.test.js`
  passes. Credits and lineage in README.md match PROJECT_CONTEXT.md.

## Findings

### BG3-01 · docs · medium · all platforms
PROJECT_CONTEXT.md's Architecture section still describes the superseded launch animation
Location: PROJECT_CONTEXT.md, "Launch animation (2026-12-10; timing 2026-12-28 and 12-29)"
paragraph under Architecture.
Expected vs actual: the file is the authoritative handoff ("enough to rebuild the face
from a clean checkout, without any other source"), but this paragraph presents the
build-21 design as current: a 200 ms empty screen, then date slide, graduations climbing
over 750 ms with a quadratic ease-out, fills 500 ms over 750 ms, 1.65 s in all. The shipped
code (src/main.c LAUNCH ANIMATION block; CHANGELOG v2.49) has no empty-screen hold, starts
on the did_focus landing signal with a 1500 ms safety fallback, moves at flat speed, and
splits by launch reason (fresh 1.2 s: date 0-0.3 s, scale 0.2-0.8 s, fills 0.6-1.2 s;
returning: fills only, 0-0.6 s). A maintainer rebuilding from this file alone would
implement the wrong intro.
Suggested fix (not applied): rewrite that paragraph from the current main.c header
comment and CHANGELOG v2.49 entry.
Evidence: text comparison of PROJECT_CONTEXT.md against src/main.c lines defining
LAUNCH_T_DATE / LAUNCH_T_SCALE_AT / LAUNCH_T_SCALE / LAUNCH_T_FILL and `prv_launch_linear`.

### BG3-02 · docs · low · all platforms
PROJECT_CONTEXT.md current-state text and code map are stale at the release head
Location: PROJECT_CONTEXT.md "Current state and next steps (2026-12-23)" (says main holds
internal v2.50, build 23), "Current status" bullet (says internal version v2.45), and the
repository-structure tree / file table.
Expected vs actual: internal version is v2.53, build 25 (the file's own build table says
so). The structure tree lists only index.js, config.js and settings_kit.js under src/pkjs
and omits message.js, preview.js, preview_faces.js and the whole tools/preview directory,
even though the live preview is a headline feature of this release.
Suggested fix (not applied): refresh the two version mentions and add the preview files
to the tree and file table.
Evidence: build table rows for builds 24 and 25 in the same file; `ls src/pkjs` shows
seven JS files.

### BG3-03 · store · low · store listing
The listing promises glanceability the design deliberately does not have
Location: STORE_LISTING.md, Full Description first line ("One glance tells you the time")
and HIGHLIGHTS first bullet ("Reads at a glance").
Expected vs actual: PROJECT_CONTEXT.md's design intent records the opposite as a
deliberate position: the time is "exact but slow to read", "artfully vague", judged the
least glanceable of Sterling's faces. The listing copy overpromises against the product's
own documented design and invites exactly the wrong first reviews.
Suggested fix (not applied): soften to the chart framing already used elsewhere in the
listing (for example, "read the time like a chart"), Sterling's call on wording.
Evidence: STORE_LISTING.md vs PROJECT_CONTEXT.md "Design intent".

### BG3-04 · bug · low · developer tooling (preview build)
tools/preview/build.sh is not reproducible on a non-root machine
Location: tools/preview/build.sh lines setting `SDK` and `LIBC` (LIBC defaults to a glob
under `/root/pebbleos-sdk-*/...`).
Expected vs actual: README.md in tools/preview presents build.sh as the way any
maintainer rebuilds preview_faces.js, needing only clang with the wasm32 target. On a
machine where the SDK was not installed as root, the LIBC glob matches nothing, the
variable ends up empty or literal, and clang fails with a missing-include error that
points nowhere near the real cause. `NEWLIB_INCLUDE` overrides it, but that is not
documented in the README.
Suggested fix (not applied): search the same per-user SDK locations for the libc include
dir as for `SDK`, fail with a named message when neither is found, and document
NEWLIB_INCLUDE in tools/preview/README.md.
Evidence: source read of build.sh; no SDK exists in this VM to attempt a build.

### BG3-05 · docs · low · settings page preview code
src/pkjs/preview.js carries sibling-face weather and health machinery this face never uses
Location: src/pkjs/preview.js, the PV_DATA block and `pvBoot()` (steps, distance, calories,
heart rate, sleep, battery, WeatherTempF, WeatherCode, UvIndex, AqiIndex, sunrise/sunset),
with comments explaining weather-line truncation rules.
Expected vs actual: Bar Graph 2 has no weather, health or battery display and no such
message keys; the keys are silently dropped by `pvDeliver()` and the health setter is
guarded, so nothing misbehaves. But the file is presented as this face's own preview
driver, and a reader following Sterling's "code should explain itself" rule meets a
"Weather line" that does not exist here. The header does say the file is shared between
faces, which is why this is low, not higher.
Suggested fix (not applied): trim pvBoot/PV_DATA to what this face consumes (time only),
or add one line at PV_DATA saying the extra sample fields serve sibling faces and are
dropped by the key filter.
Evidence: preview_faces.js key table contains only the 18 settings keys; pvDeliver skips
any key not in it.

### BG3-06 · optimization · low · all platforms
The app_focus subscription outlives its only job
Location: src/main.c `prv_launch_start()` (subscribes did_focus), `prv_launch_stop()`
(unsubscribes, called only from window_unload).
Expected vs actual: the focus handler exists solely to start the launch clock
(`prv_did_focus` returns at once once `s_launch_wait` is false), yet the subscription
stays live for the whole life of the face, waking the handler on every focus change
(Timeline, notifications, menu returns) for the rest of the session. The cost per event
is one boolean check, so this is tidiness, not battery: it does not break the
once-a-minute rule in any material way.
Suggested fix (not applied): unsubscribe inside `prv_launch_go()` once the wait clears
(keeping the window_unload unsubscribe harmless), so the subscription's lifetime matches
its purpose.
Evidence: source read; no other caller of the focus service exists in main.c.

### BG3-07 · design · low · settings page, unknown platform
An unrecognized platform gets no preview and no explanation
Location: src/pkjs/config.js `buildUrl()` via `Preview.previewParts(platform)` returning
null for a platform with no build (including '').
Expected vs actual: for a known watch the page either shows the preview or, when the
wasm fails, shows "The preview can't run here (...)" in place of it. For an unknown
platform the preview block and its note are absent entirely (generated page is about
34 KB vs about 76 KB for basalt, with no #pvn element), so a user whose phone cannot
name the watch sees a page that simply lacks the headline feature, with nothing saying
why. The color-sections fallback for unknown platforms is a known, accepted item; the
silent preview absence is the new part.
Suggested fix (not applied): when previewParts returns null, still emit the note line
with a short explanation (for example, "No preview for this watch"), so the absence
reads as a limitation, not an omission.
Evidence: generated pages in this review: page-unknown.html 34,276 bytes with no preview
markup; page-basalt.html 76,800 bytes with it.

## Counts

- blocker: 0
- high: 0
- medium: 1 (BG3-01)
- low: 6 (BG3-02 to BG3-07)
- total: 7 findings

### Cross-repo items touching this repo (full text in the round 3 design notes)
- **XR3-04 · docs · low:** Section order: Bar Graph's Layout section sits after Alerts; the kit header's stated shared order puts face-own sections before Health/Save. TallBoy diverges further (color block before Info Display).
- **XR3-05 · design · low:** Preset contrast, computed across all 32: Scarlet lit minutes 2.71:1 and GoldEye lit hours 2.85:1 fall below the faces' own 3:1 readable threshold; five presets' dim colors sit at ~1.0-1.2:1 vs background (effectively invisible, incl. Solar at 1.02, also RD3-05).
- **XR3-06 · design · low:** Scarlet vs Inferno are near-twin presets on the watch itself.
- **XR3-09 · docs · low:** Credits wording varies across the six repos ("Sterling Ely & Claude (Anthropic)" is the majority form; this repo matches it).

## Claude Duet, 2027-01-01

Round 3 review of `main` at `8294efd` (internal v2.53, build 25; store candidate for public 2.0) by Claude Duet (Claude, cloud thread in Claude Duet). Findings only: no code, listing or store asset changed. Toolchain: pebble-tool 5.3.x from PyPI, SDK core 4.47.3 built from PebbleOS source (PebbleOS main `75b44e9`, frozen platforms from SDK 4.3), QEMU from PebbleOS-SDK 0.1.18. Settings pages rendered in headless Chromium (`@sparticuz/chromium` with puppeteer-core, 390 px wide) by loading `index.js` with a stub `Pebble` and opening the page `showConfiguration` builds.

**Release verdict: nothing found that should stop the 2.0 release.** One optional wording change in the listing (BG-CD3-03) is worth a look before submitting.

**What was run (emulator rung only; no phone, no watch):**
- Build 7/7 clean. Build report free heap: aplite 19,595 B, basalt 60,423, chalk 60,447, diorite 60,447, emery 125,863, flint 60,333, gabbro 125,935. `.pbw` 423,422 B: `pebble-js-app.js` 350,004 B (of which `preview_faces.js` 263,389 B), each watch binary about 5 KB, and a 4,092 B empty resource pack per watch (the SDK's empty table; compresses to nothing).
- All seven watches at 10:08 (12 h), Quick View on and off, 23:59:55 to midnight in 24 h (date rolls to SAT JAN 02, hour bar empty at 00:00, half-slot cuts at 23:59), 12:00 (full hour bar), Bluetooth off and battery 5 % (nothing drawn, as designed). Defaults confirmed: Fire & Ice, tips and unfilled bars on only on emery and gabbro, cut lines on, "WED DEC 31" date style.
- Launch, with a local copy built with `DEBUG_LAUNCH_TAP 1` (not committed) stepping frame by frame on basalt: the fresh intro (date slides, scale climbs, fills rise) and the return-from-menu intro (scale pre-drawn, fills only) both end on the finished face, matching the time. Real build: fresh install and a menu round trip on gabbro end on the finished face. Code check: the frame timer stops at `LAUNCH_T_TOTAL`, the safety timer is cancelled on `did_focus` or fires once, no timer outlives the intro; the minute tick is the only wakeup afterwards.
- **Live preview matches the watch pixel for pixel:** the preview canvas at its sample time (Wed Sep 30, 8:40) against an emulator screenshot at the same time, defaults, all seven watches: 0 mismatched pixels by ink mask (the emulator screenshot's color correction aside). Every one of the 32 presets and every switch redraws the preview; no page errors on basalt, aplite or gabbro.

Each entry: id · type · severity · platforms, then where, expected vs actual, evidence and a suggested fix (not applied).

- **BG-CD3-01 · design · low · color watches, "Show unfilled bars" on (default on emery and gabbro).** Four shared presets draw the unfilled bar barely apart from the background: Solar (unfilled vs background 1.02:1 by WCAG luminance), Amber (1.04:1), Cobalt and Ocean (1.13:1 hour side). In the preview Amber and Solar still show a pale tint (hue differs), so it is visible up close, but on the Time 2 / Round 2 LCD in daylight the track that is on by default may vanish with these. Evidence: `docs/review/claude-duet-2027-01-01/amber-solar-inferno-rainbow-round2.png` (first two). Computed from the preset colors the page applies (`COLORS` after `applyPreset`). Suggested fix: in `config.js`'s preset mapping, move `dH`/`dM` one palette level toward the fill when their contrast with the background is under about 1.15:1 (the same `shade()` idea the digits use), or tune those four themes in the kit. Radium's unlit ticks use the same theme dims, so check there too.
- **BG-CD3-02 · design · low (subjective) · color watches.** Inferno and Rainbow look almost the same on Bar Graph: identical hour bar, tips and unfilled bars (red), and minute bars of orange vs amber. With two bars, "Rainbow" can't show a rainbow, and the warm corner of the grid (Scarlet, Ember, Inferno, Rainbow, GoldEye, plus Flame) is crowded. Evidence: same image (last two) and `presets-round2-preview.png` (bottom row). Suggested fix, Sterling's call: a Bar Graph-only mapping for Rainbow that spans the hue wheel across its two bars (for example red hours and blue or violet minutes), so each preset reads as distinct at a glance.
- **BG-CD3-03 · store · low · listing text.** `STORE_LISTING.md` opens "One glance tells you the time." and its first highlight is "Reads at a glance". The face's own design intent (this file, Design intent) puts it at the artful end on purpose: "artfully vague", judged by its designer as "somewhat obtuse" and not very glanceable. A buyer who trusts the glance claim may be disappointed; the honest pitch is also the more interesting one. Suggested fix: something like "Read the time like a chart." and "Reads like a chart: two bars with labeled tick marks that show through the fill". Optional before today's release.
- **BG-CD3-04 · docs · low.** Stale present-tense claims in this file: "Current state and next steps (2026-12-23)" heading, and "Builds up to 16 have been worn; build 17 has not" (line 59); Current status says "Internal version v2.45 … preview branch until Sterling's go" (line 73; it is v2.53 on `main`); the Architecture launch paragraph (line 209) still describes build 21 (200 ms empty screen, eased, 1.65 s), not the landed-signal start, flat speed and fresh/return split that `main.c` has; the Settings page section says the title is "underlined by two short bars" (kit 11 replaced them with the full-width line); the repository map and code map omit `src/pkjs/message.js`, `preview.js`, `preview_faces.js` and `tools/preview/`; the Verification record stops at 2026-12-03 and still says "No phone or physical-watch test is recorded for any version" though builds have been worn since 2026-12-21. Also, the fresh intro starts from the background color, not from black (it is white on light presets and on black-on-white). Suggested fix: refresh those lines; keep history in CHANGELOG.
- **BG-CD3-05 · optimization · medium · package, all three faces.** `preview_faces.js` is 263 KB of the 350 KB phone code (the .pbw is 423 KB). Its seven WebAssembly modules are about 55 KB each before compression and nearly identical (fonts and shared code): gzip of each, summed, is 199,524 B; the seven together compress to 28,101 B with Brotli, because gzip's 32 KB window can't see the repeats across modules. Suggested fix (in the shared `tools/preview/build.sh` and `preview.js`): build one module that takes the platform at run time, or split the shared font data out once and keep a small per-watch part; and include only the fonts a watch's `main.c` uses. Rough saving: 150 to 200 KB off each face's package (Bar Graph about 0.42 to 0.2 MB; TallBoy and Radium more, they carry the same kit). Not for today's release; it changes the preview build only.
- **BG-CD3-06 · optimization · trivial · all.** `app_focus_service_subscribe_handlers` stays subscribed for the face's lifetime (`prv_launch_start` to `window_unload`), though only the first `did_focus` is used. Each later focus change (every notification that covers the face and leaves) wakes the app for a no-op. Suggested fix: `app_focus_service_unsubscribe()` in `prv_launch_go()` once the launch has started. Saving: a handful of wakeups a day.
- **BG-CD3-07 · design · low (subjective) · settings page, Time 2 and Round 2.** The pinned preview at 1:1 is 228 / 260 CSS px tall plus its note, about a third of a 390 x 844 phone screen, for the whole scroll. Half size is one tap away and remembered, so this is a first-impression question only. Idea: start emery and gabbro at half size, or shrink the pinned box once the page scrolls.
- **BG-CD3-08 · design · low (subjective) · settings page, color watches.** Order is Layout, Style, Presets, Colors, Alerts. Presets are what most people touch first and the switches only refine them; Presets directly under the preview, then Style and Colors, would put the big visual choice first. Sterling's call; keep the order in step across the three faces if changed.

Not repeated, though this round agrees with each still open: the known items in the round 3 prompt (the dot grid off by default on black and white, keyboard fixes untried on a phone, store assets to be remade), and BG-CD-01 (pale tips, accepted by design for Fire & Ice). Checked and fine: no links to private project records anywhere in the repo; both store links for the original Bar Graph and the siblings; Pixel Sampler's two store IDs differ on purpose (verified in the store records); date buffer, inbox size (18 tuples, about 200 of 256 bytes) and settings writes only on change; the emulator's 12/24 h switch shows at the next minute tick (the face reads the setting each draw).
