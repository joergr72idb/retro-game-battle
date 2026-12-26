# Retro Game Battle

> **Made with AI:** most of this project was built together with Claude, Anthropic's AI assistant:
> much of the code, the documentation and the texts. The idea, the testing and the decisions about
> what goes in are mine. If you'd rather not spend your time on AI-assisted work, that's completely
> fine - thanks for stopping by!

Multi-game successor to [Retro Tron Battle](https://github.com/joergr72idb/retro-tron-battle) (built
for Classic Computing 2026): real retro computers (Atari XL/XE, Commodore 64 and Apple II via
FujiNet, Schneider/Amstrad CPC via an M4 board) steer via joystick over the network while a Python/pygame
server on a modern PC draws the whole board and runs the game logic.

**Vibe coded:** this project - the server, the games, the clients for all four machines and the
development kits in `devkits/` - was generated with [Claude Code](https://claude.com/claude-code),
Anthropic's AI coding assistant, from prompts; most commits carry a `Co-Authored-By: Claude` line.

New here: the **first connecting client picks which game to play** from
a server-provided list; the second client is auto-matched into it. New
games are added as plugins (`server/games/<name>.py`) without touching
the shared transport/pairing/rendering code or any existing client.

Games: **Lightcycle** (Tron, ported rule-for-rule from Retro Tron Battle), **Snake duel**,
**Pong** and **Artillery duel** (turn-based: aim with the stick, fire with the button). See
`docs/protocol.md` for the full wire protocol and `docs/howto-new-game.md` for writing a new game.

## The games

What the server's screen shows during a match - the retro computers only steer:

| Lightcycle (Tron) | Snake duel |
|---|---|
| ![Lightcycle](docs/screenshots/games/tron.png) | ![Snake duel](docs/screenshots/games/snake.png) |
| Steer your lightcycle, its trail stays. Whoever hits a wall or a trail first loses. | Eat the food to grow; hit a wall, yourself or the other snake and you lose. |
| **Pong** | **Artillery duel** |
| ![Pong](docs/screenshots/games/pong.png) | ![Artillery duel](docs/screenshots/games/artillery.png) |
| Up/down moves the paddle. First to 5 points wins. | Turn-based: up/down sets the angle, left/right the power, the button fires. A hit wins. |

The platform logos, names and colours come from the clients that are playing; a photo appears when
a visitor enters a PIN (fotofix). These pictures were drawn by the real server and game code, with
two scripted players instead of real clients (`tools/game_screenshots.py`).

## Running the server

Needs **Python 3.10 or newer** (on macOS not the system Python 3.9 - e.g. Homebrew's
`python@3.13`) and pygame:

```
python3 -m venv .venv
.venv/bin/pip install pygame
.venv/bin/python server/game_battle_server.py [host] [tcp_port] [http_port]
# defaults: 0.0.0.0 6502 8080
# add --headless to skip the pygame window (useful for bot-only testing)
```

Settings (grid, tick rate, colours, photo source, latency equalizer, ...) are in
`server/config.py`, marked `<-- EDIT`. Results go to `game_results.csv` and the log to
`game_battle_server.log` in the repo root. The scroll font is not included - see
`assets/font/README.md`.

## Testing without hardware

`bots/game_bot.sh [HOST] [PORT] [PLATFORM] [NAME] [VARIANT] [WANT_GAME] [TURN_CHANCE] [PIN] [FIRE_CHANCE]`
simulates a client over TCP, including the game-selection step - see the
script's own header comment for examples (including how to exercise the
compatibility-filtering behavior with a `C64-WIC64` variant).

`tools/handsfree_test.sh` plays a match with each of the four C clients in its kit's emulator,
nobody at the keyboard (see `tools/README.md`).

`retroworkbench.json` lists the four C clients for tools that build and test several machines at
once (the Retro Workbench format 0.1): per machine the client folder, `make`, the program file the
kit gets as `PROGRAM=`, and a shot with the menu keys in milliseconds (server RETURN, PIN RETURN,
game 1). Against a server on 127.0.0.1:6502 each client ends at "WAITING FOR OPPONENT..."
(checked 2026-12-17 with all four). `"disk": true` makes the workbench write a disk image of every
client after each good build, with the kit's `make disk`: `rgbtcp.atr`, `rgbtcp.d64` and `rgbtcp.dsk`
beside the programs (the Apple `.po` is one already). The event's images in `disk-images/` are not
touched.

## Docs

- `docs/protocol.md` - the wire protocol (source of truth)
- `docs/howto-new-game.md` - how to write a new game for the server (interface, example, testing)
- `docs/howto-devkits.md` - how to build the four development kits (Atari, C64, CPC, Apple II)
  and run each client in its emulator
- `devkits/` - the four development kits themselves (build scripts, configs, our M4 library, samples)
- `lib/fujinet-network-cpc/` - fujinet-lib's network calls (TCP) for the CPC + M4, so the CPC
  client shares its code with the FujiNet clients (a git subtree of its own repository,
  [fujinet-network-cpc](https://github.com/joergr72idb/fujinet-network-cpc))
- `docs/pap_diagrams.pdf` - PAP flowcharts for explaining the games to
  visitors (page 1) and the server logic (page 2); regenerate with
  `docs/pap_src/build.sh` from the `.dot` sources there

## Clients

All clients speak the raw TCP protocol (`docs/protocol.md`, "Protocol 1"): one connection per
match, a `MOVE` only when the stick changes, `FIRE` on the button (Artillery).

- `clients/atari/game_battle_atari_client.bas` - Atari XL/XE + FujiNet (Atari BASIC)
- `clients/atari-tcp/` - Atari XL/XE + FujiNet (C, cc65 + fujinet-lib; boots directly as an XEX)
- `clients/c64-tcp/` - C64 + FujiNet (C, cc65 + fujinet-lib)
- `clients/cpc-tcp/` - Schneider/Amstrad CPC + M4 board (C, SDCC + fujinet-network-cpc on the M4 library)
- `clients/apple2-tcp/` - Apple //e enhanced or later + FujiNet (C, cc65 + fujinet-lib)

Game menu of each client (emulators, server on 127.0.0.1):

| Atari XL + FujiNet (C) | Atari XL + FujiNet (BASIC) |
|---|---|
| ![Atari C client](docs/screenshots/atari-c.png) | ![Atari BASIC client](docs/screenshots/atari.png) |
| **C64 + FujiNet** | **CPC + M4** |
| ![C64 client](docs/screenshots/c64.png) | ![CPC client](docs/screenshots/cpc.png) |
| **Apple II + FujiNet** | |
| ![Apple II client](docs/screenshots/apple2.png) | |

The C clients are built with the development kits in `devkits/` (Atari, C64, CPC, Apple II), which
also run them in emulators (atari800 + FujiNet-PC, VICE + FujiNet-PC, CPCSyntaxError with M4,
FujiNet Go Apple II). Each client has a step-by-step `BUILD.md`; ready-made images are in
`disk-images/` (no Apple II image - it would contain ProDOS). How to build the kits and run each
client in its emulator: [`docs/howto-devkits.md`](docs/howto-devkits.md).
Another program built with the CPC kit: [cpc-telnet](https://github.com/joergr72idb/cpc-telnet), a
telnet client for the CPC + M4 (made for the [Berlin Blues BBS](https://github.com/joergr72idb/atari-fujinet-berlin-blues-bbs)).

The HTTP-polling BASIC clients (C64 Meatloaf, C64 WiC64, CPC `|HTTPMEM`) were dropped on
2026-11-14: they waited up to 0.3-1.3 s per tick for the network while the server runs 250 ms
ticks. They are in the git history (and in [Retro Tron Battle](https://github.com/joergr72idb/retro-tron-battle)). The server keeps its HTTP bridge
(port 8080), so such clients still work against it.

The hardware/platform lessons in
[Retro Tron Battle's `CLAUDE.md`](https://github.com/joergr72idb/retro-tron-battle/blob/master/CLAUDE.md) (PETSCII case-folding, reserved
BASIC keywords, joystick port quirks, `RUN`-not-`GOTO` restarts, and so on) still apply.

## Thanks

Hans has developed the fotofix idea - many thanks from here!

### The projects our development kits are built on

None of the clients would exist without the open-source work of these projects. Our kits
(`devkits/`) only pin, build and wire them together - the real work is theirs. A warm thank you
to all their maintainers and contributors!

**Compilers, assemblers, libraries**
- [cc65](https://github.com/cc65/cc65) - C compiler and ca65 assembler for the 6502 (Atari, C64, Apple II)
- [fujinet-lib](https://github.com/FujiNetWIFI/fujinet-lib) - the C library for the FujiNet
- [FastBasic](https://github.com/dmsc/fastbasic) - a fast, modern BASIC for the Atari
- [SDCC](https://sdcc.sourceforge.net/) ([sources](https://sourceforge.net/projects/sdcc/)) - the Z80 C compiler for the CPC
- [RASM](https://github.com/EdouardBERGE/rasm) - Z80 assembler
- [iDSK](https://github.com/cpcsdk/idsk) - CPC disc images
- [cadius](https://github.com/mach-kernel/cadius) - ProDOS disk images (originally by Brutal Deluxe)
- [ProDOS 8 releases](https://github.com/ProDOS-8/ProDOS8-Releases) - ProDOS 2.4.3 for the Apple II boot disk
- [AtariSIO](https://github.com/HiassofT/AtariSIO) by Matthias Reichl - `dir2atr` and MyPicoDos for the Atari kit's bootable disk images

**FujiNet, M4 and the emulators**
- [FujiNet firmware / FujiNet-PC](https://github.com/FujiNetWIFI/fujinet-firmware) - the FujiNet for the Atari (NetSIO) and the Commodore bus (NetIEC, with the drive code from [Meatloaf](https://github.com/idolpx/meatloaf)) - and the [FujiNet project](https://fujinet.online) as a whole
- [FujiNet Go Apple II](https://github.com/FujiNetWIFI/fujinet-go-apple2-desktop) - Apple II emulator with FujiNet built in, on [AppleWin](https://github.com/AppleWin/AppleWin) ([FujiNet's AppleWin fork](https://github.com/FujiNetWIFI/AppleWin))
- [atari800](https://github.com/atari800/atari800) - Atari 8-bit emulator with NetSIO, bringing [AltirraOS](https://www.virtualdub.org/altirra.html) by Avery Lee
- [vice-fn](https://github.com/dillera/vice-fn) - the FujiNet fork of [VICE](https://vice-emu.sourceforge.io/) ([VICE-Team/svn-mirror](https://github.com/VICE-Team/svn-mirror)) with the NetIEC bridge
- [CPCSyntaxError](https://github.com/WacKEDmaN/CPCSyntaxError) - CPC emulator with M4 board emulation
- The [M4 board](http://www.spinpoint.org/) by [Duke](https://github.com/M4Duke) - its ROM and the documented command interface ([m4info.txt](http://www.spinpoint.org/cpc/m4info.txt)) our `lib/m4` is written from

**Underneath**
- [Homebrew](https://github.com/Homebrew/brew), [SDL](https://github.com/libsdl-org/SDL) and
  [SDL_image](https://github.com/libsdl-org/SDL_image), [Mbed TLS](https://github.com/Mbed-TLS/mbedtls),
  [CMake](https://github.com/Kitware/CMake), [Ninja](https://github.com/ninja-build/ninja),
  [Boost](https://github.com/boostorg/boost), [pkgconf](https://github.com/pkgconf/pkgconf),
  [GNU Autoconf](https://www.gnu.org/software/autoconf/) and [Automake](https://www.gnu.org/software/automake/),
  [GNU Bison](https://www.gnu.org/software/bison/), [xa](https://www.floodgap.com/retrotech/xa/),
  [dos2unix](https://waterlan.home.xs4all.nl/dos2unix.html)
- [Python](https://github.com/python/cpython) and [pygame](https://github.com/pygame/pygame) for the server

Each kit's README (`devkits/<kit>/README.md`) lists exactly what that kit builds on.

## License

GPL-3.0-or-later, see [LICENSE](LICENSE) - the server, the clients, the tools and the docs.

Until 2026-11-15 this repo was under the MIT licence. Why it changed: the Atari, C64 and Apple II
clients link FujiNet's [fujinet-lib](https://github.com/FujiNetWIFI/fujinet-lib), which is GPL-3,
so those programs - and the ready-made images in `disk-images/` - can only be passed on under
GPL-3 anyway. Since 2026-11-15 all four C clients also share their code (`clients/common/`), the
CPC through [fujinet-network-cpc](lib/fujinet-network-cpc), which is GPL-3 for the same reason. One
licence for the whole repo is clearer than MIT sources with GPL programs. What was published under
MIT before stays usable under MIT.

With their own licence files:

- `devkits/` - the development kits are MIT (each kit's `LICENSE`): they are projects of their own
  and are used for other programs too;
- `lib/fujinet-network-cpc/` - GPL-3.0-or-later (its `LICENSE`), a copy of its own repository
  [fujinet-network-cpc](https://github.com/joergr72idb/fujinet-network-cpc).

Not covered, because not ours:

- the platform logos in `assets/logos/` - trademarks of their owners, shown only to mark which
  computer is playing;
- `disk-images/atari/rgb.atr` - besides our client it contains Atari DOS 2.0S and the FujiNet tools,
  under their own terms;
- the projects the kits download and build (see "Thanks") - each under its own licence. Nothing of
  theirs is in this repo, except fujinet-lib compiled into the client programs in `disk-images/`
  (GPL-3, source: https://github.com/FujiNetWIFI/fujinet-lib).

## Not in this pass

- The Apple II BASIC draft of the reference repo wasn't carried over - `clients/apple2-tcp/`
  is a new client in C.
