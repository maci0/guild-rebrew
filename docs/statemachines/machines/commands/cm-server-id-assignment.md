# Server assigned ids for created records

Generated from [`data/commands/cm-server-id-assignment.json`](../../data/commands/cm-server-id-assignment.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Commands that create a record must produce the same id on every machine. The server handler writes the next id (and often a random seed) into the packet before relaying it. Each client then adopts that id when it is connected, or uses its own counter when it runs without a server.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-server-id-assignment)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 4 (Micro) | 4 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Server assigned ids for created records](../../svg/commands/cm-server-id-assignment.svg)

```mermaid
stateDiagram-v2
    state "Request queued, id field unset" as s0
    state "Server wrote the id into the packet" as s1
    state "Client took the server's id" as s2
    state "Client used its own counter" as s3
    [*] --> s0
    s0 --> s1: server-exec
    s1 --> s2: client-exec [online]
    s0 --> s3: client-exec [!online]
    s2 --> s0: again
    s3 --> s0: again
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Request queued, id field unset |  | initial | A client has asked for a new record but cannot know which id it will get. |  |
| Server wrote the id into the packet |  | normal | The server has decided the id. The packet now carries it to everybody. |  |
| Client took the server's id |  | normal | The client created the record under the server's id, so it matches all other machines. |  |
| Client used its own counter |  | normal | Single player: the client numbered the record itself. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Request queued, id field unset | server-exec |  | Server wrote the id into the packet | The server handles the request and assigns the next free id. Crime id. Same pattern: action chain id (SERVER.cm_ExSetHE:5), cutscene id with timeGetTime stamp (SERVER.cm_ExAllocCutscene:7), object ids from gm_NextEntityId (for example cm_ExAllocRaum:7, SERVER.cm_ExSetAttribute:17, cm_ExAddCutsceneParticipant:3, SERVER.cm_ExAssignOffice:4). | `packet_id = server_next`<br>`server_next++` |  | `SERVER.cm_ExAddStraftat:5` |
| 1 | Server wrote the id into the packet | client-exec | `online` | Client took the server's id | The command arrives at a client that is connected to a server. Also cm_ExAllocCutscene:16 (cutscene), cm_ExAllocThemaPredigt:7 (sermon topic object), cm_ExCreateGeb:33 (building). | `used_id = packet_id`<br>`local_next = packet_id` |  | `cm_ExAddStraftat:15` |
| 2 | Request queued, id field unset | client-exec | `!online` | Client used its own counter | There is no server, so the client is its own authority. | `local_next++`<br>`used_id = local_next` |  | `cm_ExAddStraftat:18` |
| 3 | Client took the server's id | again |  | Request queued, id field unset | The next creation request starts the same exchange. |  |  | `cm_ExAddStraftat:15` |
| 4 | Client used its own counter | again |  | Request queued, id field unset | The next creation request is again numbered locally. |  |  | `cm_ExAddStraftat:18` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `server-exec` | server handler runs | The server handles the creation request. |
| `client-exec` | client handler runs | A client applies the creation command. |
| `again` | next request | Another record is to be created. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `online` | input | bool | 1 |  | nt_ClientSocket != -1. |
| `server_next` | internal | int | 100 |  | The server's counter for this record type. |
| `local_next` | internal | int | 100 |  | The client's counter. |
| `packet_id` | internal | int | 0 |  | Id field in the packet. |
| `used_id` | output | int | 0 |  | Id the client gives the new record. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExAddStraftat` | C source | RELOC | SERVER `0x1000f080` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExSetHE` | C source | RELOC | SERVER `0x1000ef90` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExAllocCutscene` | C source | RELOC | SERVER `0x1000f0a0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExAddStraftat` | C source | RELOC | GOLDTL `0x004c9a10` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExAllocCutscene` | C source | RELOC | GOLDTL `0x004c9e20` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExAllocThemaPredigt` | C source | RELOC | GOLDTL `0x004ca2e0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- Handlers that need randomness do the same with a seed: the server stores rand() in the packet and seeds itself, the client seeds from the packet (for example SERVER.cm_ExAllocSpieler:9-11 and cm_ClientExEmployWorker:11-17).
- The offline path for the crime id increments first and uses the new value (cm_ExAddStraftat:18). Other record types let their allocator advance the counter.
- Offline there is no server step: cm_FlushCommandQueue moves the request straight into the execute queue.
