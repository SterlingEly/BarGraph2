# Changelog

Internal versions, newest first. The first public release will be numbered 2.0; internal numbers (v2.27 and so on) are development checkpoints. The full history, with the reasons for each change and the approaches that were dropped, is in [`PROJECT_CONTEXT.md`](PROJECT_CONTEXT.md).

## Unreleased

### Round 3 fixes, the store build (2027-01-01; internal v2.54; build 26)
- **The unfilled bar shows on every preset.** On five shared themes it all but vanished on the background (Solar 1.02:1, Amber 1.04:1, Cobalt and Ocean 1.13:1 on the hour side, Sapphire 1.14:1 on the minute side), and it is on by default on the Time 2 and Round 2. There the unfilled color now takes one palette step toward its own bar (Amber's #ffffaa becomes #ffaa55), so it shows and keeps the bar's hue. The other 27 presets are unchanged. Found by round 3 review (Claude Duet BG-CD3-01, Arlo XR3-05).
- **No more wakeups after the launch.** The face listened for focus changes for its whole life, though it needs only the first (the signal that it has landed); it stops listening once the intro has started (BG-CD3-06, BG3-06).
- **Store listing:** "Read the time like a chart" in place of "One glance tells you the time" and "Reads at a glance", which promised what the design deliberately doesn't do (all three round 3 reviews; Sterling: "that's much more true than 'at a glance'").
- **Docs:** `PROJECT_CONTEXT.md`'s current state, launch description, file map and verification record brought up to date (BG3-01, BG3-02, BG-CD3-04, BG2-LUM3-03).

### Settings page: switches keep their size (2027-01-01; internal v2.53; build 25)
- **Every on/off switch on the settings page had stretched across its row**, with the knob left near the middle whether it was on or off: a row label's style (`flex:1`) outranked the switch's own. Found by rendering the pages in a real browser during the round 3 self test; fixed in settings kit 12, the copy all three faces ship.

### Settings page: a line under the name (2027-01-01; internal v2.52; build 24)
- **Every settings page now has a full-width line between the name and the preview**, the same 3 px line on all three faces, each in its own color and treatment (Sterling: "let's do the full width lines for all… keep them simple with the same size line for all and differentiate by color / treatment"). Here it is running from the default hour color to the default minute color (red-orange to cyan; plain teal on black-and-white watches). It comes from settings kit 11, the copy all three faces ship. Bar Graph's two short bars under the name are gone.

### Self review before round 3 (2027-01-01; internal v2.51)
- **Settings page: the same switch has the same name on every watch.** Black-and-white watches called it "Show unfilled track"; it is "Show unfilled bars" everywhere now.
- **Settings kit 10**, the copy Radium and TallBoy ship (it adds their main plus extra pickers, which Bar Graph doesn't use), so all three copies are identical again.
- **Tidier code, same face:** the launch notes in `main.c` say what the intro does now and leave the history to this file; the test hook's subscribe and unsubscribe read as one `#if`/`#else`. The preview build of `main.c` came out byte for byte the same.

### Preview: smaller package (2026-12-31; internal v2.50; preview, side branch until 2026-12-31)
- **The .pbw no longer carries `pebble-js-app.js.map`**, the source map the SDK writes next to the phone code. It only maps phone-side error traces back to source lines, and since the live settings preview it was about 360 KB, close to half the package; the package is now about 0.42 MB, was 0.78 MB. `wscript` drops it from the bundle (`leave_out_js_source_map`); the map is still written to `build/` for debugging. The watch code is unchanged, and the build installs and runs on the Classic and Time Round emulators (Pebble's 2016 firmware).

### Preview: a fresh-launch intro and a coming-back intro (2026-12-31; internal v2.49; preview, side branch until 2026-12-31)
- **Same treatment as Radium:** the launch starts when the watch says the face has landed (no guessed hold), moves at a flat speed, and the launch reason picks the intro. Fresh (picked in the watchface list, or opened from the phone): the date slides up (0 to 0.3 s), the graduations and unfilled track climb (0.2 to 0.8 s), the fills rise (0.6 to 1.2 s): 1.2 s. Every other way in (back from the menu, Timeline or an app, a timeout; also start-up): the date, graduations and track are in the first frame and ride in with the watch's animation, then only the fills rise (0 to 0.6 s). Sterling: "bar graph gets the same split treatment".
- The settings page's live preview plays the fresh intro.

### Preview: the date slides up (2026-12-29; internal v2.48; preview, side branch until 2026-12-31)
- **The launch opens on an empty screen for 0.2 s, then the date slides up from the bottom (0.2 to 0.5 s) before the bars build** (climb 0.4 to 1.15 s, fills 0.9 to 1.65 s; 1.65 s in all). Sterling, from slow-motion video, asked whether the time sliding in from the left was ours: "If that's under our control, probably better to slide from the bottom before growing the bars". The sideways slide is the watch's own opening animation (about 0.2 s), which carried the face's first frames in; the empty screen now covers it.

### Preview: a gentler landing (2026-12-28; internal v2.47; preview, side branch until 2026-12-31)
- **The launch's curve is a gentler ease-out** (quadratic, was cubic), so the bars keep moving to the end instead of seeming to stall just before they land. Sterling, on Radium's launch, which shares the curve: "the slowdown curve may be too slow at the end… it's probably universal".

### Preview: a longer, less overlapped launch (2026-12-28; internal v2.46; preview, side branch until 2026-12-31)
- **The graduations climb for 0.75 s, and the bars rise from 0.5 to 1.25 s** (was 0.5 s, and 0.3 to 1.1 s). Sterling, comparing mockups of Bar Graph and Radium each way, picked staggered for both, then: "make each even longer and overlap less… maybe something like .75 sec each with .25 sec overlap". Radium's launch now uses the same timing after its 0.1 s hold.

### Preview kit kept in step (2026-12-25; no version change)
- The shared preview files (`tools/preview/shim.c`, `src/pkjs/preview.js`) match TallBoy's and Radium's again: clear sample weather and a log of drawn strings for tests. Bar Graph draws no weather, so its preview looks the same; no new build.

### Live preview on the settings page (2026-12-24; internal v2.45; preview, side branch until 2026-12-31)
- **The settings page now shows the face at the top and redraws it as you change things**, as TallBoy's does (Sterling: "we should roll out live config to all faces"). The preview is Bar Graph's own `src/main.c` built as WebAssembly with a small stand-in for the SDK (`tools/preview/`, shared with TallBoy and Radium), so it is the watch's own bars, ticks and text, at 8:40 on Wed Sep 30, labelled as sample data. It stays pinned at the top on black, with a button for 1:1 pixels or half size. All seven watches; each build is about 36 KB in the app (gzipped), and the page carries only its own watch's.
- `src/pkjs/message.js`: the conversion to the watch's values (colors as 0xRRGGBB, switches as 1 or 0), shared by `index.js` (which still sends only the keys it knows) and the preview. `config.js`: `save()` is split into `collect()` and `save()`.

### Housekeeping before the store (2026-12-23; internal v2.44)
- **One drawing routine for every watch:** the rect and round layouts each work out where everything sits (`prv_geo_rect()`, `prv_geo_round()`), and `prv_draw_face()` draws the face for both; only the graduation line itself differs by shape. About 200 fewer lines, the palette resolved once a frame instead of twice, and the emulator screenshots of all seven platforms (12h, 24h, Quick View, both layouts) are pixel for pixel the same as before.
- **Saved settings tidied:** the struct no longer carries the retired 24-hour byte, the fields are grouped (colors, then switches), and it is saved under a new key (3). Settings from a development build (key 2) are deleted at start; the phone resends its saved copy when the face starts, so nothing is lost while the phone is connected. The page no longer copies an old "Show unfilled bars" into "Show tips" for settings from before the two were split.
- **Docs and comments brought in line with the code:** the header, the settings page notes (the black-and-white track note no longer says "experimental"), README, PROJECT_CONTEXT and the store listing, whose release notes are now one public 2.0 note.

### Quick View holds the top still (2026-12-23; internal v2.43)
- **The graph's top no longer moves when Quick View comes up:** only the bottom rises, leaving at least 1x between the 00 labels and the peek, as TallBoy does with its digits. Rect watches look the same as before (10 px gap); on Round 2 the top used to drop 4 px and now stays put (15 px gap). Sterling: "Yes, 1x".

### Round date gap 2x (2026-12-23; internal v2.42)
- **The date moved up on round watches:** 4 px on the Time Round and 5 px on Round 2, so the gap from the 00 labels to the date is 2x (10 and 14 px). Rect watches keep their 1x gap. The widest dates now sit about 6 px from the curved edge (it was 2 to 3 px). Sterling: "Def go with the 2x date gap on round."

### Round 2 matches the Time 2 (2026-12-23; internal v2.41)
- **Round 2's spacing unit is 7 px**, the Time 2's (was 6): 44 | 7 | 7 | digits | 14 | digits | 7 | 7 | 44, the same as the Time 2 with "Digits in the center". Sterling: "I like parity when reasonable." The top line's outer tick is now 5 px.

### Centered digits and Round 2 line up (2026-12-23; internal v2.40)
- **"Digits in the center" is no longer an exact mirror:** the inner nub is 1x, as on round watches, with the bars the same width as the normal layout; the space freed goes to the outer line. Sterling: "2x nub on standard becomes 1x nub on centered, and the extra space is added to the outer margin/nubs."
- **Round 2 bars are 44 px**, the Time 2's width, with the 1x inner nub (Sterling: "For round 2, let's do 1x nub and 44px bars"). The bars grew outward; the top line's outer tick is now 8 px.

### Unfilled bars and tips on Time 2 and Round 2 (2026-12-23; internal v2.39)
- **New defaults:** "Show unfilled bars" and "Show tips" now start on for Time 2 and Round 2, and stay off on every other watch. Sterling: "colored tips should generally be paired with unfilled bars, as one helps the readability of the other." Saved choices are kept. Mockups and store images show both on everywhere.

### "Digits in the center" (2026-12-23; internal v2.38)
- **New setting on rectangular watches, off by default:** "Digits in the center" puts the numbers between the two bars, as on round watches. Sterling's rule: the same spacing read from the center out ("The space between bars becomes the space between digits. The space from digit to nub is the same. The width of nub to bar is the same. The bar width is the same. The outer nub outside the bars is the same as the outer margins beyond the digits."). Measured in the emulator: 144 px is 12 | bar 29 | nub 10 | 5 | digits 11 | gap 10 | digits 11 | 5 | nub 10 | bar 29 | 12, and the Time 2 is the same with 14 | 44 | 14 | 7 | 14 | 14. Round watches don't show the switch.

### Digits placed by their ink (2026-12-23; internal v2.37)
- **Every space next to the digits is now exact in pixels.** The digit glyphs carry blank columns (Gothic 14 Bold: one on the left; Gothic 18 Bold: one each side), which made the minute side of 144 px screens 1 px off (space 6 and margin 11 instead of 5 and 12) and every digit space on the Time 2 1 px wider than the rule (8 instead of 7, margins 13 instead of 14), with the same offsets on round. The digit boxes now shift by those blank columns (`LABEL_INK_L`, `LABEL_INK_R`). Measured after the change on all four screen shapes: margin u, space x, nub 2x and gaps 2x land exactly. Found while checking Sterling's mirrored-layout math ("hoping to confirm the math is all lining up").

### Round: nubs by the digits (2026-12-23; internal v2.36)
- **On round watches each graduation line now runs x past the bar's inner edge toward the digits**, with the x space after it, like the nubs on the rect faces. Bars are 24 px on the Time Round (were 29) and 40 on the Round 2 (were 46). Sterling: "2 for both please!", from five variants (no nub, a nub of x, a nub of 2x, a nub of 2x with a shorter Round 2 top tick, a 2x space).

### Round 2 top tick (2026-12-23; internal v2.35)
- **On the Round 2 the top line now runs 12 px (2x) outside each bar**, so the bars are 46 px wide (were 58 in the build before). Sterling's final picks from the 12-hour sheets with unlit bars: "3 for low rect, 4 for high rect, 2 for round, 4 for round 2", so 144 px x 5, Time 2 x 7 and the Time Round's tick of 0 stay as they are.

### Spacing picks (2026-12-23; internal v2.34)
- **Sterling's picks from emulator comparisons with unlit bars and 12-hour time:** 144 px screens stay at x 5 (bars 29). The Time 2 goes to x 7: bars 44 px, lines and centre gap 14 ("Time2: x7"). Round watches drop the top line's outer tick to 0, so each bar's top corner meets the rim inset: bars 29 px on the Time Round and 58 on the Round 2 ("Round: v1"; on the Round 2 he was between 0 and 2x, which would be 46 px).

### Round spacing on the same rule (2026-12-22; internal v2.33)
- **Round watches now use the same spacing unit x** (5 px on the Time Round, 6 on the Round 2): x between each bar and its digits, 2x between the two digit columns, and an x-long tick on the top line outside each bar. Bars are 24 px on the Time Round (were 27) and 52 on the Round 2 (were 56). Sterling: "let's look at a few tweaks on round too and dial in exactly how they should sit for all faces". Tried top ticks of 0, x and 2x in the emulator; 2x made the Time Round's bars 19 px.

### Bar spacing rebalanced (2026-12-22; internal v2.32)
- **On rectangular watches the bars are a little narrower and the lines before them longer**, following Sterling's ratio: "if the space from the digits is 1x, maybe the empty line space before the bars is 2x… and the space between the bars is 2x". On 144 px screens x is 5 px: bars 29 px (were 31), lines 10 px (were 6), centre gap 10 (was 12), which puts the bars almost where the 2013 original had them. On the Time 2 x is 6 px: bars 48 (were 51), lines and gap 12 (were 7 and 14). Tried 4, 5 and 6 px on 144 px screens and 5, 6 and 7 on the Time 2 in the emulator. Round watches are unchanged.

### Darker unfilled bars on black and white (2026-12-22; internal v2.31)
- **With "Show unfilled bars" on, black-and-white watches now draw the empty part of each bar as a sparse dot grid** (one pixel in four) instead of the firmware's gray checkerboard (one in two). Sterling, on the wrist: "can unfilled bar be a bit darker?" On black it is a quarter white; on Black on white, a quarter black. The firmware has only one gray pattern for fills, so the dots are drawn as the gray on every other row. Color watches are unchanged.
- This build also carries settings kit 9 (picker headings with no trailing rule), copied in earlier the same day.

### Settings page: presets four across, clearer color tree (2026-12-22; settings kit 8; internal v2.30)
- **Presets show four to a row** (two rows per group), so names like "Scarlet" and "Midnight" fit; eight across cut them short. Sterling, comparing the old and new pages on his phone: "color themes def should be a 4 column x 2 row grid".
- **The color tree combines the two earlier looks**, at his word: the +/- box is back on the left of each row that folds (it reads "−" when open) and an open group draws a thin line down its side, from the older page; the capital top-level rows on their own shade and the diagonal split swatches stay, from the newer one. The kit is shared, so Radium 2, TallBoy and Bar Graph 2 change together.

### Install from the phone (2026-12-21; build check, docs)
- **`wscript` now stops the build if the manifest has no `resources` block.** The Pebble app on iPhone refuses such a `.pbw` with "error side loading app" (Bar Graph hit it; an empty block fixed it). PROJECT_CONTEXT notes how to install a `.pbw` straight from the phone.

### Sideloads on iPhone (2026-12-21; built 7/7)
- **`appinfo.json` now has an empty `resources` block.** Without one, the Pebble app on iPhone refused the .pbw with "error side loading app", while Pixel Sampler (which has the empty block) installed from the same place. With it, Bar Graph installed from the phone (confirmed 2026-12-21). The face itself is unchanged.

### More room between the bars and the date (2026-12-17; built 7/7, emulator only)
- **The top and bottom margins are now equal, and the rest goes between the graph and the date**, at Sterling's word: "could we get a wee bit more space between the graph and the date? Ideally that space would be pretty much equivalent with the top and bottom margins... (But top/bottom margins should be equal, with the rest going between date and graph)". Measured on the ink with the widest date, top / gap / bottom: 144×168 4/4/5 to 4/5/4 (date 1 px lower); Time 2 7/6/6 to 6/7/6 (bars 1 px higher); Time Round 13/9/18 to 13/14/13 (date 5 px lower); Round 2 23/7/33 to 28/19/28.
- **Round 2's bars are shorter (13 px slots, was 14).** The widest date can't go lower without its corners reaching the edge of the circle, so the gap could only grow by taking height from the bars. They start lower, where the circle is wider, so they are also a few pixels wider. The round layout is now hand-set per watch instead of computed.

### Round 2 review fixes (2026-12-13; built 7/7, pkjs tests pass, emulator only)
- **Damaged saved switches no longer show as on.** The settings page now takes a saved switch only if it is a real true/false (or the watch's 1/0), as the phone already did before sending; anything else, such as the string "false", shows the default, so a Save with no change can't turn it on. Tips follow an old "Track and tip" only when that value is valid (BG2-LUM2-01, AR2-BAR-01; new page test).
- **The launch can't stall.** A wall clock set back during the 1.1 s launch (a phone time sync) used to leave the elapsed time negative and the fast timer running until it caught up; the launch now just ends. A frame timer the system can't register also shows the finished face rather than the first frame (BG2-LUM2-03). The tap-to-step test hook now unsubscribes when the launch ends (AR2-BAR-06; off in every build).
- **Docs:** `BtBuzz` added to the settings and appKey tables and the five saved sizes in PROJECT_CONTEXT; key and boolean counts fixed in two code comments (17 keys, five booleans); the store listing's release notes are now the 2.0 launch notes and its short description names the two switches; Pixel Sampler's Rebble link added to the README (AR2-BAR-02, AR2-BAR-03, AR2-BAR-04, BG2-LUM2-04, BG-CDU-01).

### AGENTS.md for coding agents (2026-12-12; docs only)
- New `AGENTS.md`: a short entry point for AI coding agents, following the open AGENTS.md convention. It points to `PROJECT_CONTEXT.md`, the build and test commands and the store listings, and states the working rules. No code change.

### Double buzz on Bluetooth loss (2026-12-10; built 7/7, emulator only)
- **Bar Graph now double-buzzes when the phone disconnects**, like Radium and TallBoy, with a switch in a new Alerts section ("Buzz on Bluetooth loss", on by default, every watch), at Sterling's word: "Let's give them all the same double buzz on BT loss. (Maybe that should be an option?)" Skipped during Quiet Time. The face draws nothing for the connection; the buzz is the whole alert. New appKey `BtBuzz` (17), appended to the saved settings (`BtBuzz`); older saved settings load with it on. The buzz itself can't be felt in the emulator: check it on the wrist.

### Settings kit 7 (2026-12-10)
- The shared settings kit renames the "Light left" info line to "Day/night left". Bar Graph has no info lines, so its page is unchanged; the kit is kept identical across the faces.

### Settings kit 6 (2026-12-10)
- The shared settings kit now heads each info line group with a greyed line. Bar Graph has no info lines, so its page is unchanged; the kit is kept identical across the faces.

### The face builds itself when it opens (2026-12-10; built 7/7, emulator only)
- **A short launch animation**, the design Sterling previewed and approved on Dec 7 ("build from the bottom"): the graduations climb from the bottom for half a second, the bars rise into place from 0.3 s, and the whole thing lasts 1.1 s. The first frame shows only the date, with no 00s (Sterling, Dec 8).
- **It respects "Show unfilled bars" and "Show tips":** the unfilled track rises with the scale, and each tip rides the top of its rising bar at its finished height. Frames are placed by the clock, so a slow draw drops a frame instead of stretching the animation, the same way Radium's launch works.

### Colors that don't apply are hidden (2026-12-09; page script tested in jsdom)
- **Tip colors hide while "Show tips" is off, and unfilled-bar colors while "Show unfilled bars" is off**, at Sterling's word: "options that are not relevant for a particular face should be hidden". The colors keep their values and are still saved.

### 12/24 hours from the watch (2026-12-09; built 7/7, emulator only)
- **The hour bar follows the watch's own 12/24-hour setting**, like every face, at Sterling's word: "via watch setting (not face setting)". The "24-hour bar" switch is gone from the settings page and its appKey (`Show24h`, 12) is retired; its place in the saved settings stays, unused, so nothing else moves.

### Unfilled bars and tips are two switches (2026-12-09; built 7/7, emulator only)
- **"Track and tip" is now two switches**, at Sterling's word, like Radium's separate pace and battery switches: "Show unfilled bars" draws the unfilled part of each bar in its dim color, and "Show tips" picks out the current hour and minute. Both are off by default, the classic look. Black and white watches show only the unfilled-track switch, since a tip can't show in two colors. New appKey `ShowTips` (16), appended to the saved settings; anyone who had "Track and tip" on keeps both.
- **Tips are the digit color** in every preset, the same lighter shade as the digits and lines. The two exceptions are Classic (white digits on a white bar, so the tip is light gray) and Volt's minute bar (pale yellow on yellow barely shows, so the tip is darker).

### Lines match the digits (2026-12-09; built 7/7, emulator only)
- **Graduation lines take each bar's lighter digit color** instead of the bar color, in every preset and the Fire & Ice default (#ffaa55 and #aaffff), at Sterling's word. The scale now reads as one with its numbers and the bar stands out against it. "Cut lines into filled bars" still cuts lines inside a fill in the background color, and black and white watches are unchanged. The line colors are still their own settings, so anyone can set them back to the bar colors.

### Lighter digits, matched tips, Fire & Ice default (2026-12-09; built 7/7, emulator only)
- **Digits a shade lighter than their bars** in every preset (darker on light themes), at Sterling's word. Fire & Ice: #ffaa55 over the red-orange bar, #aaffff over the cyan one.
- **Tips match their own bar:** with "Track and tip" on, each bar's tip is that same lighter shade instead of one gray (or white or black) shared by both, which looked like an error. The hour and minute tips stay separate settings, as before.
- **Fire & Ice is Bar Graph's default colors** on color watches, on the watch and the settings page alike. "Track and tip" stays off, so a first install shows plain red-orange and cyan bars. Classic white on black is still a preset. Black and white watches are unchanged. Saved settings carry over, so only new installs (or a reset) see the new default.

### Minute tip marks the latest minute (2026-12-09; built, emulator only)
- **The minute tip is now one minute tall.** With "Track and tip" on, the tip on the minute bar used to run from the top of the fill down to the last 5-minute line, so at :28 it covered three minutes (Sterling spotted it). It now runs down to where the fill stood a minute ago, the same way the hour tip marks only the latest hour.

### Settings page keyboard use, kit 4 (2026-12-09; page script parsed, not browser-tested)
- **Every color control works from a keyboard:** presets, row swatches, fold rows and the 64 palette cells are now focusable buttons with labels. Enter or Space picks, Escape closes the picker, and focus goes back to the swatch that opened it. Fold rows report open or closed (BG2-LUM-02, C11).

### Fire & Ice preset (2026-12-09; built 7/7, page script tested)
- **Fire & Ice replaces Prism** as the last preset in the Special row, at Sterling's request: orange hours and amber battery against cyan minutes and blue steps, white time, no purple. Prism was already red against cyan, so the two were merged into one. A preset only fills in colors, so anyone using Prism keeps their colors.

### Hour lines and "Cut lines into filled bars" (2026-12-09; built 7/7, emulator only)
- **The fill no longer covers the line it has reached.** A finished hour used to cover its own top line, so the fill looked a pixel taller than its slot and spilled past the line (Sterling, from his emery and gabbro screenshots). The fill and the tip now take only the rows between that line and the 00 line, so the line stays lit across the top of the fill, on both bars and every platform.
- **"Cut lines into filled bars"** (color watches, Style section, on by default): on is the classic look, lines inside a fill cut in the background color; off keeps every line in its own line color from end to end. Black & white watches always cut and don't show the switch. New appKey `CutLines` (15), appended to the saved settings, so existing settings carry over.
- Checked: `node tests/pkjs.test.js` (new cases for the switch); emulator shots on emery and gabbro at 10:28, on and off.

### Cleanups (2026-12-09; emulator only)
- **No health permission:** `health` dropped from `appinfo.json`. Nothing has used it since the steps ring was removed in April 2026, and Sterling doesn't want the face asking for anything it doesn't need.
- **Saved settings size check:** `prv_load_settings()` reads only the two sizes this face has ever written (the current struct, and the one before the tip colors). A record of any other size is ignored and the defaults stay, instead of being read as stray colors.

### Docs pass, settings kit v3 (2026-12-09)
- **Docs brought current:** internal version v2.28, round Quick View squishes (since 2026-12-04), the settings kit shared by four faces, 12 color slots and the hour-bar wording in the store listing, and the known-issues list in `PROJECT_CONTEXT.md` (fixed items removed, open ones kept).
- **Settings kit v3** (shared with Radium 2, TallBoy and Monogram): a platform the page doesn't recognize is no longer offered heart rate; it is still offered color. Bar Graph shows no heart rate, so its page is unchanged.

### Settings robustness (2026-12-09; built 7/7, emulator only)
- **Fewer flash writes:** the phone resends the saved settings every time the face starts, and the watch used to write them to flash each time. It now writes only when a value actually changed.
- **Bad values are ignored:** a setting that isn't a real color or a true/false (damaged phone storage) is no longer read as "on" or sent; the last good value stays. A stored value can't break the settings page's script either.
- **Dropped messages are logged** instead of vanishing silently.
- Checked: `node tests/pkjs.test.js` covers the new cases; basalt emulator applies a new background, ignores a repeat, and switches back.

### Cleanup (2026-12-09)
- Removed the `pebble-autoconfig` submodule. Cameron added it in March 2014 for the original build's settings page; its Google Code address died with Google Code, nothing in the 2026 code uses it, and a recursive clone stalled on it. The 2014 code stays in git history.

### Design calls (2026-12-07)
- **Tips:** each preset's tips now share one color for both bars, and must stand 1.8:1 apart from the fill (was 1.3:1, which let white tips through on bright green and cyan, where they were hard to see). Sapphire, Ocean, Neon and Prism take the closest of the four candidates; Custom colors still sets each tip by hand.
- **24-hour bar:** with nothing saved, the watch starts from its own 12/24-hour setting and the settings page from the phone's clock (before, always 12-hour). Once saved, the toggle wins.
- **Black & white theme:** two radios, White on black / Black on white, as on the sibling faces. Same setting underneath.
- **Settings page contrast:** black text on the teal accent (Save button, selected controls) and lighter helper text.
- Built for all seven platforms with SDK 4.47.3; `node tests/pkjs.test.js` passes. Not yet checked on a phone or a watch.

### Colors: the shared presets and a "Track and tip" style (2026-12-04, internal v2.28)
- **Presets:** the 32 color schemes every face now shares (from the settings kit, version 2), in four rows of eight in spectrum order: Dark, Light, Color and Special. Classic (white on black, the 2013 look) is in the Dark row and stays the default. The old Bar Graph-only presets are gone.
- **Track and tip:** a new switch on every watch, off by default (the classic look). On a color watch it draws the unfilled part of each bar in its dim color and the top block of each fill (the current hour, the current five minutes) in a tip color, so "now" stands out. On a black & white watch it is the gray unfilled track, as before. Two new colors, Hour tip and Minute tip (appKeys 13 and 14), under "Tips" in the color tree.
- **Unfilled colors only show with the switch on.** Before, a color watch drew the unfilled track whenever its color differed from the background; saved looks with a visible track need the switch turned on once.
- Saved watch settings carry over: the two tip colors were added at the end of the saved settings, so the watch keeps everything else.
- Built for all seven platforms with SDK 4.47.3; `node tests/pkjs.test.js` passes; checked in the emulator (default look on all seven, the track-and-tip style in 12- and 24-hour mode, every preset on basalt). Not yet tried on a phone or a watch.

### Quick View on round screens (2026-12-04)
- Round screens now squish the bars above the Quick View peek, the same way rectangular screens have since 2026-12-03: the bar tops and widths stay put, the slots shrink and sit just above the peek, the labels thin to every other line and the date is hidden. Checked in the emulator on gabbro (12- and 24-hour) and basalt; the chalk emulator shows no peek. Full-screen layouts are unchanged. Not yet tried on a watch.

### Sibling settings page (2026-12-04)
- The settings page is built on `src/pkjs/settings_kit.js`, the kit Radium 2 and TallBoy share, so the three pages have the same layout, controls and color picker, each in its own theme. Same sections and presets as before; "General" is now "Time", and the black & white Invert switch reads "Black on white".
- Saved settings and what the page sends are unchanged (checked against the old page over 24 cases). Built for all seven platforms with SDK 4.47.3; `node tests/pkjs.test.js` passes. Not yet opened on a phone.

### Timeline Quick View (2026-12-03)
- On rectangular screens the bars now squish into the space above the Quick View peek instead of being covered: the bar tops stay put, the slots shrink, the labels thin to every other line and the date is hidden while the peek is up. Round screens are unchanged (the peek covers the face). Built for all seven platforms with SDK 4.47.3.

### License (2026-12-03)
- Added `LICENSE`: the code is GPL-3.0-or-later. Images and written material are CC BY-SA 4.0. Details in the README's "License" section. This replaces the README's earlier "MIT" line, which had no license file behind it.

Fixes after the portfolio review, 2026-12-03. Built for all seven platforms with SDK 4.47.3.

- **New app ID:** Bar Graph 2 now has its own UUID (`7877d44d-…`) instead of the 2014 Bar Graph's, so it installs as a separate app (`16bc8ce`). Test installs lose their phone-side saved settings once.
- **Fix:** a damaged saved-settings value on the phone no longer stops settings being resent at launch; added `tests/pkjs.test.js` (`0854ca6`).
- **Assets:** removed the 2014 menu icon (`resources/images/menu_icon.png`), which nothing used; Sterling's 2026 icons stay.
- **Assets:** removed the 2013 background bitmap (`resources/images/face.png`: the original face's labels and tick lines, which Sterling drew and the 2013 app drew its bars over). Nothing in the current build used it; it stays in git history.
- **Docs:** fresh emulator captures of the current build, one per platform, in `docs/images/` (indexed in its README).

Handoff pass, 2026-12-03. No change to what the face shows or does. Checked with GCC against a stub Pebble header for all seven platforms at the time; built with the Pebble SDK (7/7, SDK 4.47.3) later the same day.

- **Comments:** every source file now opens with a header explaining what it does and how it fits; constants carry their units and reasons; per-platform branches say which watch they serve (`7dc4665`).
- **Cleanup** (`21faaf1`):
  - removed the unused Arial font code path (`USE_SYSTEM_FONTS`, custom font load and unload);
  - removed the unused constant `V1_BAR_TOP`;
  - moved `draw_bar_borders()` into the rectangular-only code, so round builds no longer warn that it is unused;
  - deleted `resources/fonts/arial.ttf`, which was never used by the current build and is a commercially licensed font file.
- **Docs:** `docs/images/` captures stored as JPEG renamed from `.png` to `.jpg`; this changelog added; `PROJECT_CONTEXT.md`, `README.md` and `STORE_LISTING.md` brought up to date; an unused glyph-width diagnostic kept in `docs/wip/`.

## 2026-12-02/03 — build and assets

- Build script replaced with the standard form current Pebble SDKs need (`96ada87`).
- Menu icons restored: two icons had been stored as base64 text (`4fde4fb`).
- Development captures added in `docs/images/` with an index (`0732b7e`).

## v2.27 — 2026-10-16

- Digits back to bold for both hours and minutes, after a side-by-side test with regular-weight minutes.
- Horizontal layout derived from one unit on every screen: margin, digits, space, nub, bar and centre gap are set by the unit (12 px on 144×168 and chalk, 14 px on emery and gabbro); the bars take the rest. 144×168 bars are 31 px (were 30); emery bars 51 px (were 41).
- Round screens: digits in a centre column sized by the same unit; bar width set by the top line's outer tick (`ROUND_TOP_TICK_HALVES`, currently 0).

## v2.24 — 2026-10-12

- At 12 o'clock the hour bar is full (it was empty).

## v2.23 — 2026-10-11

- Color model: ten colors (background, date, hour and minute digits, lines, filled and unfilled bars), Invert and a gray unfilled track on black-and-white watches, 12/24-hour setting. New message keys and a new settings storage key, so earlier settings reset to the defaults.
- New settings page modeled on Radium 2: 32 presets, a color tree with group colors, a 64-color palette picker.
- Date on aplite, basalt and diorite moved up 1 px.

## v2.13 – v2.22 — 2026-10-11

- System fonts replace Arial: Gothic 14 Bold digits (Gothic 18 Bold on emery and gabbro); Leco date on flint, emery and gabbro, Gothic elsewhere.
- Taller bars (11 px slots) and new margins on 144×168; hand-set emery layout; round layout with centre-column digits.
- All seven platforms approved for layout at v2.22.

## v2.12 — 2026-04-07

- 144×168 black-and-white layout locked to the 2013 geometry, with the separator rule and top and bottom borders.

## v2.1 – v2.2 — 2026-04-01

- Rewritten to match the 2013 face (no ring, no dim track); settings page made self-contained (no pebble-clay); CloudPebble fixes; label rendering fixed.

## March 2026

- First rebuild for all platforms (with a ring, dim tracks and edge-hugging bars, all later dropped).
