# Cataclysm: Dark Days Ahead (0.C) — RetroFW 2.3+ Early Alpha Port

> **Status: Early Alpha Port** — Playable on-device with native SDL2 tilesets, crisp Amiga Topaz 8 ASCII, and a redesigned 40×30 handheld UI, but still under active development. Expect rough edges in secondary menus and occasional slowdowns on large reality bubbles.

A native handheld port of **Cataclysm: Dark Days Ahead 0.C ("Cooper")** for the **Anbernic RS-97 Plus** (Ingenic JZ4760B, 128 MB RAM, 320×480 IPS display).

Newer CDDA releases require hundreds of megabytes of RAM just to parse JSON data; **0.C Cooper** delivers the full classic open-world zombie survival roguelike experience while fitting comfortably inside the RS-97 Plus's 128 MB RAM budget.

---

## Requirements

- **Firmware:** **RetroFW 2.3+ with native SDL 2 (`libSDL2-2.0.so.0` + `retrofw` video driver)** — see [**RetroFW 2.3+**](https://github.com/madcatsowega/retrofw-2.3-plus).
  - *Will **not** run on stock RetroFW 2.3* (stock RetroFW's SDL2 build only ships the dummy video backend).
- **Hardware:** Anbernic RS-97 Plus (`320×480` IPS).
- **Swap:** RetroFW 2.3+ includes LZO `ramzswap` + SD swap by default; if running with limited swap, a 128 MB SD swapfile is recommended.

---

## What's Included in This Alpha

- **Native SDL 2.30.11 (`retrofw` video driver, `320×480`)** with crisp **Amiga Topaz 8 (`8×16`)** typography.
- **Fast Single-Atlas SDL2 Tilesets** with 1:1 physical square aspect and live **Tiles / ASCII switching** (`R → System → Toggle Tiles/ASCII`):
  - **RetroDays 10px** (`10×20`, default)
  - **Hoder's** (`16×32`)
  - **Tsu's** (`16×32`)
- **40×30 Handheld UI Rebuild** across startup, world creation, character generation, options, **Crafting (`&`)**, **Construction (`*`)**, **Armor Layers (`+`)**, **Bionics (`p`)**, **Morale (`v`)**, **Inventory / Multidrop (`i`/`d`)**, **Pickup (`g`)**, **Overmap (`m`)**, and **Character Sheet (`@`)**.
- **R-Shoulder Command Palette** and **L-Shoulder On-Screen Keyboard (OSK)** so you can play without a physical keyboard.

---

## Install (Prebuilt OPK)

1. Download **`cataclysm.opk`** from [**GitHub Releases**](https://github.com/madcatsowega/cdda-retrofw-plus/releases).
2. Copy `cataclysm.opk` to your SD card's games folder (for example `/media/RETROFW/game/`).
3. Launch **Cataclysm DDA** from GMenuNX+.

Saves, worlds, and logs are stored in `$HOME/.cataclysm-dda/` (typically `/home/retrofw/.cataclysm-dda/`).

---

## Handheld Controls

| Button | Action |
|---|---|
| **D-pad** | 8-way movement / navigate menus |
| **A** | Confirm / Enter / Context action |
| **B** | Cancel / Back / Escape |
| **X** | Wait a turn (`.` / Space) |
| **Y** | Inventory (`i`) |
| **L** | Toggle On-Screen Virtual Keyboard (OSK) |
| **R** | Open Handheld Command Palette (Actions, Crafting, World, System — includes live Tiles/ASCII toggle) |
| **Start** | Confirm / Main Menu |
| **Select** | Escape / Close overlay |

---

## Building from Source

Requires the RetroFW 2.3+ GCC 11.2 / SDL2 sysroot:

```bash
make -j$(nproc)
make opk
```

This builds `cataclysm.opk` using `-comp gzip` SquashFS compression.

---

## Credits & License

- Upstream game: [**CleverRaven/Cataclysm-DDA**](https://github.com/CleverRaven/Cataclysm-DDA) (`0.C` Cooper), licensed under **CC-BY-SA 3.0**.
- RetroFW 2.3+ SDL2 frontend & 40×30 handheld UI patches follow the same **CC-BY-SA 3.0** license.

---

## About This Project

This is a personal hobby project built for my own RS-97 Plus using AI-assisted workflows, with all features and builds tested on real hardware. I'm sharing it as-is in case others find it useful, but I'm not accepting pull requests or providing ongoing support / issue triage. Feel free to fork the repository and adapt it however you like!
