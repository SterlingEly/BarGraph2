# Store asset tools

Everything used to make Bar Graph 2's store assets for the v2.0 release (2027-01-01). The same tools serve the
other faces: copy this folder into the face's repo and adjust the few face-specific tables (named below).

The release steps that use these tools are in [`docs/RELEASING.md`](../../docs/RELEASING.md).

| File | What it makes |
|---|---|
| `lab_patch.py` | A throwaway "store lab" copy of the face: the animation clock steps one 33 ms frame per emulator tap, and the wall clock is frozen at 8:40 AM, Wed Sep 30 2026. |
| `capture.sh` | Films the lab copy on every watch in the emulator, frame by frame (calls `storecap.py`). |
| `storecap.py` | The frame grabber: taps, shakes, Quick View on/off, one screen dump per frame. |
| `levels.py` | Snaps the raw dumps to the watch's true colors (dumps scale with the backlight). **Always run it before composing.** |
| `compose_store.py` | One store GIF per watch, a still preview per watch, and an all-watches sheet. Face table: `HOLDS`, `SLUG`. |
| `settings_pages.js` | The face's real settings page, once per watch, saved as HTML (the live preview is inside it). |
| `themeshots.js` | Store stills in other looks, photographed from that live preview. Face table: `LOOKS`. |
| `banner.py` | One 720 x 320 banner per watch, from the default-look stills. |
| `mockup.py` | Drawn on-watch mockups. Tried for v2.0 and not used: the drawn watch cases didn't look right, so on-watch shots will be real photos. |

## Making the store GIFs

```
mkdir -p work && cd work
cp -r ../BarGraph2 BarGraph2               # a copy, never the repo
python3 ../BarGraph2/tools/store/lab_patch.py BarGraph2/src/main.c -
(cd BarGraph2 && pebble build)
FACE=BarGraph2 STEPS="L42 Q1 Q0" KEEPLIT=1 ../BarGraph2/tools/store/capture.sh
for p in aplite basalt chalk diorite emery flint gabbro; do
  python3 ../BarGraph2/tools/store/levels.py out/frames/BarGraph2-$p $p
done
python3 ../BarGraph2/tools/store/compose_store.py BarGraph2 OUT_DIR
```

For TallBoy and Radium 2, pass the face's tap handler name to `lab_patch.py` (they have no `DEBUG_LAUNCH_TAP`),
use their `STEPS` from `capture.sh`, and set `TAPWAIT=0.5` (TallBoy) or `0.8` (Radium on the big color watches).

### The store GIF rule (Sterling, 2027-01-01)

"We want store gifs to survive being reduce[d] to being non animated, so they should start with 1 frame of the end
state, then do the intro animation, then hold for a while before repeating. (And in the case of Tallboy and
radium, also cycle into info views)"

`compose_store.py` does this: frame 1 is the finished face (a still render of the GIF shows the face, not a black
screen), then a short black, the launch, a hold on the face, then each shake or Quick View change with a hold, and
the last frame is the same image as the first. Check every GIF before uploading: it decodes, frame 1 equals the
last frame, and the time reads 8:40 on every watch. Decode GIFs in order when checking; Pillow's random seek can
misdraw these files.

### Capture lessons

- Color screen dumps scale with the backlight: always use `KEEPLIT=1` for color captures, then `levels.py`.
- The basalt dump comes out 148 x 172: crop it to 144 x 168 (box 2, 2, 146, 170) before uploading.
- Check each GIF's clock: one capture came up in 24-hour time (the time-format command was missed); recapture it.
- `pebble wipe` only touches running emulators; `capture.sh` clears each platform's saved emulator state itself.
- On basalt a second install of the same app fails: boot the emulator with another face first (`BOOT_PBW`).
- Classic (aplite) and Round (chalk) show no Quick View in the emulator, so their GIFs skip that phase.

## Making the stills in other looks

```
node tools/store/settings_pages.js . PAGES_DIR      # after `pebble build`
npm install --prefix tools/store                    # once, for headless Chromium
for p in aplite basalt chalk diorite emery flint gabbro; do
  NODE_PATH=tools/store/node_modules node tools/store/themeshots.js $p PAGES_DIR OUT_DIR
done
```

The stills are pixel-identical to the emulator's (checked for v2.0: the Round 2 Teal still matched exactly).

## Making the banners

```
python3 tools/store/banner.py SHOTS_DIR OUT_DIR     # reads bargraph-<plat>-preview.png from compose_store.py
```

Show the banner set to Sterling before it goes on a listing.
