# Cutscene participant reservation (command 0x59)

Generated from [`data/commands/cm-cutscene-entity-lock.json`](../../data/commands/cm-cutscene-entity-lock.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Command 0x59 reserves up to 16 characters for one cutscene by writing the cutscene id into each record's field +0x20c. A character of kind 6 or 7 that is already reserved for another cutscene makes the whole command fail.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-cutscene-entity-lock)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 | `*(int*) (entity + 0x20c)` |

Reviewed: a second reader compared every transition with the code.

![Cutscene participant reservation (command 0x59)](../../svg/commands/cm-cutscene-entity-lock.svg)

```mermaid
stateDiagram-v2
    state "Not reserved" as s0
    state "Reserved for a cutscene" as s1
    [*] --> s0
    s0 --> s0: reserve [cut_id == -1]
    s0 --> s1: reserve
    s1 --> s1: reserve [cut_id == -1]
    s1 --> s1: reserve [player_kind && owner != cut_id]
    s1 --> s1: reserve
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not reserved | `-1` | initial | The character is not taking part in any cutscene and may be cast. |  |
| Reserved for a cutscene | `cutscene id` | normal | The character is cast in a cutscene (a trial, a wedding, an election). Other cutscenes cannot take it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not reserved | reserve | `cut_id == -1` | Not reserved | A reservation without a cutscene id is refused. | `ret = 1` |  | `SERVER.cm_ChkCutsceneReady:8` |
| 1 | Not reserved | reserve |  | Reserved for a cutscene | A cutscene casts the character. | `owner = cut_id`<br>`ret = 0` |  | `SERVER.cm_ExCutsceneReady:19` |
| 2 | Reserved for a cutscene | reserve | `cut_id == -1` | Reserved for a cutscene | A reservation without a cutscene id is refused. | `ret = 1` |  | `SERVER.cm_ChkCutsceneReady:8` |
| 3 | Reserved for a cutscene | reserve | `player_kind && owner != cut_id` | Reserved for a cutscene | Logs 'cm_ChkCutsceneReady(): failed...'. The handler writes status 2. | `ret = 1` |  | `SERVER.cm_ChkCutsceneReady:20` |
| 4 | Reserved for a cutscene | reserve |  | Reserved for a cutscene | Same cutscene, or a record of another kind, which is overwritten without a test. | `owner = cut_id`<br>`ret = 0` |  | `SERVER.cm_ExCutsceneReady:19` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `reserve` | command 0x59 executes | A cutscene wants to cast this character. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cut_id` | input | int | 7 | -1..1000 | Cutscene id at +0x10. |
| `player_kind` | input | bool | 1 |  | Record kind byte +2 is 6 or 7. |
| `owner` | internal | int | -1 |  | Field +0x20c of the record: id of the cutscene the person is in, -1 for none. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ChkCutsceneReady` | C source | RELOC | SERVER `0x1000d260` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExCutsceneReady` | C source | RELOC | SERVER `0x1000ff60` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- The server handles the release command 0x58 with cm_ChainNoop, so it never clears field +0x20c. Clients clear it in cut_RemoveCutsceneCommand (command 0x58, GOLDTL 0x004cd500, cut_RemoveCutsceneCommand:17) for each participant still holding that cutscene's id. Character creation (gm_AllocClientSpieler:80) and loading saves older than version 0x1003e (ls_LoadEntities:52) also set -1. At the end of a cutscene cut_ExecuteCutscene (GOLDTL 0x004e5a00) also writes -1 into +0x20c of the participants through cm_SendSetAttribute (command 0x17) at 0x004e6143 and 0x004e6197.
- The handler calls the check itself (SERVER.cm_ExCutsceneReady:7), so the test also runs outside a group.
- Client handler: the client branch of cm_ExCutsceneReady in command.c (GOLDTL 0x004cd590), not a candidate of this slice.
