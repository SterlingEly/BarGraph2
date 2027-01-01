#!/usr/bin/env python3
"""
Store banners for Bar Graph 2 (720 x 320, one per watch).

Both app stores show a 720 x 320 banner at the top of the listing. Rebble
takes one banner for the whole app; the Pebble store takes one per watch.
This script makes all seven, in the same spirit as Radium 2's banner
(Radium2 repo, assets/banner.py): a black field, a huge blurred copy of the
face glowing behind everything, the real face sharp on the right, and a
glowing title with a raised "2" on the left.

Everything drawn here comes from the face itself: the sharp face is a real
emulator screenshot of the build, and the glow behind it is the same
screenshot, blown up and blurred. So each watch's banner shows that watch's
own layout and default colors, and nothing in the art is made up.

Usage:
    python3 tools/store/banner.py SHOTS_DIR OUT_DIR

SHOTS_DIR holds one screenshot per watch, named bargraph-<platform>-preview.png
(the last frame of the store GIF: the default look at 8:40). OUT_DIR gets
banner-bargraph-<platform>.png for each platform found.

Needs Pillow and the DejaVu fonts (Debian/Ubuntu: fonts-dejavu-core).
"""

import os
import sys

from PIL import Image, ImageDraw, ImageFilter, ImageFont

W, H = 720, 320                     # the size both stores require

FONT_BOLD = "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"
FONT_BOOK = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"

TAGLINE = "Read the time like a chart, on every Pebble"

# Each watch: which shape it is, and the two accent colors of its default
# look. On color watches the default is Fire & Ice (orange hours, cyan
# minutes); the black-and-white watches glow in plain white and grey.
PLATFORMS = {
    #  name      round   hour color        minute color
    "aplite":  (False, (235, 235, 235), (170, 170, 170)),
    "basalt":  (False, (255, 85, 0),    (0, 255, 255)),
    "chalk":   (True,  (255, 85, 0),    (0, 255, 255)),
    "diorite": (False, (235, 235, 235), (170, 170, 170)),
    "emery":   (False, (255, 85, 0),    (0, 255, 255)),
    "flint":   (False, (235, 235, 235), (170, 170, 170)),
    "gabbro":  (True,  (255, 85, 0),    (0, 255, 255)),
}


def glow(size, draw_fn, blur):
    """Draw something on a clear layer and blur it into a soft halo."""
    layer = Image.new("RGBA", size, (0, 0, 0, 0))
    draw_fn(ImageDraw.Draw(layer))
    return layer.filter(ImageFilter.GaussianBlur(blur))


def scale_crisp(img, height):
    """
    Scale a screenshot to the given height without smearing its pixels:
    first blow it up with nearest-neighbour to a whole multiple at least as
    big as the target, then shrink once with a good filter. Watch pixels stay
    square and edges stay sharp, even at sizes that aren't whole multiples.
    """
    k = max(1, -(-height // img.height))            # ceiling division
    big = img.resize((img.width * k, img.height * k), Image.NEAREST)
    width = round(img.width * height / img.height)
    return big.resize((width, height), Image.LANCZOS)


def tint(color, amount):
    """Mix a color toward white by `amount` (0 = color, 1 = white)."""
    return tuple(round(c + (255 - c) * amount) for c in color)


def make_banner(shot, is_round, hour_col, min_col):
    out = Image.new("RGBA", (W, H), (0, 0, 0, 255))

    # ── Background: the face itself, huge, dim and blurred ────────────────
    # Blown up until the two bars run off the top and bottom of the banner,
    # then darkened and blurred so it reads as light, not as detail.
    bg = scale_crisp(shot, H * 3).convert("RGBA")
    bg_x = round(W * 0.36 - bg.width / 2)           # bars behind the title
    bg_y = round(H / 2 - bg.height * 0.42)          # fill level mid-banner
    field = Image.new("RGBA", (W, H), (0, 0, 0, 255))
    field.alpha_composite(bg, (max(bg_x, 0), max(bg_y, 0)),
                          (max(-bg_x, 0), max(-bg_y, 0)))
    field = Image.blend(Image.new("RGBA", (W, H), (0, 0, 0, 255)), field, 0.38)
    out.alpha_composite(field.filter(ImageFilter.GaussianBlur(14)))

    # ── Foreground: the real face, sharp, on the right ────────────────────
    face_h = 262 if is_round else 250
    face = scale_crisp(shot, face_h).convert("RGBA")
    fx = W - 30 - face.width                        # 30 px from the right edge
    fy = (H - face.height) // 2

    # A black plate the size of the face hides the blurred field behind it,
    # the way Radium's banner masks its starburst behind the sharp dial.
    plate = Image.new("L", face.size, 0)
    pd = ImageDraw.Draw(plate)
    if is_round:
        pd.ellipse((0, 0, face.width - 1, face.height - 1), fill=255)
    else:
        pd.rounded_rectangle((0, 0, face.width - 1, face.height - 1), 10, fill=255)

    # Glow: the face's own light, blurred wide, under the sharp copy.
    halo = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    halo.paste(face, (fx, fy), plate)
    out.alpha_composite(halo.filter(ImageFilter.GaussianBlur(16)))
    out.alpha_composite(halo.filter(ImageFilter.GaussianBlur(6)))
    out.paste(face, (fx, fy), plate)

    # ── Title: "Bar Graph" with a raised "2", like "Radium²" ──────────────
    # The title is sized so that it and its "2" end at least 28 px short of
    # the face, whatever the face's width on this watch.
    td = ImageDraw.Draw(out)
    tx = 32
    size = 66
    while True:
        title_font = ImageFont.truetype(FONT_BOLD, size)
        two_font = ImageFont.truetype(FONT_BOLD, round(size * 0.55))
        right = (tx + td.textlength("Bar Graph", font=title_font) + 6
                 + td.textlength("2", font=two_font))
        if right <= fx - 28 or size <= 40:
            break
        size -= 2
    ty = H // 2 - round(size * 0.9)
    bb = td.textbbox((tx, ty), "Bar Graph", font=title_font)
    two_xy = (bb[2] + 6, bb[1] - round(size * 0.22))

    title_col = tint(hour_col, 0.88)                # near white, warm or grey
    out.alpha_composite(glow((W, H), lambda d: d.text(
        (tx, ty), "Bar Graph", font=title_font, fill=(*hour_col, 130)), 18))
    out.alpha_composite(glow((W, H), lambda d: d.text(
        (tx, ty), "Bar Graph", font=title_font, fill=(*hour_col, 80)), 7))
    out.alpha_composite(glow((W, H), lambda d: d.text(
        two_xy, "2", font=two_font, fill=(*min_col, 255)), 14))
    td = ImageDraw.Draw(out)
    td.text((tx, ty), "Bar Graph", font=title_font, fill=title_col)
    td.text(two_xy, "2", font=two_font, fill=min_col)

    # ── Tagline: sized down if it would run into the face ─────────────────
    room = fx - 28 - tx
    size = 21
    while size > 14:
        tag_font = ImageFont.truetype(FONT_BOOK, size)
        if td.textlength(TAGLINE, font=tag_font) <= room:
            break
        size -= 1
    td.text((tx, bb[3] + 34), TAGLINE, font=tag_font, fill=tint(min_col, 0.6))

    return out.convert("RGB")


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    shots_dir, out_dir = sys.argv[1], sys.argv[2]
    os.makedirs(out_dir, exist_ok=True)
    for plat, (is_round, hour_col, min_col) in PLATFORMS.items():
        src = os.path.join(shots_dir, "bargraph-%s-preview.png" % plat)
        if not os.path.exists(src):
            continue
        banner = make_banner(Image.open(src).convert("RGB"),
                             is_round, hour_col, min_col)
        dst = os.path.join(out_dir, "banner-bargraph-%s.png" % plat)
        banner.save(dst)
        print("wrote", dst)


if __name__ == "__main__":
    main()
