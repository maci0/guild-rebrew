# CHANGE_BITS check and apply

Generated from [`data/commands/cm-modify-entity-field-bits.json`](../../data/commands/cm-modify-entity-field-bits.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Command 0x19 clears one mask and sets another in a field of 1, 2 or 4 bytes. Its group check refuses to set bit 0x800000 in a Spieler record's flag word at +0x1c8 when that bit is already set.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-modify-entity-field-bits)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 9 | 16 |  |

Reviewed: a second reader compared every transition with the code.

![CHANGE_BITS check and apply](../../svg/commands/cm-modify-entity-field-bits.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Check" as s1
    state "Check passed" as s2
    state "Rejected, returns 1" as s3
    state "Apply" as s4
    state "Width 1" as s5
    state "Width 2" as s6
    state "Width 4" as s7
    state "Other width∶ field untouched" as s8
    [*] --> s0
    s0 --> s1: check
    s1 --> s3: [!found]
    s1 --> s3: [lover_conflict]
    s1 --> s2
    s0 --> s4: exec
    s4 --> s3: [!found]
    s4 --> s5: [width == 1]
    s4 --> s6: [width == 2]
    s4 --> s7: [width == 4]
    s4 --> s8
    s2 --> s0: return
    s3 --> s0: return
    s5 --> s0: return
    s6 --> s0: return
    s7 --> s0: return
    s8 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No flag command is being handled. |  |
| Check |  | choice | Tests in advance whether the flag change is allowed. |  |
| Check passed |  | normal | The flag change is allowed. |  |
| Rejected, returns 1 |  | normal | The record is unknown or the change is not allowed. Nothing changes. |  |
| Apply |  | choice | Finds the record and picks the field size. |  |
| Width 1 | `1` | normal | Flags in a one byte field change. byte &= ~clear mask (+0x20), then byte \|= set mask (+0x1c). |  |
| Width 2 | `2` | normal | Flags in a two byte field change. |  |
| Width 4 | `4` | normal | Flags in a four byte field change, for example a person's status flags. |  |
| Other width: field untouched |  | normal | A malformed command with an unknown field size. Still reports status 1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | check |  | Check | A flag change inside a group is tested in advance. |  |  | `command.c:2744` |
| 1 | Check | automatic | `!found` | Rejected, returns 1 | The person, building or object whose flags should change does not exist. | `ret = 1` |  | `command.c:2746` |
| 2 | Check | automatic | `lover_conflict` | Rejected, returns 1 | A person can have only one lover. Setting the flag a second time is refused. Server log: 'Invalid action on player flags <<pef_GELIEBTE already set>>' (command.c:2723). Geliebte means lover. | `ret = 1` |  | `command.c:2751` |
| 3 | Check | automatic |  | Check passed | Nothing speaks against the change. | `ret = 0` |  | `command.c:2753` |
| 4 | Idle | exec |  | Apply | A flag command arrives for execution. |  |  | `cm_ExModifyEntityFieldBits.c:19` |
| 5 | Apply | automatic | `!found` | Rejected, returns 1 | The person, building or object whose flags should change does not exist. | `ret = 1` |  | `cm_ExModifyEntityFieldBits.c:21` |
| 6 | Apply | automatic | `width == 1` | Width 1 | The flags sit in a one byte field. | `ret = 0` |  | `cm_ExModifyEntityFieldBits.c:26` |
| 7 | Apply | automatic | `width == 2` | Width 2 | The field is two bytes wide. | `ret = 0` |  | `cm_ExModifyEntityFieldBits.c:30` |
| 8 | Apply | automatic | `width == 4` | Width 4 | The field is four bytes wide. | `ret = 0` |  | `cm_ExModifyEntityFieldBits.c:34` |
| 9 | Apply | automatic |  | Other width: field untouched | The size is none of 1, 2 or 4. | `ret = 0` |  | `cm_ExModifyEntityFieldBits.c:39` |
| 10 | Check passed | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `command.c:2753` |
| 11 | Rejected, returns 1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `command.c:2751` |
| 12 | Width 1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExModifyEntityFieldBits.c:42` |
| 13 | Width 2 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExModifyEntityFieldBits.c:42` |
| 14 | Width 4 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExModifyEntityFieldBits.c:42` |
| 15 | Other width: field untouched | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ExModifyEntityFieldBits.c:42` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `check` | group check | cm_CheckCommandGroup tests the command as a member of a group, before any member runs. |
| `exec` | handler | The command reaches the front of the execute queue and its handler is called. |
| `return` | return to caller | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `found` | input | bool | 1 |  | gm_ResolveEntityById succeeded. |
| `width` | input | int | 4 | 0..8 | Dword at +0x18. |
| `lover_conflict` | input | bool | 0 |  | Target is a Spieler record, the field is +0x1c8, the set mask has 0x800000 and the bit is already set. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExModifyEntityFieldBits` | C source | RELOC | GOLDTL `0x004c8cb0` | [`cm_ExModifyEntityFieldBits.c`](../../../../src/Develop/DieGildeAddOn/command/cm_ExModifyEntityFieldBits.c) |
| `cm_ChkChangeBits` | C source | RELOC | GOLDTL `0x004c7250` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExChangeBits` | C source | EXACT | SERVER `0x1000eaa0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ChkChangeBits` | C source | RELOC | SERVER `0x1000cf30` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- Server twins: cm_ChkChangeBits at command.c:2697 and cm_ExChangeBits at command.c:5149.
