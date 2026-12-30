# Guild Launcher

![Guild Launcher: charter settings left, lit winter town right](screenshot.webp)

C89 (VC6 SP5 + Processor Pack) launcher for *Europa 1400: The Guild* / *Die Gilde* Gold Edition. Finds installed copies (bring your own), launches all four clients, applies optional in-memory bug fixes.

- **Play**: EN/DE, T&L (D3D8) or Classic (DD), fullscreen/window, resolution. Wax seal = Play button; its coat of arms hashes rules-changing fixes so MP players can verify matching rulesets.
- **Fixes**: 24 explained, toggleable fixes (vine leaves count them); `ai-study-student` and `combat-target-score` default off for balance (stronger rivals; better fighter targeting).
- **Settings / Games**: volumes, intro, mouse, MP names/join-on-start, detected copies/versions + picker for others.

## Behavior and compatibility

Never modifies game EXEs: starts suspended, verifies expected bytes at every patch site (any mismatch aborts with a message), patches memory, and resumes. Writes settings to `game.ini` (fixing crash-causing empty `Server` and paths to nonexistent folders; backs up first run to `game.ini.before-launcher`); stores own config in `%APPDATA%\Guild Launcher\launcher.ini`.

- **GOG (EN/DE)**: start + fixes. **Steam**: start only (Steam's wrapper hides the bytes before start). **Others**: start; fixes only for the four known EXEs.
- **Keys**: `Tab`/`Shift+Tab`/arrows (focus), `Ctrl+Tab`/`Ctrl+Shift+Tab` (page), `Space` (toggle), `Enter` (activate/play), `PgUp`/`PgDn`/`Home`/`End` (scroll fixes).
- The town follows the system clock and season. Turn off "Keep the town alive" to stop motion. The launcher starts still if Windows animations are disabled.

## Explore the town

With motion enabled, look for the hand cursor. Trace a wake through the river or click to send out ripples. The green-headed mallard quacks twice, the swans honk, and the heron startles a fish. Click the ferry to hurry the oarsman, the crane to work the hoist, or the windmill to give its sails a gust.

Click the merchant ship to gather its striped sail against the yard. Click again to let it down. The reeds hide butterflies by day and fireflies by night.

Watch the water just left of the heron. Catch the fish in midair and it turns gold, jumps higher and scatters sparks as it dives. After dark, click a house window and watch the neighbors light their candles down the street.

Try the cat on the red roof, a smoking chimney, the clock face or the distant castle. The church bells scatter the doves. The gate spills coins, while its banner and the flag above it set off fireworks in your coat of arms' colors.

Click the castle to summon a dragon, then catch it in flight to make it breathe frost. On clear nights outside winter, click the bright head of the comet. Seven stars fly out and form a crown.

## Build and test

Needs [build guide](../docs/build.md) env + PP image:

```sh
launcher/build.sh   # -> build/launcher/Guild Launcher.exe
# Portable GCC renderer preview:
(cd launcher && gcc -O2 tools/preview.c src/*.c -lm -o /tmp/preview &&
  /tmp/preview res/fonts.bin /tmp/night.ppm zoom=2 hour=22.5 season=3 wait=9)
# Tests (1: sanitizers, touching text, damaged JPEGs; 2: your four EXEs emulated with/without each fix, skipped without GUILD_ORIGINALS):
uv run --no-project --with pytest --with pillow pytest launcher/tests/test_portable.py
GUILD_ORIGINALS=original uv run --no-project --with unicorn --with capstone --with pytest pytest launcher/tests/test_fixes.py
```

Run `"Guild Launcher.exe" --benchmark 4 > timing.txt` from a terminal to measure 300 animated 1200×720 frames in the winter town, using up to four render threads. The benchmark ignores mouse and keyboard input. It reports total frame time, the time within it spent on GDI blits and flushes, and the final frame checksum. Throughput excludes message handling and display refresh.

Use `"Guild Launcher.exe" --uncapped` to run the animated foreground window without the normal frame delay. With multiple render threads, this mode and the benchmark copy the last picture to the window while workers start the next one. Background windows and reduced-motion mode still use normal pacing.

## Files and credits

`src/win32/` (the only part that needs Windows: `launcher` window and loop, `errands` search/start/save, `display`, `pool` threads, `desktop` size and place, `games` discovery, `config` ini, `patch`, `speaker`, `benchmark`, `win` text and paths, `ftol`), `src/{ui,ui_*,page_*}.c` (state/input/animation/drawing, `view.h` is what they share), `src/{charter,vine,initial,candle,seal,seal_shadow}.c` (parchment, its ornaments and the wax), `src/{arms,arms_shapes,arms_paint,arms_relief}.c` (heraldry: design/outlines/in color/in wax), `src/{scene,passes,town,daylight,cloud_shadows,cards}.c` (state/threads/pictures/hours/shadows/edition cards), `src/{sky,heavens,dragon,black_hole,fall}.c` (sky), `src/{life,people,cart,procession,birds,house_windows,street,ship,waterfowl,ferry,fish,rings,bank}.c` (what moves and answers clicks), `src/{effects,light,sparks,fireworks,river,ripples,weather,fog,aurora,celestial}.c` (light/water/weather), `src/{gfx,coverage,fill,picture,image,numbers}.c` (shapes/pixels/arithmetic, `raster.h` is what they share), `src/{art,art_light,jpeg,text,font,sound}.c` (pictures/their light/JPEG/lines of text/letters/mixer), `fixes/fixes.toml` -> `tools/make_fixes.py` -> `src/fix_table.c`, `res/` (`{town,sounds,fonts}.bin`, icon, manifest), [`art/`](art/README.md) (Blender scripts).

Textures/models: [Poly Haven](https://polyhaven.com) (CC0). Fonts: Grenze Gotisch & Alegreya (SIL OFL 1.1, in `res/`). Sounds generated for launcher. Unaffiliated with the rights holders.
