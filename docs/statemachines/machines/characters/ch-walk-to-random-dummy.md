# Walk to random dummy (kind 57)

Generated from [`data/characters/ch-walk-to-random-dummy.json`](../../data/characters/ch-walk-to-random-dummy.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character action dispatch](ch-action-queue.md)

Handler of action kind 57. Its single working call picks a random dummy object of the room, inserts a walk action (kind 0x2d) to it in front of itself and removes its own entry.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-walk-to-random-dummy)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 2 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![Walk to random dummy (kind 57)](../../svg/characters/ch-walk-to-random-dummy.svg)

```mermaid
stateDiagram-v2
    state "New entry (call counter 0)" as s0
    state "Entry removed" as s1
    [*] --> s0
    s0 --> s1: tick [!ctx_match]
    s0 --> s1: tick [dummy_found && cell_found]
    s0 --> s1: tick
    s1 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| New entry (call counter 0) | `zustand 0` | initial | The action was queued and no target marker is chosen yet. |  |
| Entry removed |  | final | The action replaced itself with a walk, or gave up, and left the queue. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | New entry (call counter 0) | tick | `!ctx_match` | Entry removed | The character is no longer in the room (scene context) the action was queued for, so the action is dropped. |  | `ch_DeleteAction` | `ch_WalkToRandomDummy:20` |
| 1 | New entry (call counter 0) | tick | `dummy_found && cell_found` | Entry removed | A walk to a random dummy marker of the room is queued in front of this entry, labeled Walk2RndDummy at +0x70, and this entry leaves the queue. | `walk_inserted = 1` | `d3_SelectUniverse` `ch_GetPossibleEntryDummy` `d3r_World` `d3sm_3D2SuperMap` `ch_InsertAction` `ch_DeleteAction` | `ch_WalkToRandomDummy:28` |
| 2 | New entry (call counter 0) | tick |  | Entry removed | The room has no dummy marker, the character has no supermap, or the marker lies off the supermap, so no walk is queued and the action is dropped. |  | `d3_SelectUniverse` `ch_GetPossibleEntryDummy` `ch_DeleteAction` | `ch_WalkToRandomDummy:36` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | ch_WalkToRandomDummy() | The per frame run of this action while it is the head of the character's queue. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ctx_match` | input | bool | 1 |  | Context index of the character's scene equals the entry parameter (+0x30). |
| `dummy_found` | input | bool | 1 |  | ch_GetPossibleEntryDummy returned an object and the character has a supermap. |
| `cell_found` | input | bool | 1 |  | d3sm_3D2SuperMap mapped the dummy position. |
| `walk_inserted` | output | bool | 0 |  | A walk action with flag 0x10 and the exact dummy position was inserted. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_WalkToRandomDummy` | C source | EXACT | GOLDTL `0x0040b7f0` | [`character.c`](../../../../src/Develop/Units/character/character.c) |

## Notes

- The Gold and Gold T&L entry selector uses a 132-byte result buffer with 32 pointers followed by the count at offset 128.
- A call with a call counter other than 0 returns at once (ch_WalkToRandomDummy:13). Every path of the first call removes the entry, so that case was not reached in the traced code.
- ch_InsertAction can return 0 (no free queue entry, or a target cell it rejects); ch_WalkToRandomDummy:29 then writes through the null pointer. That path is not modelled.
