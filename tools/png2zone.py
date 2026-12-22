"""Convertit un decor PNG (256 couleurs max) en donnees GBA, au meme format que grit :
   python3 tools/png2zone.py assets/kingdom_1.png gfx/maps kingdom_1
Cree <nom>.c et <nom>.h (tuiles 8bpp dedoublonnees, carte avec retournements, palette)."""
import sys
from PIL import Image

def convert(png, outdir, name):
    im = Image.open(png)
    assert im.mode == "P", "l'image doit etre en couleurs indexees (<= 256)"
    w, h = im.size
    cols, rows = (w + 7) // 8, (h + 7) // 8
    src = im.load()
    pix = [[src[min(x, w - 1), min(y, h - 1)] for x in range(cols * 8)] for y in range(rows * 8)]

    def tile(tx, ty):
        return [[pix[ty * 8 + j][tx * 8 + i] for i in range(8)] for j in range(8)]
    def key(t): return tuple(v for row in t for v in row)
    def hflip(t): return [row[::-1] for row in t]
    def vflip(t): return t[::-1]

    index, tiles, entries = {}, [], []
    for ty in range(rows):
        for tx in range(cols):
            t = tile(tx, ty)
            for flags, v in ((0, t), (1 << 10, hflip(t)), (2 << 10, vflip(t)), (3 << 10, vflip(hflip(t)))):
                if key(v) in index:
                    entries.append(index[key(v)] | flags)
                    break
            else:
                index[key(t)] = len(tiles)
                tiles.append(t)
                entries.append(len(tiles) - 1)
    assert len(tiles) < 1024, "trop de tuiles differentes pour la GBA"

    pal = im.getpalette()[:768]
    pal += [0] * (768 - len(pal))
    colors = [(pal[i * 3] >> 3) | (pal[i * 3 + 1] >> 3) << 5 | (pal[i * 3 + 2] >> 3) << 10 for i in range(256)]

    data = [v for t in tiles for row in t for v in row]
    def lines(vals, fmt, per):
        return ",\n".join("\t" + ", ".join(fmt % v for v in vals[i:i + per]) for i in range(0, len(vals), per))
    attr = '__attribute__((aligned(4))) __attribute__((visibility("hidden")))'
    open(f"{outdir}/{name}.c", "w", newline="\n").write(f"""// Genere par tools/png2zone.py depuis {png.split('/')[-1]} ({w}x{h}, {len(tiles)} tuiles)
#include "{name}.h"

const unsigned char {name}Tiles[{len(data)}] {attr} =
{{
{lines(data, '0x%02X', 16)}
}};

const unsigned short {name}Map[{len(entries)}] {attr} =
{{
{lines(entries, '0x%04X', 12)}
}};

const unsigned short {name}Pal[256] {attr} =
{{
{lines(colors, '0x%04X', 12)}
}};
""")
    open(f"{outdir}/{name}.h", "w", newline="\n").write(f"""#ifndef {name.upper()}_H
#define {name.upper()}_H

#define {name}TilesLen {len(data)}
extern const unsigned char {name}Tiles[{len(data)}];

#define {name}MapLen {len(entries) * 2}
#define {name}MapCols {cols}
#define {name}MapRows {rows}
extern const unsigned short {name}Map[{len(entries)}];

#define {name}PalLen 512
extern const unsigned short {name}Pal[256];

#endif
""")
    return cols, rows, tiles, entries, colors, pix

if __name__ == "__main__":
    c, r, t, *_ = convert(*sys.argv[1:4])
    print(f"{c}x{r} tuiles de carte, {len(t)} tuiles uniques")
