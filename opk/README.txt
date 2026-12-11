Cataclysm: Dark Days Ahead 0.C Cooper
RetroFW 2.3 proof of concept for the RS-97 Plus (JZ4760B, 128MB)

This is the 2015 0.C release, not current CDDA. Newer versions need
hundreds of MB of RAM just to finish loading JSON. 0.C is still the
same game: turn-based post-apoc survival, ASCII on a 320x480 panel.

Install
-------
Copy cataclysm.opk to /media/sdcard/apps (or the apps folder GMenuNX
scans). Strongly recommended: add 128-256MB of swap on the TF card
before the first launch, or the process may be killed while loading.

  dd if=/dev/zero of=/media/sdcard/swapfile bs=1M count=128
  mkswap /media/sdcard/swapfile
  swapon /media/sdcard/swapfile

Controls (RS-97 / RetroFW)
---------------------------
D-pad     8-way movement (hold diagonals) / navigate menus
A         Confirm / Enter / Action
B         Cancel / Escape / Back
X         Wait a turn (Space / .)
Y         Quick Inventory (i)
L Trig    Toggle On-Screen Virtual Keyboard (OSK)
R Trig    Quick Action / Command Menu (Actions, Crafting, World, System)
Select    Escape / Close Overlay
Start     Main Menu / Enter

On-Screen Keyboard (L Trig)
---------------------------
D-pad     Move cursor across keyboard keys
A / Start Type selected key
B         Backspace
X         Enter
Y         Space
L / Select Close keyboard

Quick Action Menu (R Trig)
--------------------------
D-pad U/D Select command
D-pad L/R Switch tabs (Actions, Crafting, World, System)
A / Start Run selected action
B / R     Close menu

Saves
-----
$HOME/.cataclysm-dda/  (usually /media/data/local/home/.cataclysm-dda)

Notes
-----
* Reality bubble is compiled at MAPSIZE=7 (84x84 tiles) to cut RAM.
* Tilesets are shipped as ASCII fallback only (USE_TILES defaults off).
* Firmware SDL2 is dummy-video; this build uses SDL 1.2 fbcon.
* SDL_ttf / SDL_image and their deps are bundled in libs/ — stock
  RetroFW does not ship them. A missing .so is an instant quit.
* If it still dies, read $HOME/.cataclysm-dda/launch.log and
  /tmp/cdda.log (also config/debug.log).
* Expect it to be slow. The goal of this package is "it starts".

Upstream: https://github.com/CleverRaven/Cataclysm-DDA  (tag 0.C)
License: CC-BY-SA 3.0 (see data/LICENSE.txt / upstream LICENSE.txt)
