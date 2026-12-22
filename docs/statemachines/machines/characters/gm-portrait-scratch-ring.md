# Custom portrait head set ring

Generated from [`data/characters/gm-portrait-scratch-ring.json`](../../data/characters/gm-portrait-scratch-ring.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md)

Characters with a custom portrait name (entity +0x1f4 and portrait id +0x18c) get a head set built on the fly. gm_SelectEntityHeadSet keeps eight scratch head sets and a cursor; each request advances the cursor modulo 8 and overwrites that entry with the name and four copies of the portrait id minus 0x639, so up to eight such head sets are valid at the same time.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-portrait-scratch-ring)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 2 | 3 | `portrait ring cursor (GOLDTL 0x773d60, GOLD 0x6f1bb0)` |

Reviewed: a second reader compared every transition with the code.

![Custom portrait head set ring](../../svg/characters/gm-portrait-scratch-ring.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Pick source" as s1
    [*] --> s0
    s0 --> s1: select
    s1 --> s0: [custom]
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No head set request is running; the cursor names the newest scratch entry. |  |
| Pick source |  | choice | The character is checked for a custom portrait. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | select |  | Pick source | Code that draws or spawns a character asks for its head set. |  |  | `gm_SelectEntityHeadSet.c:45` |
| 1 | Pick source | automatic | `custom` | Idle | The next scratch entry is overwritten with this character's portrait and returned. The entry handed out eight requests earlier is reused, so a caller must not keep the pointer for long. | `cursor = (cursor + 1) % 8` |  | `0x004fdaa8` |
| 2 | Pick source | automatic |  | Idle | Characters of kind 0x11 get one of three fixed head sets at random; characters selected by the entity bytes +0x164 or +0x165 and all others get an entry of the fixed head set tables, and the ring is not touched. What the bytes +0x164 and +0x165 stand for is not named in the code. |  |  | `gm_SelectEntityHeadSet.c:76` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `select` | gm_SelectEntityHeadSet(entity) | Code that draws or spawns a character asks for its head set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `custom` | input | bool | 1 |  | The character has a custom portrait name and its portrait id is not -1. Children below the age limit and characters without a custom portrait take the fixed tables and leave the ring alone. |
| `cursor` | internal | int | 0 | 0..7 | Index of the scratch head set filled last. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_SelectEntityHeadSet` | native disassembly | NEAR_MATCHING | GOLDTL `0x004fda30` | [`gm_SelectEntityHeadSet.c`](../../../../src/Develop/DieGildeAddOn/game/gm_SelectEntityHeadSet.c) |
| `gm_SelectEntityHeadSet` | native disassembly | SIZE_MISMATCH | GOLD `0x004fb390` | [`gm_LookupPortraitSpec.c`](../../../../src/Develop/DieGildeAddOn/game/gm_LookupPortraitSpec.c) |

## Notes

- gm_SelectEntityHeadSet is NEAR_MATCHING; the cursor update was checked in GOLDTL native code at 0x004fdaa8..0x004fdac0 (load 0x773d60, add 1, signed modulo 8, store).
- GOLD names the function gm_SelectEntityHeadSet (NEAR_MATCHING) and keeps the cursor at 0x6f1bb0 and the entries at 0x91ac40; the cursor update was checked in GOLD native code at 0x004fb408..0x004fb420.
