# Guild Launcher

![Guild Launcher: charter settings left, lit winter town right](screenshot.webp)

C89 (VC6 SP5 + Processor Pack) launcher for *Europa 1400: The Guild* / *Die Gilde* Gold Edition. Discovers installations, launches all four clients, and applies optional in-memory bug fixes (requires your own game copy).

- **Play**: EN/DE, T&L (D3D8) or Classic (DD), fullscreen/window, resolution. Wax seal = Play button; its coat of arms hashes rules-changing fixes so MP players can verify matching rulesets.
- **Fixes**: 24 toggleable fixes (vine leaves count them); `ai-study-student` and `combat-target-score` default off because they change balance (stronger rivals; fighters choose targets better).
- **Settings / Games**: volumes, intro, mouse, MP names/join-on-start, detected copies + manual folder picker.

## Behavior and compatibility

Never modifies game EXEs: starts suspended, verifies expected bytes at every patch site (aborting with a message on any mismatch), patches memory, and resumes. Writes settings to `game.ini` (fixing crash-causing empty `Server` and missing paths; backs up first run to `game.ini.before-launcher`); stores own config in `%APPDATA%\Guild Launcher\launcher.ini`.

- **GOG (EN/DE)**: start + fixes. **Steam**: start only (Steam's wrapper hides the bytes before start). **Others**: start; fixes only for the four known EXEs.
- **Keys**: `Tab`/`Shift+Tab`/arrows (focus), `Ctrl+Tab`/`Ctrl+Shift+Tab` (page), `Space` (toggle), `Enter` (activate/play), `PgUp`/`PgDn`/`Home`/`End` (scroll fixes).
- Town tracks system clock/season (the "Keep the town alive" switch stops motion; Windows' no-animation setting starts it still; several scene elements are clickable).

## Build and test

Needs [build guide](../docs/build.md) env + PP image:

```sh
launcher/build.sh   # -> build/launcher/Guild Launcher.exe
# Portable GCC renderer preview:
(cd launcher && gcc -O2 tools/preview.c $(ls src/*.c | grep -vE 'launcher|games|config|patch|speaker|ftol') -lm -o /tmp/preview &&
  /tmp/preview res/fonts.bin /tmp/night.ppm zoom=2 hour=22.5 season=3 wait=9)
# Tests (1: sanitizers, touching text, damaged JPEGs; 2: emulates your four EXEs with/without each fix, skipped without GUILD_ORIGINALS):
uv run --no-project --with pytest --with pillow pytest launcher/tests/test_portable.py
GUILD_ORIGINALS=original uv run --no-project --with unicorn --with capstone --with pytest pytest launcher/tests/test_fixes.py
```

## Files and credits

`src/{launcher,games,config,patch,speaker}.c` (Win32/discovery/ini/patching/audio), `src/{ui,charter,seal,arms}.c` (UI/heraldry), `src/{scene,town,life,effects,heavens}.c` (town/weather/sky), `src/{art,jpeg,gfx,text,sound}.c` (render/JPEG/mixer), `fixes/fixes.toml` -> `tools/make_fixes.py` -> `src/fix_table.c`, `res/` (`{town,sounds,fonts}.bin`, icon, manifest), [`art/`](art/README.md) (Blender scripts).

Textures/models: [Poly Haven](https://polyhaven.com) (CC0). Fonts: Grenze Gotisch & Alegreya (SIL OFL 1.1, in `res/`). Sounds generated for launcher. Unaffiliated with game rights holders.
