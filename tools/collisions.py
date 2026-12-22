"""Genere les collisions d'une zone a partir de son image (hedges, murs, eau...).
Les rectangles ajoutes a la main sont donnes en pixels (x0, y0, x1, y1), x1/y1 exclus."""
import colorsys
from PIL import Image

def blocked_pixel(rgb):
    r, g, b = rgb
    h, s, v = colorsys.rgb_to_hsv(r / 255, g / 255, b / 255)
    if 0.22 < h < 0.45 and s > 0.35:            # haies
        return True
    if 0.55 < h < 0.80 and (s > 0.08 or v > 0.9):  # murs en pierre, eau, blanc
        return True
    if s < 0.06 and v > 0.9:                      # blanc
        return True
    return False

def build(png, extra_block=(), extra_free=(), threshold=20, cols=None, rows=None):
    im = Image.open(png).convert("RGB")
    w, h = im.size
    cols = cols or (w + 7) // 8
    rows = rows or (h + 7) // 8
    px = im.load()
    mask = [[False] * (cols * 8) for _ in range(rows * 8)]
    for y in range(rows * 8):
        for x in range(cols * 8):
            xx, yy = min(x, w - 1), min(y, h - 1)
            mask[y][x] = blocked_pixel(px[xx, yy])
    for x0, y0, x1, y1 in extra_block:
        for y in range(max(0, y0), min(rows * 8, y1)):
            for x in range(max(0, x0), min(cols * 8, x1)):
                mask[y][x] = True
    for x0, y0, x1, y1 in extra_free:
        for y in range(max(0, y0), min(rows * 8, y1)):
            for x in range(max(0, x0), min(cols * 8, x1)):
                mask[y][x] = False
    walls = []
    for r in range(rows):
        line = ""
        for c in range(cols):
            n = sum(mask[r * 8 + j][c * 8 + i] for j in range(8) for i in range(8))
            line += "#" if n >= threshold else "."
        walls.append(line)
    return walls

def overlay(png, walls, out):
    im = Image.open(png).convert("RGB")
    o = Image.new("RGB", (len(walls[0]) * 8, len(walls) * 8))
    o.paste(im, (0, 0))
    px = o.load()
    for r, line in enumerate(walls):
        for c, ch in enumerate(line):
            if ch == "#":
                for j in range(8):
                    for i in range(8):
                        p = px[c * 8 + i, r * 8 + j]
                        px[c * 8 + i, r * 8 + j] = ((p[0] + 255) // 2, p[1] // 2, p[2] // 2)
    o.save(out)

if __name__ == "__main__":
    import sys
    # python3 tools/collisions.py assets/kingdom_3.png  -> lignes a coller dans source/zone.c
    for line in build(sys.argv[1]):
        print(f'    "{line}"')
