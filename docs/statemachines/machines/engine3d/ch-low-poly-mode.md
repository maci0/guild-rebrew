# Low poly character mode

Generated from [`data/engine3d/ch-low-poly-mode.json`](../../data/engine3d/ch-low-poly-mode.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Display device and options](map-engine3d-device.md) / [Apply graphics options to the engine](d3-graphics-options-apply.md)

ch_SetLowPolyMode applies the character detail option to every character slot and stores ch_LowPolyMode = 2 - option. Characters either get a low poly stand-in model for distant views or lose it. A cutscene forces 0 while it runs and puts the previous value back afterwards.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-low-poly-mode)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 9 | `ch_LowPolyMode` |

Reviewed: a second reader compared every transition with the code.

![Low poly character mode](../../svg/engine3d/ch-low-poly-mode.svg)

```mermaid
stateDiagram-v2
    state "2 Stand-ins on (option 0)" as s0
    state "1 Stand-ins on (option 1)" as s1
    state "0 Stand-ins off (option 2)" as s2
    state "any state" as any_state
    [*] --> s2
    any_state --> s0: set [mode == 0]
    any_state --> s1: set [mode == 1]
    any_state --> s2: set [mode == 2]
    s0 --> s2: cutscene-start
    s1 --> s2: cutscene-start
    s2 --> s2: cutscene-start
    any_state --> s0: cutscene-end [saved == 2]
    any_state --> s1: cutscene-end [saved == 1]
    any_state --> s2: cutscene-end [saved == 0]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 2 Stand-ins on (option 0) | `2` | normal | Every character has a low poly stand-in. ch_Updatelowpoly treats values other than 1 differently from 1 (ch_Updatelowpoly.c:280); the exact visual difference was not read. |  |
| 1 Stand-ins on (option 1) | `1` | normal | Every character has a low poly stand-in, in the variant ch_Updatelowpoly selects for value 1. |  |
| 0 Stand-ins off (option 2) | `0` | initial | Characters are always drawn with their full model; ch_CreateMesh and ch_Updatelowpoly skip the low poly path. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | set | `mode == 0` | 2 Stand-ins on (option 0) | Lowest character detail: each character without a stand-in gets one built in its own scene context. |  | `d3_SelectSceneContext` `ch_LeaveLowPolyUnchanged` `ch_Updatelowpoly` | `ch_SetLowPolyMode.c:35` |
| 1 | any state | set | `mode == 1` | 1 Stand-ins on (option 1) | Medium character detail: stand-ins are built the same way, only the stored mode differs. |  | `d3_SelectSceneContext` `ch_LeaveLowPolyUnchanged` `ch_Updatelowpoly` | `ch_SetLowPolyMode.c:35` |
| 2 | any state | set | `mode == 2` | 0 Stand-ins off (option 2) | Highest character detail: each character's stand-in object (+0x22c) loses its animation and is destroyed. |  | `d3_SelectSceneContext` `d3_RemoveObjectAnim` `d3_DestroyObject` | `ch_SetLowPolyMode.c:28` |
| 3 | 2 Stand-ins on (option 0) | cutscene-start |  | 0 Stand-ins off (option 2) | Cutscene characters are drawn without low poly stand-ins; the current mode is kept for later. | `saved = 2` |  | `0x004e5cbf` |
| 4 | 1 Stand-ins on (option 1) | cutscene-start |  | 0 Stand-ins off (option 2) | Cutscene characters are drawn without low poly stand-ins; the current mode is kept for later. | `saved = 1` |  | `0x004e5cbf` |
| 5 | 0 Stand-ins off (option 2) | cutscene-start |  | 0 Stand-ins off (option 2) | Cutscene characters are drawn without low poly stand-ins; the current mode is kept for later. | `saved = 0` |  | `0x004e5cbf` |
| 6 | any state | cutscene-end | `saved == 2` | 2 Stand-ins on (option 0) | After the cutscene the mode the player had before is restored. |  | `cut_DestroyAllActiveCharacters` | `0x004e5ee3` |
| 7 | any state | cutscene-end | `saved == 1` | 1 Stand-ins on (option 1) | After the cutscene the mode the player had before is restored. |  | `cut_DestroyAllActiveCharacters` | `0x004e5ee3` |
| 8 | any state | cutscene-end | `saved == 0` | 0 Stand-ins off (option 2) | After the cutscene the mode the player had before is restored. |  | `cut_DestroyAllActiveCharacters` | `0x004e5ee3` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set` | ch_SetLowPolyMode(mode) | The character detail option is applied to all characters. |
| `cutscene-start` | cut_ExecuteCutscene: start | A cutscene begins playing after its screen fade. |
| `cutscene-end` | cut_ExecuteCutscene: end | The cutscene has ended and its characters are destroyed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 0 | 0..2 | Argument, the character detail option. |
| `saved` | internal | int | 0 | 0..2 | Local copy of ch_LowPolyMode that cut_ExecuteCutscene reads at entry (0x004e5a0e) and writes back after the cutscene (0x004e5ee3). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_SetLowPolyMode` | C source | RELOC | GOLDTL `0x00403330` | [`ch_SetLowPolyMode.c`](../../../../src/Develop/DieGildeAddOn/game/ch_SetLowPolyMode.c) |
| `cut_ExecuteCutscene` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004e5a00` | [`cut_ExecuteCutscene.c`](../../../../src/Develop/DieGildeAddOn/game/cut_ExecuteCutscene.c) |

## Notes

- The function loops over all 0x300 character slots, selects each character's scene context quietly and restores the previous context at the end.
- ch_LowPolyMode (0x006b5c34) lies in the initialized part of .data with the value 0, so before the first call characters have no stand-ins. Besides ch_SetLowPolyMode only cut_ExecuteCutscene writes it: 0 at 0x004e5cbf (cut_ExecuteCutscene.c:342) and the value read at entry back at 0x004e5ee3 (cut_ExecuteCutscene.c:424), skipped when the cutscene leaves through the jump at 0x004e5ed5.
- For an argument above 2 no stand-in work is done but 2 - mode is still stored.
