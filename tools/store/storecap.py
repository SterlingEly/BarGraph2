#!/usr/bin/env python3
"""Store GIF capture (run with pebble-tool's own Python, after `pebble install`).
SCRIPT is a list of steps: "L128" = the launch, frame 0 then 127 X-axis taps (one 33 ms lab frame each), "S" = a
Y-axis tap (a real shake), then "T40" = 40 more X-axis frames, "Q1" / "Q0" = Quick View (the
timeline peek) on / off: its slide is the firmware's own animation on real time, so frames are grabbed as fast as
possible for QWAIT seconds and their times saved (segments.json's fourth field) for compose_store.py to resample. Each step's frames are saved as NNN.png in
OUT/frames/NAME, and segments.json records which frames belong to which step.
Usage: storecap.py NAME PLATFORM STEP [STEP...]"""
import json, os, socket, sys, time
from libpebble2.communication import PebbleConnection
from libpebble2.communication.transports.websocket import WebsocketTransport, MessageTargetPhone
from libpebble2.communication.transports.websocket.protocol import WebSocketRelayQemu
from libpebble2.communication.transports.qemu.protocol import QemuPacket, QemuTap, QemuButton, QemuTimelinePeek
from PIL import Image, ImageChops
# Seconds to wait after each X tap before the screenshot. Slow faces on the big color watches (Radium on emery and
# gabbro) need longer, or frames show the previous clock and the launch looks stalled.
TAPWAIT = float(os.environ.get('TAPWAIT', '0.25'))
name, plat, steps = sys.argv[1], sys.argv[2], sys.argv[3:]
FR = os.environ['CAP_OUT'] + '/frames/' + name
os.makedirs(FR, exist_ok=True)
import shutil
for f in os.listdir(FR):   # clear an earlier capture, raw/ included
    q = os.path.join(FR, f); shutil.rmtree(q) if os.path.isdir(q) else os.remove(q)
# pebble-tool writes the running emulator's ports here, keyed by platform and SDK version.
info = json.load(open('/tmp/pb-emulator.json'))[plat][os.environ.get('SDK_VERSION', '4.47.3')]
pc = PebbleConnection(WebsocketTransport('ws://localhost:%d/' % info['pypkjs']['port']))
pc.connect(); pc.run_async()
mon = socket.create_connection(('127.0.0.1', info['qemu']['monitor'])); time.sleep(0.3); mon.recv(65536)
mon.setblocking(False)
def send(obj):
    pk = QemuPacket(data=obj); pk.serialise()
    pc.transport.send_packet(WebSocketRelayQemu(protocol=pk.protocol, data=obj.serialise()), target=MessageTargetPhone())
def tap(axis): send(QemuTap(axis=axis, direction=1))
def button(state): send(QemuButton(state=state))
def grab(path, poll=0.05):
    ppm = path[:-4] + '.ppm'
    if os.path.exists(ppm): os.remove(ppm)
    mon.sendall(('screendump %s\n' % ppm).encode())
    for _ in range(int(3 / poll)):
        time.sleep(poll)
        try: mon.recv(65536)
        except BlockingIOError: pass
        if os.path.exists(ppm) and os.path.getsize(ppm) > 1000: break
    time.sleep(max(poll, 0.02))
    Image.open(ppm).convert('RGB').save(path); os.remove(ppm)
def on_menu(path):
    im = Image.open(path).convert('RGB'); w, h = im.size
    cyan = lambda c: c[0] < 100 and c[1] > 150 and c[2] > 150
    bar = cyan(im.getpixel((w // 2, 8))) or cyan(im.getpixel((w // 2, h // 2)))
    return bar and min(im.getpixel((w // 2, h * 3 // 4))) > 200
# KEEPLIT=1: a color screendump is scaled by the backlight, which fades a few seconds after the last button press,
# and the fade makes colors ambiguous (levels.py can't always tell #00AA00 from #00FF00). Back does nothing on a
# watchface but lights the screen, so press it before any frame that comes more than 1 s after the last press (basalt and chalk start fading at about 1.5 s).
KEEPLIT = os.environ.get('KEEPLIT') == '1'
lit_at = 0.0
def keep_lit():
    global lit_at
    if KEEPLIT and time.time() - lit_at > 1.0:
        button(QemuButton.Button.Back); time.sleep(0.1); button(0); time.sleep(0.5); lit_at = time.time()
n = 0; segs = []
def frame():
    global n
    keep_lit()
    grab('%s/%03d.png' % (FR, n)); n += 1
for st in steps:
    start = n
    if st[0] == 'L':
        # After an install the watch can sit on the Watchfaces menu (always after a wipe, and the check for its
        # colors misses on black and white and round watches). Back always leaves it for the face, and on the face
        # itself Back does nothing; the lab clock only moves on taps, so the launch still starts at frame 0.
        button(QemuButton.Button.Back); time.sleep(0.2); button(0); time.sleep(2.5)
        # Wait until the screen holds still for a second (an install's progress bar can still be up), max ~20 s.
        for _ in range(20):
            grab(FR + '/_a.png'); time.sleep(1.0); grab(FR + '/_b.png')
            if not ImageChops.difference(Image.open(FR + '/_a.png'), Image.open(FR + '/_b.png')).getbbox(): break
        os.remove(FR + '/_a.png'); os.remove(FR + '/_b.png')
        frame()
        for _ in range(int(st[1:]) - 1):
            tap(QemuTap.Axis.X); time.sleep(TAPWAIT); frame()
    elif st == 'S':
        tap(QemuTap.Axis.Y); time.sleep(0.6); frame()
    elif st[0] == 'Q':
        times = []; t0 = time.time()
        send(QemuTimelinePeek(enabled=(st[1] == '1')))
        while time.time() - t0 < float(os.environ.get('QWAIT', '1.2')):
            ts = time.time() - t0
            grab('%s/%03d.png' % (FR, n), poll=0.005); times.append(round(ts, 3)); n += 1
        segs.append([st, start, n, times]); continue
    elif st[0] == 'T':
        for _ in range(int(st[1:])):
            tap(QemuTap.Axis.X); time.sleep(TAPWAIT); frame()
    segs.append([st, start, n])
# A launch that never moves means the face didn't run (a failed install shows a static "Failed" screen): no
# segments.json, so run.sh retries.
a, b = segs[0][1], segs[0][2]
moves = sum(1 for i in range(a + 1, b) if ImageChops.difference(
    Image.open('%s/%03d.png' % (FR, i)), Image.open('%s/%03d.png' % (FR, i - 1))).getbbox())
if moves < 10:
    print(name, 'STATIC launch, not saved', flush=True); os._exit(1)
json.dump(segs, open(FR + '/segments.json', 'w'))
print(name, 'captured', n, 'frames', segs, flush=True)
os._exit(0)
