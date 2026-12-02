# Bar Graph 2 — Project Context

> **AI collaborators and technical contributors: read this file before touching any code.**
> It is the authoritative technical reference for this repository.

---

## Purpose

Bar Graph 2 is a Pebble watchface displaying time as two vertical bar graphs. Left bar = hours (fills upward, bottom = 00, top = 12 or 24). Right bar = minutes (bottom = 00, top = 60).

The original Bar Graph v1 was designed by Sterling Ely and implemented by Cameron MacFarland (distantcam) in 2013–2014. Bar Graph 2 is a from-scratch rebuild by Sterling Ely + Claude (2026), targeting all modern Pebble platforms with color, round-screen support, and a settings page — while faithfully replicating the v1 layout aesthetic and geometry.

**Core design tenet:** The v1 pixel geometry on 144×168 aplite is the canonical reference. All other platforms scale from it proportionally. Bars are symmetric and near-center, with labeled tick lines and nubs extending outward into the gutters on each side.

---

## Current Status

> **Live state — update this section as work progresses.**

- **NOT YET SUBMITTED to app store**
- **Internal version v2.27** (2026-10-16). The public release will be numbered 2.0; internal numbers are separate from public releases, and `appinfo.json` still says `versionLabel 2.0`.
- `aplite / diorite / flint` (144×168, B&W) layout was first locked at v2.12 (2026-04-01).
- **2026-10-12 (v2.18–v2.22):** per-platform date fonts and margins tuned, a round layout with center-column labels added, flint and emery locked, and **all platforms approved for layout** at v2.22.
- **2026-10-12 (v2.23):** hierarchical color model — palette struct, unfilled track, per-bar colors, B&W invert — with a config page offering presets and a palette picker.
- **2026-10-13 (v2.24):** the hour bar is full at 12 o'clock (hour % 12 == 0 now maps to 12). A TEST commit the same night put regular-weight minute digits next to bold hour digits for comparison.
- **2026-10-16 (v2.27):** all-bold digits restored; unit-based horizontal layout (u=12 on low-res, 14 on emery/gabbro); round top tick compile-time geometry constant.
- Not yet compiled-and-device-checked by the assistant on every platform; Sterling's visual checks drove the layout approvals above.
- **Store listing:** `STORE_LISTING.md` is current through v2.27 and, while the face is unpublished, *is* the listing (no "draft" label; Sterling, 2026-10-24). Once published, edits to it become update drafts. New listings and update drafts start from the live Radium 2 repebble listing (https://apps.repebble.com/radium-2_69a6531826cc4f0009c65926).
- Branch: `master`

### Development plan (in order)

Status as recorded in the commit history; the 2026-10-12 "all platforms approved for layout" (v2.22) supersedes the earlier "not started" rows. Commits v2.13–v2.17 are not itemized here.

| Step | Platform | Resolution | State |
|------|----------|------------|-------|
| 1 | aplite / diorite / flint | 144×168, B&W | ✅ Locked at v2.12; flint locked again at v2.21 |
| 2 | emery | 200×228, color, hi-res | ✅ Locked at v2.21; unit width 14 at v2.27 |
| 3 | basalt | 144×168, color | ✅ Layout approved at v2.22 |
| 4 | chalk / gabbro | 180×180 / 260×260, round | ✅ Layout approved at v2.22 (center-column labels, v2.20); gabbro unit width 14 at v2.27 |
| 5 | Config page | — | 🟨 Color config implemented at v2.23; needs end-to-end verification on device |
| 6 | Store submission | — | ⬜ Not started (the listing in `STORE_LISTING.md` is written; screenshots and banner are not) |

---

## Human / AI Role Split

| Role | Responsibility |
|------|----------------|
| **Sterling Ely** | Design direction, v1 layout fidelity decisions, pixel-level review, device testing, store submission |
| **AI collaborator (Claude)** | C implementation, JS config page, GitHub commits, documentation |

Sterling makes all product and design decisions. AI proposes and implements; Sterling approves.

---

## Repository Structure

```
SterlingEly/BarGraph2 (master)
├── PROJECT_CONTEXT.md     ← authoritative technical reference (this file)
├── README.md              ← human-facing overview
├── STORE_LISTING.md       ← store listing (unpublished: the file is the listing); current through v2.27
├── appinfo.json           ← message keys as appKeys{} object
└── src/
    ├── main.c             ← entire watchface C source
    └── pkjs/
        ├── config.js      ← self-contained HTML config page (no pebble-clay)
        └── index.js       ← PebbleKit JS: settings relay + localStorage persistence
```

(The repo may also hold `docs/VERSIONING.md`; check the live tree if it matters.)

**Critical path rule:** Source must live at `src/main.c` (flat). Do not use `src/c/main.c`. CloudPebble import fails if two `main.c` files exist at different paths.

---

## Build / Deployment Rules

> **Verify these against the current build path; CloudPebble-specific observations do not automatically apply to a local SDK.**

### CloudPebble

- `appinfo.json` must use `"appKeys": { "Key": N }` (key/value object). Do NOT use `"messageKeys": [...]` (array). The array form does not generate `MESSAGE_KEY_*` constants and causes undeclared identifier errors at compile time.
- Do NOT add a `"resources"` / `"media"` block to `appinfo.json` — causes "Unsupported published resource type" build error.
- Custom fonts must be added via the CloudPebble UI ("Another Font" button on the font resource), NOT via `appinfo.json` or GitHub import.
- Menu icons must be added via CloudPebble UI, not GitHub.
- Tilde (`~`) in resource filenames breaks CloudPebble GitHub import.
- CloudPebble re-import fails if duplicate source files exist at different paths (e.g. `src/main.c` and `src/c/main.c` both present).

### Standalone SDK build

- In a clean checkout, run `pebble build` with the [official SDK](https://developer.repebble.com/sdk/). The current build uses ordinary SDK C/JS bundling and does not invoke the historical Autoconfig generator or need its submodule populated.
- For historical reconstruction, the original Autoconfig gitlink is still pinned to [b84dc64](https://github.com/gregoiresage/pebble-autoconfig/commit/b84dc645867f9e3c7975ebbf9ca90d533edb350f); the HTTPS mirror serves that exact revision. Do not advance it just to resurrect the old build.
- Run `node tests/pkjs.js` for the settings lifecycle fixtures. The handset webview, BLE handoff, and each display still have separate acceptance checks.

### GitHub MCP

- `push_files` silently empties file content — **never use it**. Use `create_or_update_file` with full inline content.
- Always fetch a fresh SHA via `get_file_contents` before any `create_or_update_file` call — SHAs from prior sessions are stale after any intervening commit. Pass the full 40-character SHA (a truncated one is rejected).
- `get_file_contents` times out on files above ~15KB in some sessions; larger files work in others, so retry before falling back.
- "Deleting" a file via MCP produces a zero-byte blob. Actual deletion requires the GitHub web UI trash icon.
- Release tags cannot be created via MCP — manual web UI step only.
- Claude's commit subjects start with the provenance prefix `[claude]`. Use the actual author/collaborator prefix for other work; keep changes by different collaborators distinct.

### JS config

- No `pebble-clay` dependency. `config.js` generates a self-contained `data:text/html` URI.
- Settings persist via phone `localStorage` under `bg2_settings`; watch settings persist under key 2. Key 1 held a retired layout. The phone relays only the current ten six-digit color values and three boolean options. Unknown, cancelled, or unusable settings responses do not produce an empty AppMessage.
- `index.js` parses the JSON response in `webviewclosed` directly (no Clay intermediary).

---

## Architecture

> **Stable for the geometry — reflects the v2.12 locked implementation.** Later versions (v2.18–v2.27) add per-platform fonts and margins, a round layout, a unit-based horizontal layout and the v2.23 color model; read `src/main.c` for current values.

### V1 Reference Geometry (canonical — 144×168 aplite)

All rect layout derives from these v1 values, scaled to the current screen:

```
V1_HX      = 38    // hour bar left x
V1_BAR_W   = 30    // bar width (both bars, matching v1 exactly)
V1_MX      = 76    // minute bar left x  →  inter-bar gap = 76 - 38 - 30 = 8px
V1_BAR_TOP = 12    // bar area top y
V1_BAR_BOT = 132   // bar area bottom y
V1_SLOT_H  = 10    // px per slot on aplite (1 hour = 1 slot)
V1_DATE_Y  = 138   // date text top y
V1_BAR_H   = 120   // 12 slots × 10px
```

Scaling formula: `value = (V1_VALUE * screen_dim) / reference_dim`
Example: `hx = (38 * w) / 144`

(v2.18 moved the aplite date to y=143; v2.27 introduced a unit-based horizontal layout with unit width u=12 on low-res and 14 on emery/gabbro. The v1 values above remain the design reference.)

**Bar positioning:** Both bars sit near screen center with symmetric 38px gutters on each side. This is not edge-hugging; it is the exact v1 geometry which places bars centrally, not at the edges.

### Tick Line Rendering (draw order matters)

Per slot boundary `ty = bar_bot - slot_h * i` (i = 1 to 11):

1. **Lit-color line across full bar width** — drawn first, visible on unfilled (black) background
2. **Nub lines** — 8px lit-color lines outside each bar edge (left nub for hour bar, right nub for minute bar; no line in inter-bar gap)
3. **Bar fill rect** — drawn over tick lines; covers lit line in filled region
4. **Bg-color 1px separator cut** — applied only when `ty > h_fill_top` (strictly inside fill). When `ty == h_fill_top`, the line stays lit — fill has not yet fully passed it.
5. **Labels** — drawn last, on top of everything

**Border lines:** Lit-color lines at `bar_top` (12/60 boundary) and `bar_bot` (00 boundary), with nubs.

### Fill Math

```c
hfill = show24 ? (bar_h * dh / 24) : (slot_h * dh);   // hour fill in px
mfill = (slot_h * s_minute) / 5;                        // minute fill in px
```

Since v2.24 the 12 o'clock hour maps to a full bar (hour % 12 == 0 → 12), not an empty one.

### Round Layout

`draw_round()` uses `prv_isqrt()` to compute the horizontal chord at each tick's Y, extending lines cleanly to the circle boundary. Since v2.20 the round layout puts the labels in a center column (hour label left of center, minute label right of center); v2.21 widened the round bars to 28 px with 5 px of label-to-bar space; gabbro uses the large-screen fonts; v2.27 added a round top tick setting. Per the 2026-10-12 commit, round layouts are approved, but they have not been verified on a real Round 2 by the assistant.

### Date Format

`strftime(buf, "%a, %b %e", t)` → e.g. `"Tue, Apr  7"` (`%e` = space-padded day).

---

## Critical Constants / Message Keys

> The tables below are the **v2.12 baseline**. v2.23 added keys for the new color model (palette, per-bar colors, unfilled track); `appinfo.json` and `src/main.c` hold the current list and struct.

### appinfo.json appKeys (11 at the v2.12 baseline)

```json
"appKeys": {
  "BackgroundColor": 0,
  "BarLitColor":     1,
  "BarDimColor":     2,
  "DateTextColor":   3,
  "RingBattColor":   4,
  "RingStepsColor":  5,
  "RingDimColor":    6,
  "StepGoal":        7,
  "ShowRing":        8,
  "InvertBW":        9,
  "Show24h":         10
}
```

### Settings Struct (v2.12 baseline)

```c
typedef struct {
  GColor BackgroundColor;
  GColor BarLitColor;
  GColor BarDimColor;
  GColor DateTextColor;
  GColor RingBattColor;
  GColor RingStepsColor;
  GColor RingDimColor;
  int    StepGoal;
  bool   ShowRing;
  bool   InvertBW;
  bool   Show24h;
} BarSettings;  // SETTINGS_KEY = 1
```

### Historical font resources (not required by current builds)

The v2.12-era custom-font path used `arial.ttf` (sourced from distantcam/Watchface-BarGraph), registered in CloudPebble UI via the "Another Font" button on the resource, not via appinfo.json.

| CloudPebble Identifier | Size | Use |
|------------------------|------|-----|
| `FONT_ARIAL_10` | 10px | Historical v2.12 bar labels; current optional C guard instead names `RESOURCE_ID_FONT_ARIAL_11` |
| `FONT_ARIAL_18` | 18px | Date line at the v2.12 baseline |

Current source sets `USE_SYSTEM_FONTS 1`; no Arial resources are needed. The optional historical custom-font branch uses Arial 11/18 and is not an equivalently verified all-platform build. Do not change the global flag as a way to resolve a visual regression.

**Date and digit fonts since v2.18–v2.27** (from the commit messages; confirm in `src/main.c`): the date uses a Leco font on flint/emery/gabbro and Gothic 18 Bold on aplite/basalt/chalk/diorite (v2.19); aplite/basalt/diorite moved to Gothic 24 Bold, 1 px higher, at v2.21 and up 2 px at v2.22; emery went one size up (Gothic 18 Bold / Leco 26) at v2.18; gabbro uses large-screen fonts (v2.20). Digits are all bold again as of v2.27 (a regular-weight minute test was tried on 2026-10-13).

### Layout Constants (v2.12 baseline)

```c
#define V1_BAR_BOT  132
#define V1_BAR_TOP   12
#define V1_HX        38
#define V1_BAR_W     30
#define V1_MX        76
#define V1_DATE_Y   138
#define V1_SLOT_H    10
#define NUB_PX        8    // outer tick nub length (px, not scaled)
#define GAP_PX        8    // gap between nub end and label (px, not scaled)
```

---

## Known Bugs / Known Traps

- **Separator cut off-by-one** — the separator bg cut must use `ty > h_fill_top` (strictly greater than). Using `>=` causes the separator to appear one slot early, making the transition look wrong at the fill boundary. This is a subtle but visually significant bug.
- **`src/c/main.c` stray file** — during early development, a zero-byte `src/c/main.c` was left in the repo. CloudPebble sees both files and refuses to build. If this recurs, delete via GitHub web UI (MCP cannot truly delete files).
- **`push_files` silently empties files** — see Build / Deployment Rules.
- **`messageKeys` array form** — does not generate `MESSAGE_KEY_*` constants. Must use `appKeys` object form. This caused a build failure early in development.
- **Historic Arial branch** — the current system-font path does not require the legacy fonts. Preserve the old resources as historical provenance, not as an undocumented build requirement.
- **Bars must not fill full screen height** — v1 bars are 120px tall (12 slots × 10px), bottom at y=132, not y=168. Filling to the screen edge is incorrect and breaks the v1 aesthetic.
- **CloudPebble re-import fails** if duplicate source files exist at different paths. Clean up stray files via GitHub web UI before re-importing.
- **Debug date** — a fixed test date (`DEBUG_FIXED_DATE`) has been used during layout tuning; keep it at `0` in anything committed as current (restored to 0 on 2026-10-12).

---

## Current TODO

> **Live state — update as work progresses.**

1. ⬜ Device-check the 2026-10-12 to 2026-10-16 layout changes (v2.18–v2.27) on each platform, especially the round layouts on chalk and gabbro and the v2.27 unit-based layout.
2. ⬜ Config page — verify the v2.23 color presets, palette picker, toggles and step goal end to end on device (the step-goal setting and the ring keys are baseline leftovers; see item 4).
3. ⬜ Dim track — the v2.23 color model includes an unfilled track in code; confirm it matches the v1-faithful default on B&W and decide the color defaults.
4. ⬜ Battery/step ring — decision (Sterling, 2026-10-12, leaning): probably **no ring**; he is considering two small vertical bars in the side gutters, or widening the graph into the gutters. `ShowRing` is reserved only and nothing is drawn.
5. ⬜ Store submission — `STORE_LISTING.md` is written and current through v2.27 (modeled on Radium 2; Arlo's 2026-10-12 first pass, updated and re-framed by Claude 2026-10-24); screenshots and banner image are still to do. `appinfo.json` `versionLabel` is still `2.0`, which matches the planned public number. Collapse the internal release notes into one public launch note at submission.

---

## Verification Plan

Before declaring each platform locked:

1. Screenshot at a known time and verify bar fill heights match expected slot count
2. Verify separator lines are visible in both filled and unfilled bar regions
3. Verify separator line stays lit at the exact fill boundary (does not flip one slot early)
4. Verify top (12/60) and bottom (00) border lines are present with nubs
5. Verify labels: leading zeroes (`%02d`), correct font, centered on tick lines, not clipped
6. Verify date format: `"Tue, Apr  7"` style (space-padded day, no comma after day number is wrong)
7. Verify the 12 o'clock hour bar is full (v2.24) and the 1 o'clock hour bar is one slot

---

## Related Projects

Other Pebble watchface repositories by Sterling Ely:

| Repository | URL | Relationship |
|------------|-----|--------------|
| **Radium 2** | https://github.com/SterlingEly/Radium2 | Sibling watchface; radial time display; most feature-complete; public v2.3.1 on the Rebble store, v2.4 in development. Bar Graph 2 shares CloudPebble build patterns and JS config architecture with Radium 2. |
| **TallBoy** | https://github.com/SterlingEly/TallBoy | Sibling watchface; oversized vector-drawn digits; all-platform; advanced health, weather, and solar data. |
| **Monogram** | https://github.com/SterlingEly/Monogram | Sibling watchface concept; custom monogram-style digit assets. **Deferred 2026-10-24** (TallBoy on round covers about 90% of the intent; repo kept). |
| **Pixel Sampler** | https://github.com/SterlingEly/PixelSampler | Developer reference app; browser for Pebble system fonts, colors, and platform capabilities; released on Rebble store. |

**v1 original source (reference only):**

| Resource | URL |
|----------|-----|
| distantcam/Watchface-BarGraph | https://github.com/distantcam/Watchface-BarGraph |

Bar Graph 2 is forked from distantcam/Watchface-BarGraph. The v1 source was the basis for reverse-engineering the exact pixel geometry used in v2.

---

## Source of Truth / External Links

| Resource | URL |
|----------|-----|
| This repository | https://github.com/SterlingEly/BarGraph2 |
| v1 original source | https://github.com/distantcam/Watchface-BarGraph |
| v1 Repebble store | https://apps.repebble.com/en_US/application/5305a587b704cb4e7d0000e5 |
| v1 Rebble store | https://apps.rebble.io/en_US/application/5305a587b704cb4e7d0000e5 |
| CloudPebble | https://cloudpebble.repebble.com |
| Arial font source | https://github.com/distantcam/Watchface-BarGraph/blob/master/resources/fonts/arial.ttf |
| Open-Meteo API (weather, if added) | https://open-meteo.com |
| Live Radium 2 repebble listing (store-copy template) | https://apps.repebble.com/radium-2_69a6531826cc4f0009c65926 |

---

## Unresolved Questions

- **Ring or no ring** — see TODO 4; Sterling leans toward no ring (2026-10-12).
- **Unit-based layout on device** — v2.27's unit widths (12 low-res, 14 emery/gabbro) and the round top tick setting have not been checked on real hardware by the assistant.
- **Digit weight** — all-bold digits were restored at v2.27 after a regular-weight minute test (2026-10-13); confirm this is the settled look.
- **Round layout** — approved for chalk and gabbro at v2.22; confirm on a real Pebble Round 2.

---

## Rebuild acceptance checkpoints

1. Recreate the classic high-contrast geometry before opting into color. Rectangular labels are outside; round labels move into the center for readability at the curved rim. Preserve the unit-based widths and draw order rather than copying absolute positions between hardware.
2. Compare 00:00, 12:00, 12:59 and 23:59 in both modes: the 12-hour hour bar is full for the hour numbered 12, while 24-hour midnight has no hour fill. Check the separator is cut only inside the fill and does not erase the current boundary.
3. Check large system date glyphs on emery/gabbro, the distinct font treatment on flint, and existing Gothic fallbacks. Compare both B&W inversions and the optional shaded track; verify custom colors/presets travel through the phone and survive restart.
4. Confirm the round top tick independently on chalk and gabbro: it is `ROUND_TOP_TICK_HALVES` (0 by default), not an end-user setting. Confirm post-v2.22 geometry on hardware before the public 2.0 submission.

## December 2 reproducibility audit

- Clean baseline `bfd8775` failed loading the old Autoconfig Waf module; the default checkout did not contain its files. The replacement does not invoke Autoconfig. The historical submodule keeps its exact commit, now using the verified HTTPS mirror.
- Official SDK 4.44 compiled aplite, basalt, chalk, diorite, emery, flint, and gabbro, and the generated PBW contained manifests for all seven plus a bundled phone settings entry point. SDK reported 3,381 bytes of aplite RAM footprint and 21,195 bytes of available heap. Nonfatal SDK linker and C format-range/unused warnings remain. No current-layout emulator or phone/watch acceptance inferred.
- The host settings tests reproduce a baseline crash with cached JSON null and verify graceful defaults, cancel/bad inputs not replacing existing settings, and valid color/boolean relay through mocked phone events.

## Last Updated

2026-10-24 (later) — Store listing is no longer called a draft (unpublished: the file is the listing); STORE_LISTING added to the repo tree and TODO 5 refreshed; Monogram row updated to deferred; "as work progress" typo fixed; GitHub MCP full-SHA and `[claude]` prefix notes added.
2026-10-24 — Brought status, development plan, architecture notes, TODO and unresolved questions up to internal v2.27 (2026-10-16). Earlier: 2026-07-03 documentation standardization; aplite/diorite/flint locked at v2.12.
