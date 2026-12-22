# Employ worker (command 0x3d)

Generated from [`data/commands/cm-employ-worker.json`](../../data/commands/cm-employ-worker.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Command 0x3d attaches a worker to a building. An existing unemployed character is reused, otherwise a citizen is created. The worker gets its role and occupation, a tool object for certain roles, and the building as its workplace.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-employ-worker)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 10 | 16 |  |

Reviewed: a second reader compared every transition with the code.

![Employ worker (command 0x3d)](../../svg/commands/cm-employ-worker.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Resolve building and residence" as s1
    state "Pick or create the worker" as s2
    state "Adjust tool object" as s3
    state "Tool object 0x154 allocated" as s4
    state "Held tool object removed" as s5
    state "Tool unchanged" as s6
    state "Worker attached, status 1" as s7
    state "No citizen, returns 2" as s8
    state "Rejected, returns 1" as s9
    [*] --> s0
    s0 --> s1: exec
    s1 --> s9: [!geb_ok]
    s1 --> s9: [has_home_id && !home_ok]
    s1 --> s2
    s2 --> s3: [reusable]
    s2 --> s8: [!create_ok]
    s2 --> s3
    s3 --> s4: [tool_role && !has_tool]
    s3 --> s5: [!tool_role && has_tool]
    s3 --> s6
    s4 --> s7: return
    s5 --> s7: return
    s6 --> s7: return
    s7 --> s0: return
    s8 --> s0: return
    s9 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No hiring is being handled. |  |
| Resolve building and residence |  | choice | Finds the employer's building and the worker's home. |  |
| Pick or create the worker |  | choice | Decides who the worker is. |  |
| Adjust tool object |  | choice | Decides whether the worker carries a tool for its job. |  |
| Tool object 0x154 allocated |  | normal | The job needs a tool the worker does not have. It gets one and is shown holding it. |  |
| Held tool object removed |  | normal | The job needs no tool but the worker still holds one from an earlier job. It is taken away. |  |
| Tool unchanged |  | normal | The worker's tool situation already fits the job. |  |
| Worker attached, status 1 |  | normal | The character now works for the building. Role, occupation and state byte come from the packet; the workplace pointer +0x16c is set, the residence (if any) passed to sim_PriorityUpdate, field +0x174 cleared, flag mask 0x2000 cleared in +0x1c8, the AI state reset, and 16 bytes from building +0x99 copied to +0x1b4. With a worker kind set, the dword at +0x1b8 is then overwritten with building +0x39 (ai_spending_budget). |  |
| No citizen, returns 2 |  | normal | No townsman could be created for the job. Hiring fails. Status 2 with result kind 1. |  |
| Rejected, returns 1 |  | normal | The employer building or the home does not exist. Nobody is hired. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec |  | Resolve building and residence | A player or the AI hires a worker. All machines use the same random seed so the same person appears. |  | `srv_SeedRandom` | `cm_ClientExEmployWorker.c:40` |
| 1 | Resolve building and residence | automatic | `!geb_ok` | Rejected, returns 1 | The workplace does not exist. | `ret = 1` |  | `cm_ClientExEmployWorker.c:43` |
| 2 | Resolve building and residence | automatic | `has_home_id && !home_ok` | Rejected, returns 1 | A home was named and does not exist. | `ret = 1` |  | `cm_ClientExEmployWorker.c:49` |
| 3 | Resolve building and residence | automatic |  | Pick or create the worker | The workplace exists, and so does the home if one was named. Next the worker is chosen. |  |  | `cm_ClientExEmployWorker.c:58` |
| 4 | Pick or create the worker | automatic | `reusable` | Adjust tool object | An existing unemployed townsman takes the job. |  |  | `cm_ClientExEmployWorker.c:77` |
| 5 | Pick or create the worker | automatic | `!create_ok` | No citizen, returns 2 | A new townsman was needed and could not be created. | `ret = 2` |  | `cm_ClientExEmployWorker.c:75` |
| 6 | Pick or create the worker | automatic |  | Adjust tool object | A new townsman is created for the job. |  | `sim_CreateCitizen` | `cm_ClientExEmployWorker.c:59` |
| 7 | Adjust tool object | automatic | `tool_role && !has_tool` | Tool object 0x154 allocated | The role is one of the six that carry a tool. |  | `gm_AllocObjekt` `ch_UpdateHeldObjectAttachment` | `cm_ClientExEmployWorker.c:118` |
| 8 | Adjust tool object | automatic | `!tool_role && has_tool` | Held tool object removed | The job needs no tool, so the tool from the earlier job is taken from the worker. |  | `gm_SubObjekt` `ch_UpdateHeldObjectAttachment` | `cm_ClientExEmployWorker.c:125` |
| 9 | Adjust tool object | automatic |  | Tool unchanged | The worker already has the right tool, or needs none and has none. |  |  | `cm_ClientExEmployWorker.c:129` |
| 10 | Tool object 0x154 allocated | return |  | Worker attached, status 1 | The worker is bound to the workplace. | `ret = 0` | `sim_PriorityUpdate` `ahm_ResetEntityState` | `cm_ClientExEmployWorker.c:129` |
| 11 | Held tool object removed | return |  | Worker attached, status 1 | The worker is bound to the workplace. | `ret = 0` | `sim_PriorityUpdate` `ahm_ResetEntityState` | `cm_ClientExEmployWorker.c:129` |
| 12 | Tool unchanged | return |  | Worker attached, status 1 | The worker is bound to the workplace. | `ret = 0` | `sim_PriorityUpdate` `ahm_ResetEntityState` | `cm_ClientExEmployWorker.c:129` |
| 13 | Worker attached, status 1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ClientExEmployWorker.c:145` |
| 14 | No citizen, returns 2 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ClientExEmployWorker.c:75` |
| 15 | Rejected, returns 1 | return |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ClientExEmployWorker.c:43` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec` | handler called | The command reaches the front of the execute queue and its handler is called. |
| `return` | handler returns | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `geb_ok` | input | bool | 1 |  | Employer building id resolves. |
| `has_home_id` | input | bool | 0 |  | Residence id in the packet is not -1. |
| `home_ok` | input | bool | 1 |  | Residence id resolves. |
| `reusable` | input | bool | 0 |  | The worker id resolves to a character whose workplace pointer +0x16c is 0. |
| `create_ok` | input | bool | 1 |  | sim_CreateCitizen succeeded. |
| `tool_role` | input | bool | 0 |  | Role is 1, 2, 0xf, 0x10, 0x13 or 0x14. |
| `has_tool` | input | bool | 0 |  | ahm_QueryEntityBuildingType reports a held tool object. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ClientExEmployWorker` | C source | RELOC | GOLDTL `0x004cbde0` | [`cm_ClientExEmployWorker.c`](../../../../src/Develop/DieGildeAddOn/command/cm_ClientExEmployWorker.c) |
| `cm_ExEmployWorker` | C source | EXACT | SERVER `0x1000f730` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_RequestAssignWorker` | C source | RELOC | GOLDTL `0x004c6090` | [`cm_EnqueueClientPacket.c`](../../../../src/Develop/DieGildeAddOn/command/cm_EnqueueClientPacket.c) |

## Notes

- Server twin cm_ExEmployWorker: command.c:6652-6748. It writes gm_NextObjectId and rand() into the packet first and has no scene work.
- Client only: when the worker has no character instance yet, one is spawned at the residence or at the employer building (cm_ClientExEmployWorker.c:87-111).
- The packet field names in cm_employ_worker_cmd.h are partly misleading: 'player_id' is the employer building id and 'residence_id' the worker's home building.
- Without a residence id the worker's current building is used as its home (cm_ClientExEmployWorker.c:53).
