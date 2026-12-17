# Low poly walk clip

Generated from [`data/characters/ch-lowpoly-walk-anim.json`](../../data/characters/ch-lowpoly-walk-anim.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character update pass (ch_Update)](ch-update-frame.md) / [Low poly model switch](ch-lowpoly-switch.md)

In the city the low poly model plays its own walk clip while the high poly model has a walk or cart clip. ch_Updatelowpoly attaches the clip, copies the playback speed each call and removes it when the character stops. A failed attach sets flag 0x80 and disables the feature for this character.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-lowpoly-walk-anim)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Low poly walk clip](../../svg/characters/ch-lowpoly-walk-anim.svg)

```mermaid
stateDiagram-v2
    state "No low poly clip" as s0
    state "Low poly walk clip attached" as s1
    state "Attach failed (flag 0x80)" as s2
    [*] --> s0
    s0 --> s1: update [cur_walk && attach_ok]
    s0 --> s2: update [cur_walk]
    s0 --> s0: update
    s1 --> s0: update [!cur_anim]
    s1 --> s1: update
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No low poly clip | `model +0x390 = 0` | initial | The simple model plays no clip. |  |
| Low poly walk clip attached | `model +0x390 set` | normal | The simple model plays its own walk clip in step with the detailed model. |  |
| Attach failed (flag 0x80) |  | final | The walk clip for the simple model is missing, so the simple model never animates. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No low poly clip | update | `cur_walk && attach_ok` | Low poly walk clip attached | The clip starts at the current frame of the high poly clip. |  | `d3_FindAnimByName` `d3_LoadAnimStream` `d3_AttachAnimationToContext` | `character_c/ch_Updatelowpoly.c:353` |
| 1 | No low poly clip | update | `cur_walk` | Attach failed (flag 0x80) | The character walks but the walk clip of the simple model could not be attached. |  | `d3_FindAnimByName` `d3_LoadAnimStream` `d3_AttachAnimationToContext` | `character_c/ch_Updatelowpoly.c:356` |
| 2 | No low poly clip | update |  | No low poly clip | The character does not walk, so the simple model needs no clip. |  |  | `character_c/ch_Updatelowpoly.c:336` |
| 3 | Low poly walk clip attached | update | `!cur_anim` | No low poly clip | The character stopped, so the simple model's walk clip is removed. |  | `d3_RemoveObjectAnim` | `character_c/ch_Updatelowpoly.c:364` |
| 4 | Low poly walk clip attached | update |  | Low poly walk clip attached | Playback speed (+0x60 of the clip) is copied. |  |  | `character_c/ch_Updatelowpoly.c:368` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | ch_Updatelowpoly() | Only the city branch with low poly model data reaches this code. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cur_walk` | input | bool | 0 |  | Current clip (+0x70) exists and its stream name contains gehen or karren_ziehen. |
| `cur_anim` | input | bool | 0 |  | Current clip (+0x70) exists. |
| `attach_ok` | input | bool | 1 |  | d3_AttachAnimationToContext returned a clip for gehen_<model>_LOW.baf. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_Updatelowpoly` | C source | RELOC | GOLDTL `0x004033e0` | [`ch_Updatelowpoly.c`](../../../../src/Develop/DieGildeAddOn/game/character_c/ch_Updatelowpoly.c) |

## Notes

- Flag 0x80 is never cleared in the reconstructed C, so failed is modeled as final.
