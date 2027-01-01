#!/usr/bin/env python3
"""Builds the store GIFs from storecap.py's frames.
One GIF per watch: the finished end frame first (a still preview wherever the GIF isn't animated), black, the
launch, a hold on the face, then each shake or Quick View change with its transition and a hold. Quick View
(Sterling, 2026-12-12: "intro, plain, info mode, quick look, info mode, plain") is grabbed on real time, so its
frames are resampled onto the same 33 ms steps as the rest. The last frame is the same image as
the first, so the loop reads as one piece. Plus one sheet per face with all seven watches in step.
Usage: compose_store.py FACE OUT_DIR"""
import json, os, sys
from PIL import Image, ImageDraw, ImageFont
FACE, OUT = sys.argv[1], sys.argv[2]
# One hold per phase, in order. TallBoy: plain, info, Quick View, info, plain. Radium (Sterling, 2026-12-12): the launch
# ends with the info circle growing in right after the last lap, as on the watch; it holds 3 s, then a shake shows
# art mode for 3 s, end (Quick View dropped: it shows off less on Radium than on TallBoy or Bar Graph). Bar Graph has no shake: face, Quick View, face.
HOLDS = {'TallBoy': [3000, 3000, 3000, 2000, 1000], 'Radium2': [3000, 3000],
         'BarGraph2': [3000, 3000, 1000]}[FACE]
FRAME_MS = 33
SLUG = {'TallBoy': 'tallboy', 'Radium2': 'radium', 'BarGraph2': 'bargraph'}[FACE]
PREVIEW_MS, BLACK_MS = 40, 500
ORDER = [('aplite', 'Classic'), ('diorite', 'Pebble 2'), ('flint', 'Pebble 2 Duo'), ('basalt', 'Time'),
         ('emery', 'Time 2'), ('chalk', 'Round'), ('gabbro', 'Round 2')]
os.makedirs(OUT, exist_ok=True)

def phases(plat):
    # The launch is one phase; each shake starts a new one with the transition frames after it.
    d = 'out/frames/%s-%s' % (FACE, plat)
    segs = json.load(open(d + '/segments.json'))
    ims = [Image.open('%s/%03d.png' % (d, i)).convert('RGB') for i in range(segs[-1][2])]
    out = []
    for seg in segs:
        step, a, b = seg[:3]
        if step[0] in 'LSQ': out.append([])
        if step[0] == 'Q':   # real-time grabs: show, at each 33 ms step, the newest frame grabbed by then
            times, k = seg[3], 0
            for g in range(0, int(times[-1] * 1000) + 1, FRAME_MS):
                while k + 1 < len(times) and times[k + 1] * 1000 <= g: k += 1
                out[-1].append(ims[a + k])
        else:
            out[-1] += ims[a:b]
    for ph in out:   # a phase ends at its last change
        while len(ph) > 1 and ph[-1].tobytes() == ph[-2].tobytes(): ph.pop()
    assert len(out) == len(HOLDS), (plat, len(out))
    return out

def timeline(phs):
    # (image, ms) pairs: 30, 30, 40 ms averages the lab's 33 ms frame (GIF delays are in 10 ms steps).
    end = phs[-1][-1]
    seq = [(end, PREVIEW_MS), (Image.new('RGB', end.size, (0, 0, 0)), BLACK_MS)]
    prev = None
    for ph, hold in zip(phs, HOLDS):
        # The Classic (aplite) has no Quick View, so its Quick View phases change nothing: leave them out of its
        # own GIF rather than hold a still frame for twice as long (the all-watches sheet keeps them, in step).
        if prev is not None and all(im.tobytes() == prev for im in ph):
            continue
        prev = ph[-1].tobytes()
        for i, im in enumerate(ph):
            seq.append((im, hold if i == len(ph) - 1 else (30, 30, 40)[i % 3]))
    return seq

def save(seq, path):
    seq[0][0].save(path, save_all=True, append_images=[s[0] for s in seq[1:]],
                   duration=[s[1] for s in seq], loop=0, optimize=True, disposal=1)

all_phs = {}
for plat, _ in ORDER:
    all_phs[plat] = phases(plat)
    seq = timeline(all_phs[plat])
    p = '%s/%s-%s.gif' % (OUT, SLUG, plat)
    save(seq, p)
    seq[0][0].save('%s/%s-%s-preview.png' % (OUT, SLUG, plat))
    print(os.path.basename(p), len(seq), 'frames', os.path.getsize(p) // 1024, 'KB')

# The sheet: every watch on one clock, each phase padded to the longest watch's (an early one holds its frame).
GAP, LABEL_H, BG = 12, 18, (34, 34, 34)
sizes = [all_phs[p][0][0].size for p, _ in ORDER]
W = sum(w for w, _ in sizes) + GAP * (len(ORDER) + 1)
H = max(h for _, h in sizes) + LABEL_H + GAP * 2
font = ImageFont.load_default()
def canvas(pick):
    c = Image.new('RGB', (W, H), BG); dr = ImageDraw.Draw(c); x = GAP
    for (plat, name), im in zip(ORDER, pick):
        c.paste(im, (x, GAP + (H - LABEL_H - GAP * 2 - im.height) // 2))
        tw = dr.textlength(name, font=font)
        dr.text((x + (im.width - tw) / 2, H - GAP - LABEL_H + 4), name, fill=(200, 200, 200), font=font)
        x += im.width + GAP
    return c
ends = [all_phs[p][-1][-1] for p, _ in ORDER]
seq = [(canvas(ends), PREVIEW_MS), (canvas([Image.new('RGB', e.size, (0, 0, 0)) for e in ends]), BLACK_MS)]
for k, hold in enumerate(HOLDS):
    n = max(len(all_phs[p][k]) for p, _ in ORDER)
    for i in range(n):
        seq.append((canvas([all_phs[p][k][min(i, len(all_phs[p][k]) - 1)] for p, _ in ORDER]),
                    hold if i == n - 1 else (30, 30, 40)[i % 3]))
save(seq, '%s/%s-all-watches.gif' % (OUT, SLUG))
seq[0][0].save('%s/%s-all-watches-preview.png' % (OUT, SLUG))
print('%s-all-watches.gif' % SLUG, len(seq), 'frames', os.path.getsize('%s/%s-all-watches.gif' % (OUT, SLUG)) // 1024, 'KB')
