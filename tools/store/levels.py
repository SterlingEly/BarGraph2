#!/usr/bin/env python3
"""Snap raw screendumps to Pebble's true channel levels (0/85/170/255), in place. The dump is scaled by the
backlight brightness b, which differs by platform; find the b that explains every channel value, then snap.
Black and white watches are snapped to pure black and white. Usage: levels.py FRAME_DIR PLATFORM"""
import glob, sys
from PIL import Image
d, plat = sys.argv[1], sys.argv[2]
paths = sorted(glob.glob(d + '/*.png'))
# Keep the raw dumps once (in raw/), so a wrong guess here can be redone from the originals.
import os, shutil
if not os.path.isdir(d + '/raw'):
    os.makedirs(d + '/raw')
    for q in paths: shutil.copy(q, d + '/raw/')
else:
    for q in paths: shutil.copy(d + '/raw/' + os.path.basename(q), q)
if plat in ('aplite', 'diorite', 'flint'):
    for q in paths:
        Image.open(q).convert('RGB').point(lambda v: 255 if v > 40 else 0).save(q)
    sys.exit()
# The backlight can fade between frames, so fit b frame by frame. Among the b values that explain the frame
# equally well, take the brightest (a frame with one lone level then reads as lit, which it nearly always is).
def snap(q):
    im = Image.open(q).convert('RGB')
    hist = {}
    for v in im.tobytes():
        if v: hist[v] = hist.get(v, 0) + 1
    if not hist: return
    # Weigh each value by how many pixels carry it, so the few blended edge pixels of a round screen can't
    # outvote the real colors.
    def err(b): return sum(n * min(abs(v - b * L) for L in (85, 170, 255)) for v, n in hist.items())
    cands = [v / L for v in hist for L in (85, 170, 255) if 0.3 <= v / L <= 1.02]
    b = min(cands, key=lambda c: (err(c), -c))
    im.point(lambda v: min(255, 85 * round(v / (b * 85)))).save(q)
for q in paths: snap(q)
