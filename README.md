# Mario & Luigi GBA

A fan-made clone of **Mario & Luigi: Superstar Saga** for the Game Boy Advance, written in C with devkitARM and libgba. This is a personal work in progress.

Current features: 8-direction movement, Luigi following Mario, independent jumps, a scrolling camera and an on-screen HUD.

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
make mario-luigi.gba
```

Then open `mario-luigi.gba` in your emulator.

To rebuild everything from scratch:

```bash
make clean
rm -f *.o *.d
make mario-luigi.gba
```

## Disclaimer

This is an unofficial fan project, not affiliated with Nintendo. Mario, Luigi and Mario & Luigi: Superstar Saga belong to Nintendo.
