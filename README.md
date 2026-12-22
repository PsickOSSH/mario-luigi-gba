# Mario & Luigi GBA

A fan-made clone of **Mario & Luigi: Superstar Saga** for the Game Boy Advance, written in C with devkitARM and libgba. This is a personal work in progress.

Current features: 8-direction movement, Luigi following Mario, independent jumps, a scrolling camera, an on-screen HUD and several zones linked by fade transitions.

## Controls

| Button | Action |
| --- | --- |
| D-pad | Move |
| A | Mario jumps |
| B | Luigi jumps |

## Requirements

- [devkitPro](https://devkitpro.org/wiki/Getting_Started): select **GBA Development** during installation.
- A GBA emulator, such as [mGBA](https://mgba.io/).

## Building

Open **MSYS2** (from the devkitPro folder in the Start menu), then go to the project folder (adjust the path, preferably one without spaces):

```bash
cd /c/path/to/mario-luigi-gba
make
```

Then open `mario-luigi.gba` in your emulator.

To rebuild everything from scratch:

```bash
make clean
make
```

## Project layout

| Folder | Content |
| --- | --- |
| `source/` | game code (`player.c` characters, `render.c` display and camera, `level.c` backgrounds, `zone.c` zones, collisions and exits) |
| `include/` | headers, with every tweakable value in `config.h` |
| `gfx/` | graphics converted for the GBA |
| `assets/` | source images |
| `tools/` | Python helpers (Pillow) to add zones |

## Adding a zone

1. Convert the image (256 colors max, indexed PNG): `python3 tools/png2zone.py assets/kingdom_3.png gfx/maps kingdom_3`
2. Generate the collisions: `python3 tools/collisions.py assets/kingdom_3.png` and paste them in `source/zone.c` (`#` = wall, edit by hand if needed).
3. Add the zone to the `zones` table and to the `ZONE_*` list (`include/zone.h`), then give it exits.

## Disclaimer

This is an unofficial fan project, not affiliated with Nintendo. Mario, Luigi and Mario & Luigi: Superstar Saga belong to Nintendo.
