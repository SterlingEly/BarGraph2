#!/usr/bin/env python3
"""
On-watch mockups for the Bar Graph 2 store listing.

Draws a real emulator screenshot onto a rendered watch, so the listing can
show the face "on a watch" without a photo shoot. Two watches are drawn:

  * Pebble Time 2  (emery, 200 x 228 rectangular screen)
  * Pebble Round 2 (gabbro, 260 x 260 round screen)

Everything is drawn here with Pillow and NumPy; no outside art is used.
The render is a stylised studio shot (steel case, black bezel, glass glare,
silicone strap, soft shadow), not a copy of any product photo, so always
compare it with the real watch before it goes on a listing.

How the screen is drawn:
  1. The screenshot is blown up with nearest-neighbour scaling so each watch
     pixel stays a crisp square, with a faint dark gap on its right and
     bottom edge (the pixel grid of a reflective memory LCD).
  2. The colours are toned the way a reflective screen shows them: a little
     less contrast and saturation, blacks lifted slightly.
  3. It is then scaled down with Lanczos to the final size, which smooths
     the edges without blurring the pixels together.

Usage:
  python3 tools/store/mockup.py SHOTS_DIR OUT_DIR
    SHOTS_DIR holds bargraph-emery-preview.png and bargraph-gabbro-preview.png
    OUT_DIR gets:
      mockup-bargraph-emery.png    one watch, square 1200 x 1200
      mockup-bargraph-gabbro.png   one watch, square 1200 x 1200
      mockup-bargraph-pair.png     both watches side by side, 2000 x 1125
      mockup-banner-<watch>.png    720 x 320 banner candidates
"""

import os
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont

SS = 2  # supersampling factor: everything is drawn 2x, then scaled down

# Colours (RGB)
BG_TOP = (24, 27, 32)        # studio backdrop, top
BG_BOTTOM = (8, 9, 11)       # studio backdrop, bottom
STEEL_LIGHT = (188, 192, 198)
STEEL_MID = (128, 132, 140)
STEEL_DARK = (62, 65, 71)
BEZEL = (10, 10, 12)         # black glass around the screen
STRAP = (34, 36, 40)         # black silicone strap


# ---------------------------------------------------------------------------
# Small helpers
# ---------------------------------------------------------------------------

def lerp(a, b, t):
    """Linear blend of two RGB tuples (t = 0 gives a, 1 gives b)."""
    return tuple(int(round(a[i] + (b[i] - a[i]) * t)) for i in range(3))


def vertical_gradient(w, h, top, bottom):
    """An RGB image that fades from `top` to `bottom`."""
    t = np.linspace(0.0, 1.0, h)[:, None, None]
    top = np.array(top, float)[None, None, :]
    bottom = np.array(bottom, float)[None, None, :]
    arr = top + (bottom - top) * t
    arr = np.repeat(arr, w, axis=1)
    return Image.fromarray(arr.clip(0, 255).astype(np.uint8), "RGB")


def steel_fill(w, h, seed=7):
    """
    Brushed steel: a diagonal light-to-dark gradient (light from the upper
    left) plus fine horizontal streaks, the grain of brushed metal.
    """
    yy, xx = np.mgrid[0:h, 0:w].astype(float)
    t = (xx / max(w, 1) * 0.35 + yy / max(h, 1) * 0.65)  # 0 at top-left
    light = np.array(STEEL_LIGHT, float)
    mid = np.array(STEEL_MID, float)
    dark = np.array(STEEL_DARK, float)
    # Two-stage ramp: light -> mid over the first half, mid -> dark after.
    t1 = np.clip(t * 2.0, 0, 1)[..., None]
    t2 = np.clip(t * 2.0 - 1.0, 0, 1)[..., None]
    arr = light + (mid - light) * t1
    arr = arr + (dark - mid) * t2
    # Brushed grain: fine horizontal lines, one random brightness per row,
    # gently varied along the row so it doesn't look printed.
    rng = np.random.default_rng(seed)
    rows = rng.normal(0.0, 1.0, (h, 1))
    along = 0.75 + 0.25 * np.sin(np.linspace(0, 3.0, w))[None, :]
    arr = arr + (rows * along * 5.0)[..., None]
    return Image.fromarray(arr.clip(0, 255).astype(np.uint8), "RGB")


def rounded_mask(w, h, box, radius):
    """An L-mode mask with one filled rounded rectangle."""
    m = Image.new("L", (w, h), 0)
    ImageDraw.Draw(m).rounded_rectangle(box, radius=radius, fill=255)
    return m


def ellipse_mask(w, h, box):
    """An L-mode mask with one filled ellipse."""
    m = Image.new("L", (w, h), 0)
    ImageDraw.Draw(m).ellipse(box, fill=255)
    return m


def paste_fill(canvas, fill, mask):
    """Paint `fill` (an image or an RGB tuple) onto `canvas` through `mask`."""
    if isinstance(fill, tuple):
        fill = Image.new("RGB", canvas.size, fill)
    canvas.paste(fill, (0, 0), mask)


def bevel(canvas, mask, width, light=(-0.6, -0.8), strength=70):
    """
    Give a flat shape a rounded, metallic edge.

    The outline `mask` is blurred by about `width` pixels; the slope of that
    blur points outwards near the edge and is flat in the middle, so it acts
    as a surface normal. Where the normal faces the light (upper left) the
    surface is brightened, where it faces away it is darkened. A narrow
    specular peak adds the sharp highlight that reads as polished steel.
    """
    m = np.asarray(mask.filter(ImageFilter.GaussianBlur(width)), float) / 255.0
    gy, gx = np.gradient(m)
    mag = np.sqrt(gx * gx + gy * gy) + 1e-6
    nx, ny = -gx / mag, -gy / mag                # unit normal, pointing outwards
    slope = np.clip(mag * width * 2.5, 0, 1)      # 0 on the flat top, 1 at the rim
    lx, ly = light
    facing = (nx * lx + ny * ly)                 # +1 faces the light, -1 away
    shade = facing * slope * strength
    spec = np.clip(facing, 0, 1) ** 10 * slope * 70
    inside = np.asarray(mask, float) / 255.0
    arr = np.asarray(canvas, float)
    arr = arr + ((shade + spec) * inside)[..., None]
    canvas.paste(Image.fromarray(arr.clip(0, 255).astype(np.uint8), "RGB"))


def shadow(canvas, mask, offset, blur, strength):
    """Darken `canvas` under a blurred, shifted copy of `mask` (a drop shadow)."""
    sh = Image.new("L", canvas.size, 0)
    sh.paste(mask, offset)
    sh = sh.filter(ImageFilter.GaussianBlur(blur))
    sh = sh.point(lambda v: int(v * strength))
    black = Image.new("RGB", canvas.size, (0, 0, 0))
    canvas.paste(black, (0, 0), sh)


# ---------------------------------------------------------------------------
# The screen
# ---------------------------------------------------------------------------

def render_screen(shot, out_w, out_h, round_mask=False):
    """
    Turn a watch screenshot into the picture that sits behind the glass.

    shot      : the emulator screenshot (RGB or RGBA), one pixel per watch pixel
    out_w/h   : size to draw it at, in canvas pixels
    round_mask: True for round watches (the corners of the shot are cut off)
    """
    shot = shot.convert("RGB")
    sw, sh = shot.size
    # Blow each watch pixel up to a k x k square, k large enough that the
    # final Lanczos step only ever shrinks.
    k = max(4, int(np.ceil(max(out_w / sw, out_h / sh))) * 2)
    big = np.asarray(shot.resize((sw * k, sh * k), Image.NEAREST), float)

    # Pixel grid: darken the last row and column of every k x k square.
    gap = max(1, k // 6)
    grid = np.ones((sh * k, sw * k), float)
    for i in range(gap):
        grid[:, k - 1 - i::k] *= 0.86
        grid[k - 1 - i::k, :] *= 0.86
    big = big * grid[..., None]

    # Reflective-screen tone: a little less contrast and saturation.
    grey = big.mean(axis=2, keepdims=True)
    big = grey + (big - grey) * 0.90        # 10% less saturation
    big = big * 0.90 + 12                   # lift the blacks, soften whites

    img = Image.fromarray(big.clip(0, 255).astype(np.uint8), "RGB")
    img = img.resize((out_w, out_h), Image.LANCZOS)
    if round_mask:
        m = ellipse_mask(out_w, out_h, (0, 0, out_w - 1, out_h - 1))
        back = Image.new("RGB", (out_w, out_h), BEZEL)
        back.paste(img, (0, 0), m)
        img = back
    return img


def glass_glare(canvas, mask, box):
    """
    A soft diagonal highlight across the glass (upper left to centre), the
    reflection of a studio light, clipped to the glass outline `mask`.
    """
    w, h = canvas.size
    x0, y0, x1, y1 = box
    yy, xx = np.mgrid[0:h, 0:w].astype(float)
    # Distance along the diagonal of the glass, 0 at its top-left corner.
    d = ((xx - x0) / max(x1 - x0, 1) + (yy - y0) / max(y1 - y0, 1)) / 2.0
    band = np.clip(1.0 - np.abs(d - 0.28) / 0.22, 0, 1) ** 1.6 * 0.16
    band += np.clip(0.18 - d, 0, 1) * 0.35          # brighter at the corner
    alpha = (band * 255).clip(0, 255).astype(np.uint8)
    a = Image.fromarray(alpha, "L")
    a = Image.fromarray((np.asarray(a, float) * (np.asarray(mask, float) / 255)).astype(np.uint8))
    white = Image.new("RGB", (w, h), (255, 255, 255))
    canvas.paste(white, (0, 0), a)


def strap(canvas, cx, top, bottom, width, fade_top=True, fade_bottom=True):
    """
    A black silicone strap running behind the case, with a soft highlight
    down its middle, fading into the backdrop at both ends.
    """
    w, h = canvas.size
    x0 = int(cx - width / 2)
    x1 = int(cx + width / 2)
    band = Image.new("RGB", (x1 - x0, bottom - top), STRAP)
    arr = np.asarray(band, float)
    xs = np.linspace(-1, 1, x1 - x0)
    # Rounded cross-section: lighter at the centre, darker at the edges.
    arr = arr + (1 - xs ** 2)[None, :, None] * 16
    # A thin raised rim along each edge of the strap catches the light.
    rim = np.exp(-((np.abs(xs) - 0.93) / 0.03) ** 2)
    arr = arr + rim[None, :, None] * 22
    band = Image.fromarray(arr.clip(0, 255).astype(np.uint8), "RGB")
    m = Image.new("L", band.size, 255)
    ma = np.asarray(m, float)
    n = band.size[1]
    ys = np.arange(n)
    fade = np.ones(n)
    f = int(n * 0.18)
    if fade_top:
        fade[:f] = np.linspace(0, 1, f)
    if fade_bottom:
        fade[-f:] = np.linspace(1, 0, f)
    ma = ma * fade[:, None]
    m = Image.fromarray(ma.astype(np.uint8), "L")
    rm = Image.new("L", band.size, 0)
    ImageDraw.Draw(rm).rounded_rectangle((0, 0, band.size[0] - 1, n - 1),
                                         radius=int(width * 0.12), fill=255)
    m = Image.fromarray((np.asarray(m, float) * np.asarray(rm, float) / 255).astype(np.uint8))
    canvas.paste(band, (x0, top), m)


def button(canvas, box, radius):
    """A side button: a small steel block with its own highlight."""
    w, h = canvas.size
    x0, y0, x1, y1 = [int(v) for v in box]
    fill = steel_fill(x1 - x0, y1 - y0, seed=x0 + y0)
    m = Image.new("L", fill.size, 0)
    ImageDraw.Draw(m).rounded_rectangle((0, 0, fill.size[0] - 1, fill.size[1] - 1),
                                        radius=radius, fill=255)
    canvas.paste(fill, (x0, y0), m)
    full = Image.new("L", canvas.size, 0)
    full.paste(m, (x0, y0))
    bevel(canvas, full, max(2, (x1 - x0) * 0.35), strength=70)


# ---------------------------------------------------------------------------
# The two watches
# ---------------------------------------------------------------------------

def draw_time2(canvas, cx, cy, screen_w, shot):
    """
    Pebble Time 2 (emery): a rounded-rectangle steel case, a black bezel
    around the 200 x 228 screen, one button on the left and three on the
    right. `screen_w` is the width of the screen in canvas pixels.
    """
    W, H = canvas.size
    screen_h = int(round(screen_w * 228 / 200))
    bez_x = int(screen_w * 0.10)          # black bezel left/right
    bez_y = int(screen_w * 0.16)          # black bezel top/bottom
    frame = int(screen_w * 0.055)         # steel frame width
    glass_w = screen_w + 2 * bez_x
    glass_h = screen_h + 2 * bez_y
    case_w = glass_w + 2 * frame
    case_h = glass_h + 2 * frame
    cx0 = int(cx - case_w / 2)
    cy0 = int(cy - case_h / 2)
    case_box = (cx0, cy0, cx0 + case_w, cy0 + case_h)
    case_r = int(case_w * 0.16)

    # Strap, behind everything.
    strap(canvas, cx, 0, H, int(case_w * 0.66))

    # Drop shadow of the case.
    case_mask = rounded_mask(W, H, case_box, case_r)
    shadow(canvas, case_mask, (0, int(case_h * 0.035)), case_w * 0.05, 0.75)

    # Buttons, drawn before the case so the case edge covers their inner end.
    bw = int(frame * 0.9)
    bh = int(case_h * 0.11)
    r = int(bw * 0.45)
    button(canvas, (cx0 - bw + 4, cy - bh * 1.2, cx0 + 8, cy - bh * 0.2), r)        # back
    for k in (-1.35, 0.0, 1.35):                                                    # up/select/down
        y = cy + k * bh * 1.15 - bh / 2
        button(canvas, (cx0 + case_w - 8, y, cx0 + case_w + bw - 4, y + bh), r)

    # Steel case, shaded so its edge reads as rounded polished metal.
    paste_fill(canvas, steel_fill(W, H), case_mask)
    bevel(canvas, case_mask, frame * 0.9)

    # Black glass.
    gx0 = cx0 + frame
    gy0 = cy0 + frame
    glass_box = (gx0, gy0, gx0 + glass_w, gy0 + glass_h)
    glass_mask = rounded_mask(W, H, glass_box, case_r - frame)
    paste_fill(canvas, BEZEL, glass_mask)

    # The screen.
    scr = render_screen(shot, screen_w, screen_h)
    canvas.paste(scr, (gx0 + bez_x, gy0 + bez_y))

    # Glare over the glass, and a thin dark line where glass meets steel.
    glass_glare(canvas, glass_mask, glass_box)
    line = glass_mask.filter(ImageFilter.FIND_EDGES).filter(ImageFilter.GaussianBlur(1.0))
    canvas.paste(Image.new("RGB", (W, H), (0, 0, 0)), (0, 0), line)
    return case_box


def draw_round2(canvas, cx, cy, screen_d, shot):
    """
    Pebble Round 2 (gabbro): a round steel case, a thin black bezel around
    the 260 x 260 round screen, one button on the left and three on the
    right. `screen_d` is the screen diameter in canvas pixels.
    """
    W, H = canvas.size
    bez = int(screen_d * 0.055)           # black ring around the screen
    frame = int(screen_d * 0.07)          # steel ring
    glass_d = screen_d + 2 * bez
    case_d = glass_d + 2 * frame
    r = case_d / 2
    case_box = (int(cx - r), int(cy - r), int(cx + r), int(cy + r))

    strap(canvas, cx, 0, H, int(case_d * 0.50))

    case_mask = ellipse_mask(W, H, case_box)
    # Lugs: four slim horns (two above, two below) that hold the strap pins.
    strap_w = int(case_d * 0.52)
    horn_w = int(case_d * 0.06)
    horn_h = int(case_d * 0.085)
    lug_mask = Image.new("L", (W, H), 0)
    d = ImageDraw.Draw(lug_mask)
    for side in (-1, 1):                         # left and right horn
        hx = cx + side * (strap_w / 2 + horn_w * 0.35)
        for vert in (-1, 1):                     # top and bottom
            y_far = cy + vert * (r * 0.86 + horn_h)
            y_near = cy + vert * r * 0.75
            y0, y1 = sorted((y_far, y_near))
            d.rounded_rectangle((hx - horn_w / 2, y0, hx + horn_w / 2, y1),
                                radius=horn_w // 2, fill=255)
    body_mask = Image.fromarray(np.maximum(np.asarray(case_mask), np.asarray(lug_mask)))
    shadow(canvas, body_mask, (0, int(case_d * 0.035)), case_d * 0.05, 0.75)

    # Buttons at about 8 o'clock (back) and 2, 3 and 4 o'clock (right side).
    bw = int(frame * 0.85)
    bh = int(case_d * 0.085)
    rr = int(bw * 0.45)
    button(canvas, (cx - r - bw + 6, cy - bh * 1.6, cx - r + 10, cy - bh * 0.6), rr)
    for k in (-1.3, 0.0, 1.3):
        y = cy + k * bh * 1.2 - bh / 2
        # Sit each button on the circle: x of the rim at that height.
        xr = cx + np.sqrt(max(r * r - (y + bh / 2 - cy) ** 2, 0))
        button(canvas, (xr - 10, y, xr + bw - 6, y + bh), rr)

    paste_fill(canvas, steel_fill(W, H), body_mask)
    bevel(canvas, body_mask, frame * 0.9)

    gr = glass_d / 2
    glass_box = (int(cx - gr), int(cy - gr), int(cx + gr), int(cy + gr))
    glass_mask = ellipse_mask(W, H, glass_box)
    paste_fill(canvas, BEZEL, glass_mask)

    scr = render_screen(shot, screen_d, screen_d, round_mask=True)
    sm = ellipse_mask(screen_d, screen_d, (0, 0, screen_d - 1, screen_d - 1))
    canvas.paste(scr, (int(cx - screen_d / 2), int(cy - screen_d / 2)), sm)

    glass_glare(canvas, glass_mask, glass_box)
    line = glass_mask.filter(ImageFilter.FIND_EDGES).filter(ImageFilter.GaussianBlur(1.0))
    canvas.paste(Image.new("RGB", (W, H), (0, 0, 0)), (0, 0), line)
    return case_box


# ---------------------------------------------------------------------------
# Scenes
# ---------------------------------------------------------------------------

def backdrop(w, h):
    """Dark studio backdrop with a soft pool of light behind the watch."""
    bg = vertical_gradient(w, h, BG_TOP, BG_BOTTOM)
    arr = np.asarray(bg, float)
    yy, xx = np.mgrid[0:h, 0:w].astype(float)
    d = np.sqrt(((xx - w / 2) / (w * 0.55)) ** 2 + ((yy - h * 0.45) / (h * 0.55)) ** 2)
    arr = arr + np.clip(1 - d, 0, 1)[..., None] ** 2 * 18
    return Image.fromarray(arr.clip(0, 255).astype(np.uint8), "RGB")


def finish(canvas, w, h):
    """Scale the supersampled canvas down to its final size."""
    return canvas.resize((w, h), Image.LANCZOS)


def single(shot, kind, size=1200):
    """One watch, centred on a square canvas."""
    W = H = size * SS
    c = backdrop(W, H)
    if kind == "emery":
        draw_time2(c, W / 2, H / 2, int(W * 0.40), shot)
    else:
        draw_round2(c, W / 2, H / 2, int(W * 0.50), shot)
    return finish(c, size, size)


def pair(shot_emery, shot_gabbro, w=2000, h=1125):
    """Both hero watches side by side."""
    W, H = w * SS, h * SS
    c = backdrop(W, H)
    draw_time2(c, W * 0.31, H * 0.5, int(H * 0.44), shot_emery)
    draw_round2(c, W * 0.69, H * 0.5, int(H * 0.50), shot_gabbro)
    return finish(c, w, h)


def banner(shot, kind, font_bold, font_reg, hour_rgb, min_rgb):
    """
    A 720 x 320 banner candidate: title and tagline on the left, the watch
    on the right, cropped by the banner edges like a close-up.
    """
    w, h = 720, 320
    W, H = w * SS, h * SS
    c = backdrop(W, H)
    if kind == "emery":
        draw_time2(c, W * 0.76, H * 0.52, int(H * 0.60), shot)
    else:
        draw_round2(c, W * 0.76, H * 0.50, int(H * 0.74), shot)
    d = ImageDraw.Draw(c)
    fb = ImageFont.truetype(font_bold, 60 * SS)
    fs = ImageFont.truetype(font_bold, 33 * SS)
    fr = ImageFont.truetype(font_reg, 19 * SS)
    x = 40 * SS
    y = 100 * SS
    d.text((x, y), "Bar Graph", font=fb, fill=(255, 240, 232))
    tw = d.textlength("Bar Graph", font=fb)
    d.text((x + tw + 6 * SS, y - 6 * SS), "2", font=fs, fill=min_rgb)
    d.text((x + 2 * SS, y + 88 * SS), "Read the time like a chart,", font=fr, fill=(200, 236, 236))
    d.text((x + 2 * SS, y + 114 * SS), "on every Pebble", font=fr, fill=(200, 236, 236))
    return finish(c, w, h)


def main():
    if len(sys.argv) != 3:
        print(__doc__)
        sys.exit(1)
    shots, out = sys.argv[1], sys.argv[2]
    os.makedirs(out, exist_ok=True)
    emery = Image.open(os.path.join(shots, "bargraph-emery-preview.png"))
    gabbro = Image.open(os.path.join(shots, "bargraph-gabbro-preview.png"))
    single(emery, "emery").save(os.path.join(out, "mockup-bargraph-emery.png"))
    single(gabbro, "gabbro").save(os.path.join(out, "mockup-bargraph-gabbro.png"))
    pair(emery, gabbro).save(os.path.join(out, "mockup-bargraph-pair.png"))
    fb = "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"
    fr = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"
    for kind, shot in (("emery", emery), ("gabbro", gabbro)):
        banner(shot, kind, fb, fr, (255, 85, 0), (0, 255, 255)).save(
            os.path.join(out, "mockup-banner-%s.png" % kind))
    print("wrote", out)


if __name__ == "__main__":
    main()
