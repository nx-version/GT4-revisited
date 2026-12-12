# Playing on the Nintendo Switch

This fork's Switch build is a homebrew program (`gt4r.nro`). It draws with deko3d, the Switch's own GPU API. It is built on GT4 Revisited v0.3.0, with the engine of GT3 Revisited v0.10.0 plus the Switch changes.

## What you need

- A Switch that runs homebrew, with the Homebrew Menu.
- `gt4r-switch.zip` from this fork's [Releases](https://github.com/nx-version/GT4-revisited/releases).
- A disc image (`.iso` or `.chd`) that you made from your own copy of the game.
- An SD card formatted as exFAT, or a `.chd` under 4 GB: a FAT32 card cannot hold a larger file.

## Installing

Unzip `gt4r-switch.zip` at the top of the SD card, and copy the disc image next to `gt4r.nro`:

```
switch/gt4r/gt4r.nro
switch/gt4r/gt4.iso      (any name ending in .iso or .chd)
```

The disc opens by itself. With several images in the folder, **Open disc image** goes to the next one, and the
game remembers the one that is open.

## Starting

1. Open the Homebrew Menu through a game: hold R while you start any game. Starting from the Album has not been
   tested.
2. Choose **GT4 Revisited**.

## Controls

Joy-Con (attached or in the grip) and the Pro Controller.

## Files

Saves and settings are kept in `sdmc:/switch/gt4r/`. The log file (`gt4r.log`) is off by default; `[debug]` `log_file = on` in `config.ini` there writes it, again at each start.

The Switch has no file window:

- **To bring a file in** (a memory card image, a mod's `.zip`), put it in `switch/gt4r/import/`, then choose the
  row in the game: it reads the newest file there of the kind it asks for.
- **A file the game exports** goes to `switch/gt4r/exports/`.

Choosing another save folder, adding a PCSX2 texture pack by its folder, and the performance benchmark are not
offered.

## GPU clock

At each race's start, where the starting grid draws the most, the GPU clock is raised for 15 seconds when it is
lower (in handheld mode: to 768 MHz on the charger, 460.8 MHz on battery) and put back afterwards. Pulling the
charger out in those seconds lowers it to the battery's clock; docking or undocking leaves the clock to the system.

## Not tested

- Frame rate, measured: the build has been played on a Switch, not timed.
- Importing and exporting files, and installing mods.
- Starting from the Album.
- Online battles.
- Suspending and resuming a race.
