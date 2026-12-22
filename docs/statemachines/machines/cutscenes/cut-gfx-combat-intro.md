# Combat intro flight and battle music

Generated from [`data/cutscenes/cut-gfx-combat-intro.json`](../../data/cutscenes/cut-gfx-combat-intro.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md)

Plays the camera flight that opens a fight. It first replaces the music with one of five battle tracks picked by a roll, refreshes weather and daylight, then runs the intro script with the overlay hidden.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-gfx-combat-intro)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Combat intro flight and battle music](../../svg/cutscenes/cut-gfx-combat-intro.svg)

```mermaid
stateDiagram-v2
    state "Hide overlay" as s0
    state "Pick music" as s1
    state "Weather and light" as s2
    state "Intro flight" as s3
    state "Overlay back" as s4
    [*] --> s0
    s0 --> s1: advance
    s1 --> s2: [!music_enabled]
    s1 --> s2: [roll ＜ 20]
    s1 --> s2: [roll ＜ 40]
    s1 --> s2: [roll ＜ 60]
    s1 --> s2: [roll ＜ 80]
    s1 --> s2
    s2 --> s3: advance [script_found]
    s2 --> s4: advance
    s3 --> s4: advance
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Hide overlay |  | initial | The interface is hidden so only the 3D scene shows. |  |
| Pick music |  | choice | A battle track is chosen when music is on. |  |
| Weather and light |  | normal | Frame loop flags are set to 0x7d6c6 and sky, weather and daylight are refreshed. |  |
| Intro flight |  | normal | The script cutscenes\kampf\Kampf_Intro_Fluege.esc moves the camera; the player can cancel it. |  |
| Overlay back |  | final | The interface is shown again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Hide overlay | advance |  | Pick music | The overlay is switched off. | `overlay_hidden = 1` |  | `cut_RunGfxCutscene.c:26` |
| 1 | Pick music | automatic | `!music_enabled` | Weather and light | Music is switched off in the options, so no track is forced. |  |  | `cut_RunGfxCutscene.c:27` |
| 2 | Pick music | automatic | `roll < 20` | Weather and light | Roll below 20: Krieg. | `track = 1` | `gm_RandomMod` `msx_OverrideMusicTrack` | `cut_RunGfxCutscene.c:29` |
| 3 | Pick music | automatic | `roll < 40` | Weather and light | Roll 20 to 39: Ruestet Euch. | `track = 2` | `gm_RandomMod` `msx_OverrideMusicTrack` | `cut_RunGfxCutscene.c:32` |
| 4 | Pick music | automatic | `roll < 60` | Weather and light | Roll 40 to 59: Flucht. | `track = 3` | `gm_RandomMod` `msx_OverrideMusicTrack` | `cut_RunGfxCutscene.c:35` |
| 5 | Pick music | automatic | `roll < 80` | Weather and light | Roll 60 to 79: Der Seuchenzug. | `track = 4` | `gm_RandomMod` `msx_OverrideMusicTrack` | `cut_RunGfxCutscene.c:38` |
| 6 | Pick music | automatic |  | Weather and light | Roll 80 to 99: Am kuehlen Grabe. | `track = 5` | `gm_RandomMod` `msx_OverrideMusicTrack` | `cut_RunGfxCutscene.c:41` |
| 7 | Weather and light | advance | `script_found` | Intro flight | The intro script was loaded and starts. |  | `d3_UpdateWeatherAndSkyBlend` `d3_UpdateDaylightPhase` `evt_LoadGfxScript` `evt_RunScript` | `cut_RunGfxCutscene.c:48` |
| 8 | Weather and light | advance |  | Overlay back | The script is missing, so the flight is skipped. | `overlay_hidden = 0` | `d3_UpdateWeatherAndSkyBlend` `d3_UpdateDaylightPhase` `evt_LoadGfxScript` | `cut_RunGfxCutscene.c:49` |
| 9 | Intro flight | advance |  | Overlay back | The flight ended or was cancelled. | `overlay_hidden = 0` | `evt_WaitAndCancelScript` | `cut_RunGfxCutscene.c:51` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `advance` | next step | The current step returns. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `music_enabled` | input | bool | 1 |  | msx_MusicEnabled, the player's music option. |
| `roll` | input | int | 0 | 0..99 | gm_RandomMod(100), a roll from 0 to 99 that picks the track. |
| `script_found` | input | bool | 1 |  | The intro script file could be loaded. |
| `track` | output | int | 0 | 0 = none, 1 = cd2 Krieg, 2 = cd1 RuestetEuch, 3 = cd1 Flucht, 4 = cd2 DerSeuchenzug, 5 = cd2 AmKuehlenGrabe | Battle track that was started. |
| `overlay_hidden` | output | bool | 0 |  | d2_SuppressOverlay: the 2D interface is hidden during the flight. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_RunGfxCutscene` | C source | RELOC | GOLDTL `0x004d2e60` | [`cut_RunGfxCutscene.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunGfxCutscene.c) |

## Notes

- The matching outro (cut_RunCombatFlightOutro) is a transition of cut-combat-cutscene.
- Track names are the mp3 symbol names; the files were not opened.
