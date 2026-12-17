# Title applied flag

Generated from [`data/actions/he-run-title-grant-event-applied.json`](../../data/actions/he-run-title-grant-event-applied.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Title grant announcement (Titel = title)](he-run-title-grant-event.md)

f_b4 of the title grant action guards the write of the new title byte to the player's own character, so that rebuilding the popup (state 1 back to state 0) does not send the change twice. Kind 0x69 is HE_TITEL_VERGABE (granting of a title) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-title-grant-event-applied)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 3 | `((HE_ACTION_RECORD*) obj)->f_b4.s32` |

Reviewed: a second reader compared every transition with the code.

![Title applied flag](../../svg/actions/he-run-title-grant-event-applied.svg)

```mermaid
stateDiagram-v2
    state "0 Not applied" as s0
    state "1 Applied" as s1
    [*] --> s0
    s0 --> s1: show [own_character]
    s0 --> s0: show
    s1 --> s1: show
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Not applied | `0` | initial | The new title has not been written to the character yet. |  |
| 1 Applied | `1` | normal | The character now carries the new title. cm_RequestChangeAttribute sent field 0xd with the byte at +0xac. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Not applied | show | `own_character` | 1 Applied | First announcement for the player's own character: the title is written to the character record. |  | `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` | `0x0055509c` |
| 1 | 0 Not applied | show |  | 0 Not applied | Another character's title: nothing is written. |  |  | `0x00555068` |
| 2 | 1 Applied | show |  | 1 Applied | The popup is rebuilt after the title was applied: it is not sent again. |  |  | `0x00555076` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `show` | state 0 builds the popup | One pass through state 0 with a popup slot. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `own_character` | input | bool | 1 |  | Character f_b0 is the house's own record. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunTitleGrantEvent` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00554f00` | [`he_RunTitleGrantEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunTitleGrantEvent.c) |
