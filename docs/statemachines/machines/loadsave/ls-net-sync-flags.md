# Client network sync flags (nt_NetSyncFlags)

Generated from [`data/loadsave/ls-net-sync-flags.json`](../../data/loadsave/ls-net-sync-flags.json). Do not edit.

[Atlas](../../README.md) / [loadsave](README.md) / [All systems of the game](../app/game-systems.md) / [Saving and loading overview](loadsave-overview.md) / [ls_StartNetworkGame: client start of a new network game](ls-start-network-game.md)

A bit set on the client that the server controls with commands. During a network start it tells the client its role and when to go. During play one bit says whether this client is the first in the server's list at the last round end.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ls-net-sync-flags)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 3 (Component) | 3 | 10 | `nt_NetSyncFlags` |

Reviewed: a second reader compared every transition with the code.

![Client network sync flags (nt_NetSyncFlags)](../../svg/loadsave/ls-net-sync-flags.svg)

```mermaid
stateDiagram-v2
    state "Cleared" as s0
    state "Role known" as s1
    state "Go received" as s2
    [*] --> s0
    s0 --> s1: server-flags [payload != 4]
    s0 --> s2: server-flags
    s1 --> s2: server-flags [payload == 4]
    s1 --> s1: server-flags
    s2 --> s2: server-flags
    s2 --> s2: round-end [leader]
    s2 --> s2: round-end
    s2 --> s0: reset
    s1 --> s0: reset
    s0 --> s0: reset
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Cleared | `0` | initial | The client waits for the server to say what its role is. |  |
| Role known |  | normal | Mask 1 set: this client is the host and uploads the savegame. Mask 2 set: it is a joining client. The host value 9 also sets mask 8, so the host starts as the client that runs the shared world simulation. |  |
| Go received | `4` | normal | Bit 4 set: the server released the start of the game. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Cleared | server-flags | `payload != 4` | Role known | The server's start command tells the client whether to upload or to wait. | `flags \|= payload` |  | `cm_OrCommandFlags.c:9` |
| 1 | Cleared | server-flags |  | Go received | A go command arrives while no role bit is set. | `flags \|= payload` |  | `cm_OrCommandFlags.c:9` |
| 2 | Role known | server-flags | `payload == 4` | Go received | Every player is allocated and the server lets all clients start. | `flags \|= payload` |  | `cm_OrCommandFlags.c:9` |
| 3 | Role known | server-flags |  | Role known | Another role command only adds bits. | `flags \|= payload` |  | `cm_OrCommandFlags.c:9` |
| 4 | Go received | server-flags |  | Go received | Further flag commands only add bits. | `flags \|= payload` |  | `cm_OrCommandFlags.c:9` |
| 5 | Go received | round-end | `leader` | Go received | This client is first in the server's list for the new round and gets bit 8. | `flags = (flags & 0xffffffef) \| 8` |  | `0x004c95dc` |
| 6 | Go received | round-end |  | Go received | Another client is first. This client gets bit 0x10 instead of bit 8. | `flags = (flags & 0xfffffff7) \| 0x10` |  | `0x004c95f3` |
| 7 | Go received | reset |  | Cleared | A new network start clears all bits. | `flags = 0` |  | `ls_StartNetworkGame.c:84` |
| 8 | Role known | reset |  | Cleared | A new network start clears all bits. | `flags = 0` |  | `ls_StartNetworkGame.c:84` |
| 9 | Cleared | reset |  | Cleared | The flags are already clear. | `flags = 0` |  | `ls_LoadNetworkGame.c:37` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `reset` | Network start begins | ls_StartNetworkGame or ls_LoadNetworkGame writes 0. |
| `server-flags` | Server flag command | cm_OrCommandFlags ORs the payload byte into the flags. |
| `round-end` | Round end message | System message 2 from the server. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `payload` | input | int | 9 | 2 = client: wait for data, 4 = go, 9 = host: upload | Byte 0x10 of the server command handled by cm_OrCommandFlags. The server sends 9 to the host, 2 to other clients and later 4 to all. |
| `leader` | input | bool | 1 |  | Dword of the round end system message (command 0x20 sub 2): 1 for the first connected slot. |
| `flags` | output | int | 0 |  | nt_NetSyncFlags. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_OrCommandFlags` | C source | RELOC | GOLDTL `0x004c7600` | [`cm_OrCommandFlags.c`](../../../../src/Develop/DieGildeAddOn/command/cm_OrCommandFlags.c) |
| `ls_StartNetworkGame` | C source | RELOC | GOLD `0x00510e80` | [`ls_StartNetworkGame.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_StartNetworkGame.c) |
| `ls_LoadNetworkGame` | C source | RELOC | GOLDTL `0x00514a20` | [`ls_LoadNetworkGame.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_LoadNetworkGame.c) |
| `cm_ExSysMessage` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004c9550` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- Bit 8 marks the client that runs the shared world simulation for the whole session; a single player game (nt_ClientSocket == -1) takes the same paths. A scan of every GOLDTL reference to nt_NetSyncFlags (0x77494c) finds these duties: the round end world update in gm_RunRoundUpdate (0x543313; crime pruning, owner buildings, taxes, offices, daily actions, titles, economy, disasters, immigrants; other clients only call gm_AdvanceRoundCounters(2), gm_RunRoundUpdate.c:191-247), office elections and the office session cutscene in main_RunGameLoop (0x005445b9), the day start actions he_PostSimPersonal, he_RestartMarktSupervisor and he_RestartAction0xa6 (0x00544200), taking over cutscenes that have no host yet (cut_UpdateCutscenes 0x004e66b6) and sending system message 5 with its tick count before a history scroll (hst_ShowDueHistoryScroll 0x004b3aa0). The bit is set and cleared by cm_OrCommandFlags and by the round end system message (cm_ExSysMessage 0x004c95dc to 0x004c95ff).
- The server's type 4 command reaches cm_OrCommandFlags: cm_ExecCommand dispatches through the table at GOLDTL 0x68a9e0 indexed by the command type byte (0x004c4d01 to 0x004c4d04), and entry 4 (0x68a9f0) holds 0x004c7600, cm_OrCommandFlags.
- The round end message is sent by the server at hour 23 (server.c:760). See server-game-loop-tick.
