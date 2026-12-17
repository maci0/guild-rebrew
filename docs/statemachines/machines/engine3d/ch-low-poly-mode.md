# Low poly character mode

Generated from [`data/engine3d/ch-low-poly-mode.json`](../../data/engine3d/ch-low-poly-mode.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Display device and options](map-engine3d-device.md) / [Apply graphics options to the engine](d3-graphics-options-apply.md)

ch_SetLowPolyMode applies the character detail option to every character slot and stores ch_LowPolyMode = 2 - option. Characters either get a low poly stand-in model for distant views or lose it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-low-poly-mode)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 3 | `ch_LowPolyMode` |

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
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 2 Stand-ins on (option 0) | `2` | normal | Every character has a low poly stand-in. ch_Updatelowpoly treats values other than 1 differently from 1 (ch_Updatelowpoly.c:281); the exact visual difference was not read. |  |
| 1 Stand-ins on (option 1) | `1` | normal | Every character has a low poly stand-in, in the variant ch_Updatelowpoly selects for value 1. |  |
| 0 Stand-ins off (option 2) | `0` | initial | Characters are always drawn with their full model; ch_CreateMesh and ch_Updatelowpoly skip the low poly path. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | set | `mode == 0` | 2 Stand-ins on (option 0) | Lowest character detail: each character without a stand-in gets one built in its own scene context. |  | `d3_SelectSceneContext` `ch_LeaveLowPolyUnchanged` `ch_Updatelowpoly` | `ch_SetLowPolyMode.c:34` |
| 1 | any state | set | `mode == 1` | 1 Stand-ins on (option 1) | Medium character detail: stand-ins are built the same way, only the stored mode differs. |  | `d3_SelectSceneContext` `ch_LeaveLowPolyUnchanged` `ch_Updatelowpoly` | `ch_SetLowPolyMode.c:34` |
| 2 | any state | set | `mode == 2` | 0 Stand-ins off (option 2) | Highest character detail: each character's stand-in object (+0x22c) loses its animation and is destroyed. |  | `d3_SelectSceneContext` `d3_RemoveObjectAnim` `d3_DestroyObject` | `ch_SetLowPolyMode.c:27` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set` | ch_SetLowPolyMode(mode) | The character detail option is applied to all characters. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 0 | 0..2 | Argument, the character detail option. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_SetLowPolyMode` | C source | RELOC | GOLDTL `0x00403330` | [`ch_SetLowPolyMode.c`](../../../../src/Develop/Units/d3/ch_SetLowPolyMode.c) |

## Notes

- The function loops over all 0x300 character slots, selects each character's scene context quietly and restores the previous context at the end.
- The value before the first call was not established; the simulator starts at 0.
- For an argument above 2 no stand-in work is done but 2 - mode is still stored.
