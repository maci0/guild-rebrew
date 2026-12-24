# War event record create or update (command 0x5e)

Generated from [`data/commands/cm-war-event-upsert.json`](../../data/commands/cm-war-event-upsert.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Command 0x5e files a spy report (Gebaeude-Spionage). The spies' home building keeps one object of prototype 0xca per spied building. The handler reuses the report that already names the spied building or allocates a new one, copies the date and findings and adds the new knowledge to a level byte capped at 100 percent.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-war-event-upsert)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 6 | 9 |  |

Reviewed: a second reader compared every transition with the code.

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
| Idle |  | initial | No spy report is being filed. |  |
| Look up attacker, target and record |  | choice | Finds the spied building, the spies' home building and any earlier report on the same building. |  |
| Rejected, returns 1 |  | normal | One of the two buildings is gone, or no new report could be created. Nothing changes. |  |
| New record allocated |  | normal | The building was not spied on before, so a new report is created. Its id becomes the last created object id. |  |
| Existing record reused |  | normal | An earlier report on this building exists and is continued. |  |
| Record updated |  | normal | The report now holds the date of the last spying run (14 bytes at +0x1c), the spied building id (+0x2a), the value of the goods found in its store at season prices (+0x32) and its technology effect 7 (+0x36), and its knowledge level has grown. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec |  | Look up attacker, target and record | Spies have come back from a building and their findings arrive. |  | `gm_SearchTable67` | `cm_graveyard_war_commands.c:40` |
| 1 | Look up attacker, target and record | automatic | `!attacker_ok \|\| !target_ok` | Rejected, returns 1 | The spied building or the spies' home building no longer exists. | `ret = 1` |  | `cm_graveyard_war_commands.c:42` |
| 2 | Look up attacker, target and record | automatic | `exists` | Existing record reused | The building was spied on before. |  |  | `cm_graveyard_war_commands.c:50` |
| 3 | Look up attacker, target and record | automatic | `!alloc_ok` | Rejected, returns 1 | A new record was needed and could not be allocated. | `ret = 1` |  | `cm_graveyard_war_commands.c:55` |
| 4 | Look up attacker, target and record | automatic |  | New record allocated | First spying run against this building. | `level = 0` | `gm_AllocObjekt` | `cm_graveyard_war_commands.c:53` |
| 5 | New record allocated | return |  | Record updated | The knowledge of this run is added to the report's level, at most 100. | `level = min(level + delta, 100)`<br>`ret = 0` |  | `cm_graveyard_war_commands.c:59` |
| 6 | Existing record reused | return |  | Record updated | The knowledge of this run is added to the existing level, at most 100. | `level = min(level + delta, 100)`<br>`ret = 0` |  | `cm_graveyard_war_commands.c:59` |
| 7 | Record updated | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_graveyard_war_commands.c:68` |
| 8 | Rejected, returns 1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_graveyard_war_commands.c:42` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec` | handler called | The command reaches the front of the execute queue and its handler is called. |
| `return` | handler returns | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `attacker_ok` | input | bool | 1 |  | The spied building at +0x26 still exists (gm_SearchTable67). |
| `target_ok` | input | bool | 1 |  | The spies' home building at +0x14, which keeps the reports, still exists (gm_SearchTable67). |
| `exists` | input | bool | 0 |  | A report 0xca on this spied building is already in the home building's object list. |
| `alloc_ok` | input | bool | 1 |  | gm_AllocObjekt succeeded. |
| `delta` | input | int | 30 | 0..255 | Byte at +0x33: knowledge gained by this spying run: number of spies * their average skill 2 (at least 42) * 0.25 / the spied building's protection level, plus a random -2..1, kept within 2..100 (he_RunGebSpionage). |
| `level` | internal | int | 0 | 0..100 | Object byte +0x37: how well the building is scouted, in percent. The AI attacks only when it reaches a random 50 to 99 (ai_CalcAngriff.c:164), otherwise it spies again; the thieves' guild dialog shows it (d2_RunDiebesgildeInfoDialog.c:136). |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExUpdateWarEvent` | C source | RELOC | GOLDTL `0x004cd860` | [`cm_graveyard_war_commands.c`](../../../../src/Develop/DieGildeAddOn/command/cm_graveyard_war_commands.c) |
| `cm_ExAllocWarEvent` | C source | EXACT | SERVER `0x10010140` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- Server twin cm_ExAllocWarEvent: command.c:7930-7983, same steps. It also writes gm_NextObjectId into the packet at +0x10 so that clients allocate the same id.
- The level byte is added as an unsigned 8 bit value and then capped, so a sum above 255 wraps before the cap.
- The only sender is he_RunGebSpionage (GOLDTL 0x0056aef0, NEAR_MATCHING; C read, not compared with native) through cm_RequestAllocWarEvent, after spies return from a building: +0x14 is the spies' home building, +0x18 the date, +0x26 the spied building, +0x2a a tenth of its owner's wealth (capped at 160000), +0x2e the goods value of its store, +0x32 its technology effect 7 and +0x33 the knowledge gained. The handler never stores the wealth figure at +0x2a: object +0x2e stays unwritten on both server and client. The names war event, attacker and target are inherited.
