# Guild Launcher

![The launcher on a winter night: a charter with the settings on the left, the lit town on the right](screenshot.webp)

A launcher for the Gold Edition of *Europa 1400: The Guild* and *Die Gilde*. It finds the installed copies,
starts any of the four clients and repairs bugs of the original while the game runs.

- **Play**: English or German, T&L (Direct3D 8) or Classic (DirectDraw), full screen or window, screen size.
- **Fixes**: 24 repairs, each explained and each with its own switch. The leaves of the vine count them.
- **Settings**: volumes, intro film, mouse, names for network games, joining a game at the start.
- **Games**: the copies it found, their version, and a button for folders it did not find.

The wax seal is the Play button. Its coat of arms follows from the fixes that change the rules, so players
of a network game can compare shields: the same arms mean the same rules.

It is written in C89 and built with the compiler of the game, Visual C++ 6.0 SP5 with the Processor Pack.
It brings no game files. You need your own copy.

## What it changes

The launcher never writes to a program file. It starts the game suspended, compares the bytes at every
place it wants to change, writes the fixes into memory and lets the game run. If one byte differs, it
ends that start and says so.

In `game.ini` it writes the settings of the page and repairs an empty `Server` entry, with which the game
crashes, and paths to folders that do not exist. The first time, it keeps a copy as
`game.ini.before-launcher`. Its own settings are in `%APPDATA%\Guild Launcher\launcher.ini`.

| Copy | Start | Fixes |
| --- | --- | --- |
| GOG, English and German | yes | yes |
| Steam | yes | no: Steam wraps its programs, so the bytes are not there before the start |
| Others | yes | only if the program is one of the four known versions |

Two fixes are off at first because they change the balance: with `ai-study-student` rivals grow stronger, and
with `combat-target-score` fighters choose their targets better.

## Keys

| Key | Effect |
| --- | --- |
| Tab, Shift+Tab, arrows | next or previous item |
| Ctrl+Tab, Ctrl+Shift+Tab | next or previous page |
| Space | switch the item |
| Enter | use the item, or play |
| Page Up, Page Down, Home, End | scroll the fixes |

The town follows the clock and the season of the computer. "Keep the town alive" stops all movement, and
the launcher starts still if Windows is set to show no animations. A few things in the picture answer a click.

## Build

Needs the project environment of the [build guide](../docs/build.md) with the client compiler image.

```sh
launcher/build.sh        # build/launcher/Guild Launcher.exe
```

The drawing code has no Windows in it. `tools/preview.c` compiles with GCC and draws any state into a file:

```sh
cd launcher
gcc -O2 tools/preview.c $(ls src/*.c | grep -vE 'launcher|games|config|patch|speaker|ftol') -lm -o /tmp/preview
/tmp/preview res/fonts.bin /tmp/night.ppm zoom=2 hour=22.5 season=3 wait=9
```

## Test

```sh
uv run --no-project --with pytest --with pillow pytest launcher/tests/test_portable.py
GUILD_ORIGINALS=original uv run --no-project --with unicorn --with capstone --with pytest \
    pytest launcher/tests/test_fixes.py
```

The first set draws the pages under the sanitizers of GCC, looks for texts that touch, and feeds damaged
pictures to the JPEG reader. The second runs the patched functions of your own four EXEs in an emulator, with
and without each fix. It is skipped without `GUILD_ORIGINALS`.

## Files

| Path | Content |
| --- | --- |
| `src/launcher.c`, `games.c`, `config.c`, `patch.c`, `speaker.c` | window, search for games, settings, start with fixes, sound output |
| `src/ui.c`, `charter.c`, `seal.c`, `arms.c` | the four pages, parchment, wax seal, coats of arms |
| `src/scene.c`, `town.c`, `life.c`, `effects.c`, `heavens.c` | the town, its people, weather and sky |
| `src/art.c`, `jpeg.c`, `gfx.c`, `text.c`, `sound.c` | rendered pictures and their light, shapes, letters, mixer |
| `fixes/fixes.toml` | the fixes; `tools/make_fixes.py` turns it into `src/fix_table.c` |
| `res/` | `town.bin`, `sounds.bin`, `fonts.bin`, icon, manifest |
| [`art/`](art/README.md) | the town as Blender scripts |

## Credits

- Textures and models: [Poly Haven](https://polyhaven.com), CC0.
- Typefaces: Grenze Gotisch and Alegreya, SIL Open Font License 1.1 (licenses in `res/`).
- The sounds were generated for this launcher.

*Europa 1400: The Guild* and *Die Gilde* belong to their owners. The launcher is not affiliated with them.
