#!/bin/bash
# Store GIF capture for one face on every watch, frame by frame, in the emulator.
#
# Run from a work folder that holds a store-lab copy of the face (made with
# lab_patch.py and built with `pebble build`), e.g. ./BarGraph2/build/BarGraph2.pbw.
# Frames land in ./out/frames/<Face>-<platform>/; then run levels.py on each
# frame folder and compose_store.py to make the GIFs (see README.md).
#
#   FACE=BarGraph2 STEPS="L42 Q1 Q0" ./capture.sh
#
# Settings (environment):
#   FACE      folder and .pbw name of the lab copy (BarGraph2, TallBoy, Radium2)
#   STEPS     storecap.py script: L<n> launch frames, S shake, T<n> more frames,
#             Q1/Q0 Quick View on/off. Used so far:
#               TallBoy  "L28 S T50 Q1 Q0 S T50"   Radium2 "L128 S T15"   BarGraph2 "L42 Q1 Q0"
#   PLATS     watches to capture (default: all seven)
#   BOOT_PBW  another face's .pbw to boot each emulator with first, so the face
#             under test is installed only once (on basalt a second install of
#             the same app fails). Default: the face itself.
#   KEEPLIT=1 press Back every 2 s so the backlight never fades (color dumps
#             scale with it). Use it for every color capture.
#   TAPWAIT   seconds to wait after each frame tap (0.25; slow faces need 0.5-0.8)
#   NOWIPE=1  keep the emulators' saved state between platforms
#   PEBBLE_PY pebble-tool's own Python (storecap.py needs libpebble2)
#   SDK_DIR   the SDK's data folder (emulator flash lives in $SDK_DIR/<version>/<platform>)
set -u
: "${FACE:?set FACE}" "${STEPS:?set STEPS}"
export SDL_VIDEODRIVER=dummy TZ=America/New_York CAP_OUT=$PWD/out
PEBBLE_PY=${PEBBLE_PY:-$HOME/.local/share/uv/tools/pebble-tool/bin/python}
SDK_VERSION=${SDK_VERSION:-4.47.3}; export SDK_VERSION
SDK_DIR=${SDK_DIR:-$HOME/.local/share/pebble-sdk}
HERE=$(cd "$(dirname "$0")" && pwd)
T=1790772000   # 8:40 AM ET, Wed Sep 30 2026: the time every store shot shows
PBW=$FACE/build/$FACE.pbw
BOOT=${BOOT_PBW:-$PBW}

stop_emu() { pkill -9 -f qemu-pebble; pkill -f pypkjs; rm -f /tmp/pb-emulator.json; sleep 1; }

shot() {  # one platform
  local plat=$1
  stop_emu
  timeout 240 pebble install --emulator "$plat" "$BOOT" >/dev/null 2>&1
  timeout 60 pebble emu-set-timeline-quick-view off --emulator "$plat" >/dev/null 2>&1
  timeout 60 pebble emu-time-format --format 12h --emulator "$plat" >/dev/null 2>&1
  timeout 60 pebble emu-battery --percent 80 --emulator "$plat" >/dev/null 2>&1
  timeout 60 pebble emu-set-time $T --emulator "$plat" >/dev/null 2>&1
  # The install sometimes ends on the watch's "Failed" screen: try once more.
  timeout 240 pebble install --emulator "$plat" "$PBW" >/dev/null 2>&1 ||
    timeout 240 pebble install --emulator "$plat" "$PBW" >/dev/null 2>&1 || return
  sleep 2
  # shellcheck disable=SC2086  # STEPS is a list of words on purpose
  timeout 900 "$PEBBLE_PY" "$HERE/storecap.py" "$FACE-$plat" "$plat" $STEPS 2>&1 | tail -1
}

for p in ${PLATS:-aplite basalt chalk diorite emery flint gabbro}; do
  stop_emu
  # `pebble wipe` only touches running emulators, so clear this platform's saved
  # emulator state directly (a corrupt flash makes pypkjs refuse connections).
  # The path is spelled out in full; the platform name comes from the fixed list above.
  if [ -z "${NOWIPE:-}" ] && [ -n "$SDK_DIR" ] && [ -d "$SDK_DIR/$SDK_VERSION" ]; then
    case $p in aplite|basalt|chalk|diorite|emery|flint|gabbro)
      rm -r -- "$SDK_DIR/$SDK_VERSION/$p" 2>/dev/null ;;
    esac
  fi
  for i in 1 2 3; do   # the emulator sometimes doesn't come up after a wipe
    shot "$p"
    [ -f "out/frames/$FACE-$p/segments.json" ] && break
    echo "retry $FACE-$p"
  done
done
stop_emu
echo ALLDONE
