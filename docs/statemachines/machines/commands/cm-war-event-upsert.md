# War event record create or update (command 0x5e)

Generated from [`data/commands/cm-war-event-upsert.json`](../../data/commands/cm-war-event-upsert.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Command 0x5e keeps one object of prototype 0xca per attacker in the target building's object list. The handler reuses the object that already names the attacker or allocates a new one, copies the event data and adds to a level byte capped at 100.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-war-event-upsert)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 6 | 9 |  |

![War event record create or update (command 0x5e)](../../svg/commands/cm-war-event-upsert.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Look up attacker, target and record" as s1
    state "Rejected, returns 1" as s2
    state "New record allocated" as s3
    state "Existing record reused" as s4
    state "Record updated" as s5
    [*] --> s0
    s0 --> s1: exec
    s1 --> s2: [!attacker_ok || !target_ok]
    s1 --> s4: [exists]
    s1 --> s2: [!alloc_ok]
    s1 --> s3
    s3 --> s5: return
    s4 --> s5: return
    s5 --> s0: return
    s2 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No attack record is being handled. |  |
| Look up attacker, target and record |  | choice | Finds the attacker, the attacked building and any record of an earlier attack by the same attacker. |  |
| Rejected, returns 1 |  | normal | Attacker or target is unknown, or no new record could be created. Nothing changes. |  |
| New record allocated |  | normal | This attacker had no record at this building yet, so one is created. Its id becomes the last created object id. |  |
| Existing record reused |  | normal | This attacker already has a record at this building. It is continued. |  |
| Record updated |  | normal | The record now holds the latest attack time and data, and its level has grown. Time stamp (14 bytes), attacker id, value +0x2e and byte +0x32 copied. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec |  | Look up attacker, target and record | An attack on a building is reported. |  | `gm_SearchTable67` | `cm_graveyard_war_commands.c:41` |
| 1 | Look up attacker, target and record | automatic | `!attacker_ok \|\| !target_ok` | Rejected, returns 1 | The attacker or the building does not exist. | `ret = 1` |  | `cm_graveyard_war_commands.c:43` |
| 2 | Look up attacker, target and record | automatic | `exists` | Existing record reused | An earlier attack by the same attacker is on file. |  |  | `cm_graveyard_war_commands.c:51` |
| 3 | Look up attacker, target and record | automatic | `!alloc_ok` | Rejected, returns 1 | A new record was needed and could not be allocated. | `ret = 1` |  | `cm_graveyard_war_commands.c:56` |
| 4 | Look up attacker, target and record | automatic |  | New record allocated | First attack by this attacker on this building. | `level = 0` | `gm_AllocObjekt` | `cm_graveyard_war_commands.c:54` |
| 5 | New record allocated | return |  | Record updated | The attack strength is added to the record's level, at most 100. | `level = min(level + delta, 100)`<br>`ret = 0` |  | `cm_graveyard_war_commands.c:60` |
| 6 | Existing record reused | return |  | Record updated | The attack strength is added to the existing level, at most 100. | `level = min(level + delta, 100)`<br>`ret = 0` |  | `cm_graveyard_war_commands.c:60` |
| 7 | Record updated | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_graveyard_war_commands.c:69` |
| 8 | Rejected, returns 1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_graveyard_war_commands.c:43` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec` | handler called | The command reaches the front of the execute queue and its handler is called. |
| `return` | handler returns | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `attacker_ok` | input | bool | 1 |  | gm_SearchTable67 finds the id at +0x26. |
| `target_ok` | input | bool | 1 |  | gm_SearchTable67 finds the id at +0x14. |
| `exists` | input | bool | 0 |  | An object 0xca with this attacker id is already in the list. |
| `alloc_ok` | input | bool | 1 |  | gm_AllocObjekt succeeded. |
| `delta` | input | int | 30 | 0..255 | Byte at +0x33. |
| `level` | internal | int | 0 | 0..100 | Object byte +0x37. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExUpdateWarEvent` | C source | RELOC | GOLDTL `0x004cd860` | [`cm_graveyard_war_commands.c`](../../../../src/Develop/DieGildeAddOn/command/cm_graveyard_war_commands.c) |
| `cm_ExAllocWarEvent` | C source | EXACT | SERVER `0x10010140` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- Server twin cm_ExAllocWarEvent: command.c:7576-7629, same steps. It also writes gm_NextObjectId into the packet at +0x10 so that clients allocate the same id.
- The level byte is added as an unsigned 8 bit value and then capped, so a sum above 255 wraps before the cap.
- What the level byte and the other fields mean in game terms was not traced.
