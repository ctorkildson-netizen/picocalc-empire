# Empire on PicoCalc

A port of **Empire** — Chuck Simmons' 1987–88 strategy game, as maintained by
Walter Bright at
[DigitalMars/Empire-for-VMS](https://github.com/DigitalMars/Empire-for-VMS)
(version 1.2) — to the [PicoCalc](https://www.clockworkpi.com/product-page/picocalc)
handheld, targeting the RP2350. Built the same way
[Blair Leduc's picocalc-rogue](https://github.com/BlairLeduc/picocalc-rogue)
was: the original game's source sits untouched as vendored code, with a small
patch set applied on top, running on a PDCurses hardware backend rather than
a hand-rolled shim.

**This file is a PicoCalc-specific supplement, not a replacement for the
original manual.** Empire's own `README.md`, `COPYING` (the Empire General
Public License), and man page (`vms-empire.6`) ship untouched with the
vendored source and remain the authority on how the game itself is played.
This document only covers what's different about running it on a handheld
instead of a VAX.

A note on manuals: if you go looking for Empire documentation online, you
may land on Eric Raymond's actively-maintained `vms-empire`
(catb.org/~esr/vms-empire), currently at version 1.22. It's a real, ongoing
fork — and a good read — but it's a different tree from the one this port
targets (1.2), and it documents extra options (`-g` map geometry, `-t` torus
wraparound) that don't exist in this codebase. Don't be surprised if a
manual you find doesn't match what's running on the device.

> **Alpha release.** Empire runs on real PicoCalc hardware, but it has had
> one tester and a few hours of play. Expect bugs, especially in the late
> game. Reports on the ClockworkPi forum thread are very welcome.

## Installing

You need a PicoCalc with a **Pico 2 / Pico 2 W (RP2350)** module -- there is
no RP2040 build -- and Blair Leduc's
[picocalc-shell](https://github.com/BlairLeduc/picocalc-shell).

1. Download `empire.uf2` from the
   [latest release](https://github.com/ctorkildson-netizen/picocalc-empire/releases/latest).
   `MD5SUMS.txt` beside it lets you check the download.
2. Copy it into `/pico2-apps/` on the PicoCalc's SD card.
3. At the shell, type `empire`.

## Keys

- **Movement** is Empire's own: `Q W E / A D / Z X C` around `S`.
  The arrow keys are mapped to `h j k l`, which Empire does *not* use for
  movement -- in particular `J` (shift-j) drops you into edit mode, where the
  map can look blank while the cursor still moves. That is original 1988
  behaviour, not a PicoCalc bug.
- **Ctrl+Esc** saves the game and goes back to the shell.
- **Shift+F5** takes a screenshot, saved in `/screenshots/` on the card.

Empire keeps its save, `empsave.dat`, in `/empire/` on the card.

## What's different on the PicoCalc

**No command-line options.** There's no `argv` and no `getopt()` on the
device. The original `-w` (water), `-s` (smooth), `-d` (delay), and `-S`
(save interval) flags have been removed entirely rather than faked — they're
hardcoded to the exact same values the original used when run with no flags
at all (`70`, `5`, `2000`, `10`). There is currently no way to change these
without editing and recompiling the port.

**Map size and unit count are fixed, and smaller than the original.** The
map is 64×40 (was 100×60) and the piece pool is capped at 300 units (was
5000). This isn't a difficulty setting — it's a hard limit of the RP2350's
520KB of onboard RAM, measured directly against a linked build rather than
estimated. There is no `-g`-style option to change it, on this device or in
the original codebase this port targets.

**Saving is mostly automatic -- you can lose at most the turns since the
last save.** This is inherited directly from the original 1988 code,
unmodified: the game autosaves to `empsave.dat` every 10 turns, and
automatically tries to restore that file the instant it starts. **Quitting
with `Q` does not save**, so press `S` first if you want to keep the turns
since the last autosave, or leave with **Ctrl+Esc**, which saves for you.
`S` saves at any time. Unlike Rogue's save-and-quit (single use, deleted
on restore, by design), Empire's save is ordinary and reusable -- you can
resume the same save any number of times.

## Credits

- **Empire**: Copyright (C) 1987, 1988 Chuck Simmons, under the Empire
  General Public License (see `COPYING` in the vendored source).
- **Maintained source**: Walter Bright,
  [DigitalMars/Empire-for-VMS](https://github.com/DigitalMars/Empire-for-VMS).
- **Architectural template**: Blair Leduc,
  [picocalc-rogue](https://github.com/BlairLeduc/picocalc-rogue) — the
  PDCurses-on-PicoCalc backend and patch-based build this port follows.
- **PicoCalc port**: Chris Torkildson, 2026.
