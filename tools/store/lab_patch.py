#!/usr/bin/env python3
"""
Make a throwaway "store lab" copy of a face for capturing store GIFs.

Run it on a COPY of the face (never on the repo itself). It changes the copy's
main .c file so the real animation code can be filmed frame by frame on the
emulator, whatever the emulator's speed:

  * The face's animation clock (time_ms) becomes a lab clock that moves only
    on an X-axis tap: one tap = one 33 ms frame.
  * A Y-axis tap is passed on as a real shake (for faces with a shake view).
  * The wall clock is frozen at 8:40 AM on the demo day (Wed Sep 30 2026) and
    minute ticks are switched off, so a slow capture never rolls to 8:41.
    The watch's time zone can come up an hour off (EST vs EDT), so the lab
    shifts its frozen moment until the watch's local clock reads 8:40.
  * If the face has a DEBUG_LAUNCH_TAP switch (Bar Graph 2), it is turned on;
    that face then advances its launch one frame per tap by itself, so no tap
    handler name is needed (pass "-").

Usage: lab_patch.py MAIN_C TAP_HANDLER_NAME_or_-
"""
import re
import sys

WALL = 1790772000   # 8:40 AM ET (EDT), Wed Sep 30 2026: the time every store shot shows

path, handler = sys.argv[1], sys.argv[2]
src = open(path).read()
inc = '#include <pebble.h>\n'
assert inc in src, 'no #include <pebble.h> in ' + path

LAB = inc + '''// ---- store GIF lab (throwaway copy only) ----
static int s_lab_ms = 0;
// The watch's time zone can come up an hour off, so shift the frozen moment
// until the local clock reads 8:40. Worked out once: localtime() on every
// frame starves the slow watches.
static time_t lab_base(void) {
  static time_t base = 0;
  if (!base) { time_t t = %d; struct tm *lt = localtime(&t); base = t + (8 - lt->tm_hour) * 3600; }
  return base;
}
static uint16_t lab_time_ms(time_t *tloc, uint16_t *out_ms) {
  if (tloc) *tloc = (time_t)(lab_base() + s_lab_ms / 1000);
  if (out_ms) *out_ms = (uint16_t)(s_lab_ms %% 1000);
  return (uint16_t)(s_lab_ms %% 1000);
}
static time_t lab_wall(time_t *tloc) { if (tloc) *tloc = lab_base(); return lab_base(); }
#define time_ms(a, b) lab_time_ms(a, b)
#define time(a) lab_wall(a)
#define tick_timer_service_subscribe(u, h) do { (void)(u); (void)(h); } while (0)
// ---- end store GIF lab ----
''' % WALL
src = src.replace(inc, LAB, 1)

# Bar Graph 2 style: a built-in switch that steps the launch on each tap.
src, n = re.subn(r'#define DEBUG_LAUNCH_TAP 0', '#define DEBUG_LAUNCH_TAP 1', src)
if n:
    print('DEBUG_LAUNCH_TAP switched on')

if handler != '-':
    sig = 'static void %s(AccelAxisType axis, int32_t direction) {\n' % handler
    assert src.count(sig) == 1, 'tap handler not found: ' + sig
    src = src.replace(sig, sig + '  if (axis != ACCEL_AXIS_Y) { s_lab_ms += 33; return; }'
                               '   // store lab: X = one frame, Y = a real shake\n')
open(path, 'w').write(src)
print('patched', path)
