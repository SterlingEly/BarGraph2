# Bar Graph — timeline

The full dated history of Bar Graph, from Sterling Ely's 2013 design to Bar Graph 2. Each line names where its date comes from. A date that isn't known is marked unknown rather than guessed. The README and PROJECT_CONTEXT carry the main milestones, and STORE_LISTING a short version.

## 2013–2014: the original

| Date | What happened | Where the date comes from |
|---|---|---|
| April 2013, on or before the 24th (exact day unknown) | **Design.** Sterling Ely posts "Watchface concept: Bar Graph" on the Pebble forums (thread 4872): time as two vertical bar graphs, hours on the left and minutes on the right, over a background he drew of hour and minute labels and tick lines. | Thread 4872 already existed when Cameron built the face (next two rows). Forum thread numbers around it date its post to about April 20–25, 2013, an estimate only. |
| Wed 24 April 2013 | **First build running.** Cameron MacFarland (distantcam) has Bar Graph running on a watch: his screenshot shows the face reading "Wed, Apr 24", with the hour bar at 10 and the minutes near 33. | The screenshot in `distantcam/pebble` (`bargraph/screenshot.png`). April 24, 2013 was a Wednesday. The image file itself carries no date. |
| 25 April 2013 | **First commit.** Cameron's "Created the bar graph project" in his collection repo `distantcam/pebble`. Its readme already says "From a design by Sterling B Ely on the pebble forums" and links the thread. The background image is Sterling's drawing. | Commit `87e04c0`, 2013-04-25 22:41 (+08:00). |
| 26 April 2013 | "Font change. New alignment of lines." | Next commit in `distantcam/pebble`. |
| 2 August 2013 | **Own repo.** Bar Graph moves to `distantcam/Watchface-BarGraph` ("Migrated from shared repo for cloudpebble"). This repository's history starts here. | Commit `b87c85c`. |
| 20 February 2014 | **Store release.** Cameron ports Bar Graph to Pebble SDK 2.0 and creates its Pebble App Store listing 28 minutes later. | Commit `0086906` "Upgraded to 2.0" (06:21 UTC) and the listing's app ID `5305a587b704cb4e7d0000e5`, whose embedded timestamp reads 06:49 UTC the same day. |
| 5 March 2014 | **v2.1.1:** a settings page with an invert option ("Added autoconfig", "Wired up invert config", and the hosted page "2.1 config" on the `gh-pages` branch). Cameron's last Bar Graph work. | Commits dated 2014-03-06 (+08:00), March 5 UTC; `gh-pages` commit `4d32184`. |
| unknown | How Bar Graph reached watches between April 2013 and the February 2014 store (side-loaded, a gallery, or not at all). | Not found. |
| 10 December 2015 | Sterling, presenting watchface design at the first Pebble LA meetup, uses Bar Graph as an example and judges his own 2013 face "not very glanceable!" | His talk's slides and speaker notes. |

## 2026: Bar Graph 2 (Sterling Ely and Claude)

| Date | What happened |
|---|---|
| 7 March 2026 | This repository forked from `distantcam/Watchface-BarGraph`; Cameron's seven commits are kept in its history. |
| 8 March 2026 | First rebuild ("v3.0" / "v2.1"): drawn geometry for all platforms, colors, dim tracks, a battery and steps ring, round layouts. |
| 1 April 2026 | Rewritten to match the 2013 face: the ring and dim tracks dropped (v2.1, v2.2). |
| 7 April 2026 | v2.12: the 144×168 layout locked to the 2013 geometry (bars at x 38 and 76, 10 px slots). |
| 11 October 2026 | v2.13–v2.23 in one day: slot sizes, fonts and the date placed screen by screen, the round layout with centre-column labels; **all platforms approved for layout** (v2.22); the color model and a Radium-style settings page with 32 presets (v2.23). |
| 3 December 2026 | Own app ID (it had reused Cameron's), a settings crash fixed, licenses chosen (GPL-3.0 code, CC BY-SA 4.0 images and docs). |
| 4 December 2026 | v2.28: the 32 presets shared with Radium 2 and TallBoy; optional track and tip style. |
| 9–10 December 2026 | Fire & Ice the default on color watches; "Show unfilled bars" and "Show tips" switches; the launch animation; a double buzz on Bluetooth loss. |
| 17 December 2026 | The day and date read "WED DEC 16" style, all caps with no comma, as on the other faces. |
| 21 December 2026 | First builds installed on a watch straight from the phone (build 2; build 1 was refused for a missing `resources` block). |
| 22–23 December 2026 | Builds 3–17: settings kit 8 and 9, unit-grid spacing on rect and round, "Digits in the center", Quick View holding the bar tops still, and a housekeeping pass before the store (build 17). Store screenshots and GIFs made from build 17. |
| 24 December 2026 | Build 18 (preview): a live preview of the face at the top of the settings page, for all seven watches. |
| 25 December 2026 | Store banners made for all seven watches. |
| 28 December 2026 | Builds 19–20 (previews): a longer, less overlapped launch, the climb 0–0.75 s and the bars 0.5–1.25 s, on a gentler ease-out, shared with Radium. |
| not yet | First store release of Bar Graph 2 (planned as v2.0). |

Build-by-build detail is in [PROJECT_CONTEXT.md](../PROJECT_CONTEXT.md) (build table and version history) and [CHANGELOG.md](../CHANGELOG.md).
