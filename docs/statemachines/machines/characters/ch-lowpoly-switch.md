# Low poly model switch

Generated from [`data/characters/ch-lowpoly-switch.json`](../../data/characters/ch-lowpoly-switch.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character update pass (ch_Update)](ch-update-frame.md)

A character can carry a second, low poly model (+0x22c). ch_Updatelowpoly decides on every call which of the two models is shown: by the global low poly mode, the force flag, the camera distance in the city and whether the character is in the rendered sector.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-lowpoly-switch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Low poly model switch](../../svg/characters/ch-lowpoly-switch.svg)

```mermaid
stateDiagram-v2
    state "High poly model shown" as s0
    state "Low poly model shown" as s1
    state "Neither model shown" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s2: update [mode == 0 && hidden]
    any_state --> s0: update [mode == 0]
    any_state --> s1: update [forced]
    any_state --> s2: update [in_city && mode == 1 && camera_near && hidden]
    any_state --> s0: update [in_city && mode == 1 && camera_near]
    any_state --> s1: update [in_city && in_sector && !hidden]
    any_state --> s2: update [in_city]
    any_state --> s0: update [in_sector && !hidden]
    any_state --> s2: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| High poly model shown |  | initial | The detailed model is drawn. |  |
| Low poly model shown |  | normal | The simple model is drawn, as for distant characters in the city. | [Low poly walk clip](ch-lowpoly-walk-anim.md) |
| Neither model shown |  | normal | The character is not drawn at all. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | update | `mode == 0 && hidden` | Neither model shown | Simple models are switched off and the character is hidden, so nothing is drawn. |  |  | `character_c/ch_Updatelowpoly.c:378` |
| 1 | any state | update | `mode == 0` | High poly model shown | Simple models are switched off, so the detailed model is always used. |  | `d3_SetObjectVisible` | `character_c/ch_Updatelowpoly.c:379` |
| 2 | any state | update | `forced` | Low poly model shown | The hidden flag is not checked on this path. |  | `d3_SetObjectVisible` | `character_c/ch_Updatelowpoly.c:264` |
| 3 | any state | update | `in_city && mode == 1 && camera_near && hidden` | Neither model shown | The camera is close in the city but the character is hidden, so nothing is drawn. |  |  | `character_c/ch_Updatelowpoly.c:318` |
| 4 | any state | update | `in_city && mode == 1 && camera_near` | High poly model shown | The camera is close to the character in the city, so the detailed model is used. |  | `d3_SetObjectVisible` | `character_c/ch_Updatelowpoly.c:319` |
| 5 | any state | update | `in_city && in_sector && !hidden` | Low poly model shown | The low poly node follows the position (tolerance 2.0) and rotation (tolerance 0.05) of the high poly node. |  | `d3_SetObjectVisible` `d3_SetNodePosition` `d3_SetObjectRotation` | `character_c/ch_Updatelowpoly.c:292` |
| 6 | any state | update | `in_city` | Neither model shown | The character is in the city but hidden or outside the drawn sector, so both models are off. |  | `d3_SetObjectVisible` | `character_c/ch_Updatelowpoly.c:297` |
| 7 | any state | update | `in_sector && !hidden` | High poly model shown | The character is in a drawn indoor scene, so the detailed model is used. |  | `d3_SetObjectVisible` | `character_c/ch_Updatelowpoly.c:368` |
| 8 | any state | update |  | Neither model shown | The character is hidden or outside the drawn scene, so both models are off. |  | `d3_SetObjectVisible` | `character_c/ch_Updatelowpoly.c:373` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | ch_Updatelowpoly() | The per frame character update decides which of the character's two models is drawn. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 1 | 0 = off, 1 = by camera distance, 2 = always low in the city | ch_LowPolyMode. |
| `forced` | input | bool | 0 |  | Character flag 0x200. |
| `in_city` | input | bool | 1 |  | Character scene is d3_Universes. |
| `camera_near` | input | bool | 1 |  | d3_ActiveCamera exists and is closer than 1500 units. |
| `in_sector` | input | bool | 1 |  | Scene id and sector equal the rendered ones, or the sector is 0. |
| `hidden` | input | bool | 0 |  | Character flag 0x20. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_Updatelowpoly` | C source | RELOC | GOLDTL `0x004033e0` | [`ch_Updatelowpoly.c`](../../../../src/Develop/DieGildeAddOn/game/character_c/ch_Updatelowpoly.c) |
| `ch_SetVisible` | C source | RELOC | GOLDTL `0x00402a00` | [`ch_SetVisible.c`](../../../../src/Develop/DieGildeAddOn/game/ch_SetVisible.c) |
| `ch_LeaveLowPolyUnchanged` | C source | EXACT | GOLDTL `0x00403870` | [`ch_LeaveLowPolyUnchanged.c`](../../../../src/Develop/DieGildeAddOn/game/ch_LeaveLowPolyUnchanged.c) |

## Sub-machines

- [Low poly walk clip](ch-lowpoly-walk-anim.md): In the city the low poly model plays its own walk clip while the high poly model has a walk or cart clip. ch_Updatelowpoly attaches the clip, copies the playback speed each call and removes it when the character stops. A failed attach sets flag 0x80 and disables the feature for this character.

## Notes

- Visibility is only switched when the node's field +0x218 shows that a change is needed (1 means currently hidden).
- GOLD (0x00402ba0, lines 28 to 178 of the file) also calls d3_UpdateObjectLighting after showing a model and uses model offsets +0x200, +0x84, +0x1c and +0x7c where GOLDTL uses +0x204, +0x390, +0x328 and +0x388.
- ch_LeaveLowPolyUnchanged (GOLDTL 0x00403870) is a three byte function that returns 0.
- The low poly walk clip handling (ch-lowpoly-walk-anim, ch_Updatelowpoly.c:325) runs on every city path, also when the camera is near and the detailed model is shown, but not on the forced path, which returns at ch_Updatelowpoly.c:271.
- ch_SetVisible calls ch_Updatelowpoly after changing flag 0x20 (ch_SetVisible.c:66).
