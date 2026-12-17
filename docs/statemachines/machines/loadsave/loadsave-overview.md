# Saving and loading overview

Generated from [`data/loadsave/loadsave-overview.json`](../../data/loadsave/loadsave-overview.json). Do not edit.

[Atlas](../../README.md) / [loadsave](README.md) / [All systems of the game](../app/game-systems.md)

Savegames on disk and the transfer of a world between the players of a network game.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/loadsave-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 8 | 14 |  |

![Saving and loading overview](../../svg/loadsave/loadsave-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No file access" as s0
    state "ls_LoadNetworkGame∶ client continues a" as s1
    state "ls_LoadNetworkSaveHeader∶ host picks a" as s2
    state "ls_LoadSavegame read sequence" as s3
    state "ls_SaveGame write sequence" as s4
    state "ls_SaveNetworkGame∶ saving a network game" as s5
    state "ls_StartNetworkGame∶ client start of a" as s6
    state "srv_RecvGame∶ server loads the uploaded" as s7
    [*] --> s0
    s0 --> s1: to-ls-load-network-game
    s1 --> s0: done
    s0 --> s2: to-ls-load-network-save-header
    s2 --> s0: done
    s0 --> s3: to-ls-load-savegame
    s3 --> s0: done
    s0 --> s4: to-ls-save-game
    s4 --> s0: done
    s0 --> s5: to-ls-save-network-game
    s5 --> s0: done
    s0 --> s6: to-ls-start-network-game
    s6 --> s0: done
    s0 --> s7: to-ls-server-recv-game
    s7 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No file access |  | initial | The world is in memory and no save file is open. |  |
| ls_LoadNetworkGame: client continues a |  | normal | How a client resumes a saved network game. The host uploads the server part of the save (.SRV) so that the server has the world. Every client then loads its own local copy (.SAV) instead of downloading, waits for the go command and syncs. | [ls_LoadNetworkGame: client continues a saved network game](ls-load-network-game.md) |
| ls_LoadNetworkSaveHeader: host picks a |  | normal | Runs the load network game dialog and, for the chosen save, reads its header to set up the session the host is about to publish: player count, names, save name and session settings. | [ls_LoadNetworkSaveHeader: host picks a saved network game](ls-load-network-save-header.md) |
| ls_LoadSavegame read sequence |  | normal | Loads a savegame file into the running client. The world is cleared first, then the blocks are read in the order ls_SaveGame wrote them. The save format version decides which blocks exist. A file with header flag 2 ends after the scene. | [ls_LoadSavegame read sequence](ls-load-savegame.md) |
| ls_SaveGame write sequence |  | normal | Writes a savegame file block by block in a fixed order. Any failing block closes the file and returns 0. With flag 2 the sequence stops after the scene snapshot, which gives the short file used for the server and for joining clients. | [ls_SaveGame write sequence](ls-save-game.md) |
| ls_SaveNetworkGame: saving a network game |  | normal | Saving in a network game. | [ls_SaveNetworkGame: saving a network game](ls-save-network-game.md) |
| ls_StartNetworkGame: client start of a |  | normal | What a client does between leaving the lobby and playing a new network game. | [ls_StartNetworkGame: client start of a new network game](ls-start-network-game.md) |
| srv_RecvGame: server loads the uploaded |  | normal | The server parses the savegame the host uploaded into srv_DownloadState. It reads the same blocks as the client up to the Aemter and then turns saved ids into pointers. It reads no scene and no client only blocks. | [srv_RecvGame: server loads the uploaded savegame](ls-server-recv-game.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No file access | to-ls-load-network-game |  | ls_LoadNetworkGame: client continues a | The lobby continues a saved network game. |  |  |  |
| 1 | ls_LoadNetworkGame: client continues a | done |  | No file access | ls_LoadNetworkGame: client continues a has finished its step and control returns to the caller. |  |  |  |
| 2 | No file access | to-ls-load-network-save-header |  | ls_LoadNetworkSaveHeader: host picks a | The host picks a saved network game. |  |  |  |
| 3 | ls_LoadNetworkSaveHeader: host picks a | done |  | No file access | ls_LoadNetworkSaveHeader: host picks a has finished its step and control returns to the caller. |  |  |  |
| 4 | No file access | to-ls-load-savegame |  | ls_LoadSavegame read sequence | A savegame or a city file is loaded. |  |  |  |
| 5 | ls_LoadSavegame read sequence | done |  | No file access | ls_LoadSavegame read sequence has finished its step and control returns to the caller. |  |  |  |
| 6 | No file access | to-ls-save-game |  | ls_SaveGame write sequence | The player saves or the round autosave is due. |  |  |  |
| 7 | ls_SaveGame write sequence | done |  | No file access | ls_SaveGame write sequence has finished its step and control returns to the caller. |  |  |  |
| 8 | No file access | to-ls-save-network-game |  | ls_SaveNetworkGame: saving a network game | A network game is saved. |  |  |  |
| 9 | ls_SaveNetworkGame: saving a network game | done |  | No file access | ls_SaveNetworkGame: saving a network game has finished its step and control returns to the caller. |  |  |  |
| 10 | No file access | to-ls-start-network-game |  | ls_StartNetworkGame: client start of a | The lobby starts a new network game. |  |  |  |
| 11 | ls_StartNetworkGame: client start of a | done |  | No file access | ls_StartNetworkGame: client start of a has finished its step and control returns to the caller. |  |  |  |
| 12 | No file access | to-ls-server-recv-game |  | srv_RecvGame: server loads the uploaded | The host has uploaded a savegame to the server. |  |  |  |
| 13 | srv_RecvGame: server loads the uploaded | done |  | No file access | srv_RecvGame: server loads the uploaded has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-ls-load-network-game` | ls_LoadNetworkGame: client continues a | The lobby continues a saved network game: ls_LoadNetworkGame: client continues a saved network game. |
| `to-ls-load-network-save-header` | ls_LoadNetworkSaveHeader: host picks a | The host picks a saved network game: ls_LoadNetworkSaveHeader: host picks a saved network game. |
| `to-ls-load-savegame` | ls_LoadSavegame read sequence | A savegame or a city file is loaded: ls_LoadSavegame read sequence. |
| `to-ls-save-game` | ls_SaveGame write sequence | The player saves or the round autosave is due: ls_SaveGame write sequence. |
| `to-ls-save-network-game` | ls_SaveNetworkGame: saving a network game | A network game is saved: ls_SaveNetworkGame: saving a network game. |
| `to-ls-start-network-game` | ls_StartNetworkGame: client start of a | The lobby starts a new network game: ls_StartNetworkGame: client start of a new network game. |
| `to-ls-server-recv-game` | srv_RecvGame: server loads the uploaded | The host has uploaded a savegame to the server: srv_RecvGame: server loads the uploaded savegame. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ls_LoadNetworkGame` | C source | RELOC | GOLDTL `0x00514a20` | [`ls_LoadNetworkGame.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_LoadNetworkGame.c) |
| `ls_LoadNetworkSaveHeader` | C source | RELOC | GOLDTL `0x00539600` | [`ls_LoadNetworkSaveHeader.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_LoadNetworkSaveHeader.c) |
| `ls_LoadSavegame` | C source | RELOC | GOLDTL `0x00521920` | [`ls_LoadSavegame.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_LoadSavegame.c) |
| `ls_SaveGame` | C source | RELOC | GOLDTL `0x0051e080` | [`ls_SaveGame.c`](../../../../src/Develop/Units/vfs/ls_SaveGame.c) |
| `ls_SaveNetworkGame` | C source | RELOC | GOLDTL `0x005e41b0` | [`ls_SaveNetworkGame.c`](../../../../src/Develop/Units/vfs/ls_SaveNetworkGame.c) |
| `ls_StartNetworkGame` | C source | SIZE_MISMATCH | GOLD `0x00510e80` | [`ls_StartNetworkGame.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_StartNetworkGame.c) |
| `srv_RecvGame` | C source | EXACT | SERVER `0x10014260` | [`loadsave.c`](../../../../src/Develop/DieGildeAddOn/loadsave/loadsave.c) |

## Sub-machines

- [ls_LoadNetworkGame: client continues a saved network game](ls-load-network-game.md): How a client resumes a saved network game. The host uploads the server part of the save (.SRV) so that the server has the world. Every client then loads its own local copy (.SAV) instead of downloading, waits for the go command and syncs.
- [ls_LoadNetworkSaveHeader: host picks a saved network game](ls-load-network-save-header.md): Runs the load network game dialog and, for the chosen save, reads its header to set up the session the host is about to publish: player count, names, save name and session settings.
- [ls_LoadSavegame read sequence](ls-load-savegame.md): Loads a savegame file into the running client. The world is cleared first, then the blocks are read in the order ls_SaveGame wrote them. The save format version decides which blocks exist. A file with header flag 2 ends after the scene. Any failing block closes the file and returns 0.
- [ls_SaveGame write sequence](ls-save-game.md): Writes a savegame file block by block in a fixed order. Any failing block closes the file and returns 0. With flag 2 the sequence stops after the scene snapshot, which gives the short file used for the server and for joining clients.
- [ls_SaveNetworkGame: saving a network game](ls-save-network-game.md): Saving in a network game. The saving client syncs all clients, writes a header only file to compute a checksum of the save header, announces it with a system message, waits until every player answered, syncs again and then writes two files: the server part (.SRV, flags 6) and the client part (.SAV, flags 5).
- [ls_StartNetworkGame: client start of a new network game](ls-start-network-game.md): What a client does between leaving the lobby and playing a new network game. It waits for its role from the server, the host uploads the start savegame, every client downloads and loads it, creates its player character, receives mission and start money, waits for the go command and syncs twice with the other clients.
- [srv_RecvGame: server loads the uploaded savegame](ls-server-recv-game.md): The server parses the savegame the host uploaded into srv_DownloadState. It reads the same blocks as the client up to the Aemter and then turns saved ids into pointers. It reads no scene and no client only blocks.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
