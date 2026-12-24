# Election candidate list (command 0x54)

Generated from [`data/commands/cm-election-join-leave.json`](../../data/commands/cm-election-join-leave.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Command 0x54 edits the four candidate slots of an office building's election object (prototype 0x12d). The action code is 'join', 'leav' or 'cler'. The group check and the handler repeat the same tests.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-election-join-leave)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 12 | `election object slots at +0x1c .. +0x28` |

Reviewed: a second reader compared every transition with the code.

![Election candidate list (command 0x54)](../../svg/commands/cm-election-join-leave.svg)

```mermaid
stateDiagram-v2
    state "Player not in the list" as s0
    state "Player holds a candidate slot" as s1
    [*] --> s0
    s0 --> s1: join [list_ok && free_slots ＞ 0]
    s0 --> s0: join
    s1 --> s1: join
    s1 --> s0: leave [list_ok]
    s1 --> s1: leave
    s0 --> s0: leave
    s1 --> s0: clear [list_ok && !owner_blocks]
    s1 --> s1: clear
    s0 --> s0: clear [list_ok && !owner_blocks]
    s0 --> s0: clear
    s1 --> s1: other
    s0 --> s0: other
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Player not in the list |  | initial | The character is not standing for this office. |  |
| Player holds a candidate slot |  | normal | The character is one of up to four candidates for this office. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Player not in the list | join | `list_ok && free_slots > 0` | Player holds a candidate slot | The character announces its candidacy and a slot is free. | `free_slots--`<br>`ret = 0` |  | `cm_ExJoinLeaveElection:42` |
| 1 | Player not in the list | join |  | Player not in the list | The candidacy is refused. No building, no election object, or all four slots taken. | `ret = 1` |  | `cm_ExJoinLeaveElection:37` |
| 2 | Player holds a candidate slot | join |  | Player holds a candidate slot | The character is already a candidate, so a second slot is refused. | `ret = 1` |  | `cm_ExJoinLeaveElection:28` |
| 3 | Player holds a candidate slot | leave | `list_ok` | Player not in the list | The character withdraws its candidacy. | `free_slots++`<br>`ret = 0` |  | `cm_ExJoinLeaveElection:66` |
| 4 | Player holds a candidate slot | leave |  | Player holds a candidate slot | The office building or its election record is missing, so the withdrawal fails. | `ret = 1` |  | `cm_ExJoinLeaveElection:52` |
| 5 | Player not in the list | leave |  | Player not in the list | The character tries to withdraw without being a candidate, so the command is refused. | `ret = 1` |  | `cm_ExJoinLeaveElection:61` |
| 6 | Player holds a candidate slot | clear | `list_ok && !owner_blocks` | Player not in the list | The candidacy is removed from outside, for example when the character can no longer stand. Every slot that holds the player id is set to -1. | `free_slots++`<br>`ret = 0` |  | `cm_ExJoinLeaveElection:103` |
| 7 | Player holds a candidate slot | clear |  | Player holds a candidate slot | The removal is refused because the election record is missing or the building's owner blocks it. | `ret = 1` |  | `cm_ExJoinLeaveElection:87` |
| 8 | Player not in the list | clear | `list_ok && !owner_blocks` | Player not in the list | The removal succeeds trivially, the character was not listed. | `ret = 0` |  | `cm_ExJoinLeaveElection:99` |
| 9 | Player not in the list | clear |  | Player not in the list | The removal is refused and the character was not listed anyway. | `ret = 1` |  | `cm_ExJoinLeaveElection:87` |
| 10 | Player holds a candidate slot | other |  | Player holds a candidate slot | An unknown action code is refused. | `ret = 1` |  | `cm_ExJoinLeaveElection:92` |
| 11 | Player not in the list | other |  | Player not in the list | An unknown action code is refused. | `ret = 1` |  | `cm_ExJoinLeaveElection:92` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `join` | 'join' 0x6a6f696e | A character announces its candidacy for an office. |
| `leave` | 'leav' 0x6c656176 | A character withdraws its candidacy. |
| `clear` | 'cler' 0x636c6572 | The character is struck from the candidate list from outside. |
| `other` | any other code | A command with an unknown action code. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `list_ok` | input | bool | 1 |  | The building at +0x18 exists and has an object of prototype 0x12d. |
| `owner_blocks` | input | bool | 0 |  | 'cler' only: the building has an owner record that is not the city, has byte +8 set and whose kind byte +2 is not 0xf. |
| `free_slots` | internal | int | 4 | 0..4 | Slots holding -1. |
| `ret` | output | int | 0 |  | 1 means rejected. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ChkJoinLeaveElection` | C source | RELOC | GOLDTL `0x004c7400` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExJoinLeaveElection` | C source | EXACT | SERVER `0x1000fd50` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ChkJoinLeaveElection` | C source | RELOC | SERVER `0x1000d110` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- Check twins: client cm_ChkJoinLeaveElection at cm_ChkJoinLeaveElection:1, server at SERVER.cm_ChkJoinLeaveElection:1. They return the same verdicts without writing.
- The client handler for slot 0x54 is cm_ClientExJoinLeaveElection in command.c (GOLDTL 0x004cd090). The transitions cite the server handler.
- The handler presets status 2 and writes status 1 on the accepting paths.
- For 'cler' the check returns 1 when the election object is missing, the handler likewise (cm_ChkJoinLeaveElection:80, cm_ExJoinLeaveElection:95).
