# Preset character slot state on load

Generated from [`data/loadsave/ls-avatar-slot-restore.json`](../../data/loadsave/ls-avatar-slot-restore.json). Do not edit.

[Atlas](../../README.md) / [loadsave](README.md) / [All systems of the game](../app/game-systems.md) / [Saving and loading overview](loadsave-overview.md) / [ls_LoadSavegame read sequence](ls-load-savegame.md)

While ls_LoadAvatarStates reads the saved avatar list, each of the 32 preset character slots is first marked unseen. A saved record with the slot's key restores its state. Slots that no record named end with state 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ls-avatar-slot-restore)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 5 | `gm_PresetCharacterSlots[n].state` |

Reviewed: a second reader compared every transition with the code.

![Preset character slot state on load](../../svg/loadsave/ls-avatar-slot-restore.svg)

```mermaid
stateDiagram-v2
    state "Before load" as s0
    state "Unseen" as s1
    state "Restored" as s2
    state "Defaulted" as s3
    [*] --> s0
    s0 --> s1: load-begins
    s1 --> s2: record-matches
    s2 --> s2: record-matches
    s1 --> s3: records-done
    s2 --> s2: records-done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Before load |  | initial | The slot holds whatever the running game had. |  |
| Unseen | `0xff` | normal | The slot waits for a saved record. 0xff is a marker that no real state uses. |  |
| Restored |  | normal | The preset character is in the state the save recorded. |  |
| Defaulted | `0` | normal | The save does not know this preset character, so it starts as unused. The text "Avatar not found in savegame" is formatted with the slot name. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Before load | load-begins |  | Unseen | Every slot is marked so that missing records can be found afterwards. | `state = 0xff` |  | `ls_LoadAvatarStates.c:30` |
| 1 | Unseen | record-matches |  | Restored | The save names this preset character and its state is taken over. | `state = saved_state` |  | `ls_LoadAvatarStates.c:41` |
| 2 | Restored | record-matches |  | Restored | A second record with the same key overwrites the first. | `state = saved_state` |  | `ls_LoadAvatarStates.c:41` |
| 3 | Unseen | records-done |  | Defaulted | The savegame does not mention this preset character, so nobody uses it yet (state 0). | `state = 0` |  | `ls_LoadAvatarStates.c:61` |
| 4 | Restored | records-done |  | Restored | A restored slot is left alone. |  |  | `ls_LoadAvatarStates.c:55` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `load-begins` | Avatar block starts | The record count was read. |
| `record-matches` | Record with this slot's key | A saved key equals gm_PresetCharacterSlots[n].key. |
| `records-done` | All records read | The final pass over the 32 slots. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `saved_state` | input | int | 1 | 0..254 | State byte of the matching saved record. |
| `state` | output | int | 0 | 0 = free preset character, 1 = preset character in use, 255 = unseen marker | The slot's state byte. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ls_LoadAvatarStates` | C source | RELOC | GOLDTL `0x004ef0d0` | [`ls_LoadAvatarStates.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_LoadAvatarStates.c) |

## Notes

- State values: 0 means the preset character is still free, 1 means it is in use. gm_PickUnusedPresetCharacter (GOLDTL 0x004eef70, RELOC) starts at a random slot, takes the first one with state 0 and sets it to 1; its only GOLDTL caller is gm_AllocClientSpieler (0x0050a99f) when it creates an entity of type 0x10. gm_CountUnusedPresetCharacters (0x004eefe0, RELOC) counts the slots with state 0. The static table at 0x68e020 starts with every state at 0. 0xff exists only during loading. No other value is written.
- A saved record whose key matches no slot only produces a formatted text (ls_LoadAvatarStates.c:51). A count other than 32 does the same (ls_LoadAvatarStates.c:27). Both texts are built with sprintf and not passed on.
- A read failure in the middle returns 0 and leaves the remaining slots at 0xff (ls_LoadAvatarStates.c:33).
