# Chronicle execution

Generated from [`data/events/history-execution-command.json`](../../data/events/history-execution-command.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md) / [Town chronicle reader](history-text-reader.md) / [Chronicle command line](history-command-dispatch.md)

The command STRAFE_HINRICHTUNG sentences the person in the slot to death. The handler chooses the method, gathers the two judges, an official and all players as participants, and queues the execution for 10:00 on the next day.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/history-execution-command)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Chronicle execution](../../svg/events/history-execution-command.svg)

```mermaid
stateDiagram-v2
    state "Check the sentence" as s0
    state "Gather participants" as s1
    state "No execution" as s2
    state "Execution scheduled" as s3
    [*] --> s0
    s0 --> s2: [!person_ok || method ＞ 3]
    s0 --> s1
    s1 --> s3: [official_found]
    s1 --> s3
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Check the sentence |  | initial, choice | The person and the method word are checked. |  |
| Gather participants |  | choice | Condemned, official, Catholic judge and Protestant judge take the first four places, the players follow. |  |
| No execution |  | final | The person is gone or the method is unknown; nothing is scheduled. |  |
| Execution scheduled |  | final | All players will see the execution at 10:00. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Check the sentence | automatic | `!person_ok \|\| method > 3` | No execution | The sentence cannot be carried out. | returns `0` | `gm_LookupEntityRecordById` | `hst_person_token_handlers.c:1207` |
| 1 | Check the sentence | automatic |  | Gather participants | The method word is turned into the number the execution scene understands. | `code = method == 0 ? 3 : (method == 1 ? 0 : (method == 2 ? 2 : 4))` |  | `hst_person_token_handlers.c:1227` |
| 2 | Gather participants | automatic | `official_found` | Execution scheduled | The last office holder found in the list attends as the official and the execution is queued. | `count = min(4 + players, 16)`<br>returns `1` | `gm_AddTime` `cm_EnqueueStagedPacket` | `hst_person_token_handlers.c:1255` |
| 3 | Gather participants | automatic |  | Execution scheduled | No computer character holds an office, so the last entry of the list takes the official's place: the last player found, or the Protestant judge when no player was added, who then appears only once. | `count = min(4 + players, 16) - 1`<br>returns `1` | `gm_AddTime` `cm_EnqueueStagedPacket` | `hst_person_token_handlers.c:1246` |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `person_ok` | input | bool | 1 |  | The condemned person exists and is active. |
| `method` | input | int | 0 | 0 = SHAUFEN (stake), 1 = KOEPFEN (beheading), 2 = GALGEN (gallows), 3 = KANONE (cannon), 4 = unknown or no dash | Execution method named in the command. |
| `official_found` | input | bool | 1 |  | A computer character with an office exists besides the condemned. |
| `players` | input | int | 1 | 0..12 | Player characters in the game. A condemned player is counted again here, because the code only keeps him out of the search for the official. |
| `code` | output | int | -1 | 0 = beheading, 2 = gallows, 3 = stake, 4 = cannon | Execution method as the number used by the execution scene; -1 means none chosen. |
| `count` | output | int | 0 | 0..16 | How many people take part in the execution, the condemned included. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `hst_HandleStrafeHinrichtung` | C source | RELOC | GOLDTL `0x004b0780` | [`hst_person_token_handlers.c`](../../../../src/Develop/DieGildeAddOn/game/hst_person_token_handlers.c) |

## Notes

- SHAUFEN is the spelling in the program (short for Scheiterhaufen).
- The handler adds 0x18 hours with gm_AddTime(&when, 0x18, 0, 0) and then sets the hour to 10 (hst_person_token_handlers.c:1258-1259, GOLDTL 0x004b0780, RELOC). The second argument of gm_AddTime (sim.c:1289, GOLDTL 0x00500bb0, EXACT) is hours, and 24 hours roll the day forward by one, so the execution is due at 10:00 on the next day.
