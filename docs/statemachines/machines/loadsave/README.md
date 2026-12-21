# loadsave: state machines

Generated. Do not edit.

[Atlas](../../README.md) · [Coverage](../../coverage.md)

12 machines, 140 states, 248 transitions. 65 of 65 source files ruled on.

## Hierarchy

- [Saving and loading overview](loadsave-overview.md) (dispatcher, level 1, 8 states)
  - [ls_LoadNetworkGame: client continues a saved network game](ls-load-network-game.md) (sequence, level 2, 7 states)
  - [ls_LoadNetworkSaveHeader: host picks a saved network game](ls-load-network-save-header.md) (sequence, level 2, 6 states)
  - [ls_LoadSavegame read sequence](ls-load-savegame.md) (sequence, level 2, 34 states)
    - [ls_LoadSavegameHeader](ls-load-savegame-header.md) (sequence, level 3, 8 states)
    - [Preset character slot state on load](ls-avatar-slot-restore.md) (fsm, level 4, 4 states)
  - [ls_SaveGame write sequence](ls-save-game.md) (sequence, level 2, 27 states)
  - [ls_SaveNetworkGame: saving a network game](ls-save-network-game.md) (protocol, level 2, 9 states)
  - [ls_StartNetworkGame: client start of a new network game](ls-start-network-game.md) (sequence, level 2, 14 states)
    - [Client network sync flags (nt_NetSyncFlags)](ls-net-sync-flags.md) (flags, level 3, 3 states)
    - [ls_SendGame: host uploads the savegame](ls-send-game.md) (protocol, level 3, 6 states)
  - [srv_RecvGame: server loads the uploaded savegame](ls-server-recv-game.md) (sequence, level 2, 14 states)

## All machines

| Machine | Kind | Level | States | Transitions | Evidence | Summary |
| --- | --- | ---: | ---: | ---: | --- | --- |
| [Client network sync flags (nt_NetSyncFlags)](ls-net-sync-flags.md) | flags | 3 | 3 | 10 | native | A bit set on the client that the server controls with commands. During a network start it tells the client its role and when to go. During play one bit says whether this client is the first in the server's list at the last round end. |
| [ls_LoadNetworkGame: client continues a saved network game](ls-load-network-game.md) | sequence | 2 | 7 | 10 | source | How a client resumes a saved network game. The host uploads the server part of the save (.SRV) so that the server has the world. Every client then loads its own local copy (.SAV) instead of downloading, waits for the go command and syncs. |
| [ls_LoadNetworkSaveHeader: host picks a saved network game](ls-load-network-save-header.md) | sequence | 2 | 6 | 7 | source | Runs the load network game dialog and, for the chosen save, reads its header to set up the session the host is about to publish: player count, names, save name and session settings. |
| [ls_LoadSavegame read sequence](ls-load-savegame.md) | sequence | 2 | 34 | 71 | source | Loads a savegame file into the running client. The world is cleared first, then the blocks are read in the order ls_SaveGame wrote them. The save format version decides which blocks exist. A file with header flag 2 ends after the scene. Any failing block closes the file and returns 0. |
| [ls_LoadSavegameHeader](ls-load-savegame-header.md) | sequence | 3 | 8 | 12 | source | Reads the save header field by field. The first dword is the format version and decides which later fields exist. The header also carries the 160 by 120 preview picture shown in the load dialog. |
| [ls_SaveGame write sequence](ls-save-game.md) | sequence | 2 | 27 | 51 | source | Writes a savegame file block by block in a fixed order. Any failing block closes the file and returns 0. With mask 2 in the flags the sequence stops after the scene snapshot, which gives the short file: the .SRV file of a network save and the city start files (.CTY, .NET) written by main_LoadCitySelectionScene. |
| [ls_SaveNetworkGame: saving a network game](ls-save-network-game.md) | protocol | 2 | 9 | 9 | source | Saving in a network game. The saving client syncs all clients, writes a header only file to compute a checksum of the save header, announces it with a system message, waits until every player answered, syncs again and then writes two files: the server part (.SRV, flags 6) and the client part (.SAV, flags 5). |
| [ls_SendGame: host uploads the savegame](ls-send-game.md) | protocol | 3 | 6 | 10 | source | The host client reads a savegame file into memory, announces its size rounded up to the next multiple of 128 and queues it in 128 byte chunks for the server, pumping the command queue between chunks. It returns when the client packet queue is empty. |
| [ls_StartNetworkGame: client start of a new network game](ls-start-network-game.md) | sequence | 2 | 14 | 26 | source | What a client does between leaving the lobby and playing a new network game. It waits for its role from the server, the host uploads the start savegame, every client downloads and loads it, creates its player character, receives mission and start money, waits for the go command and syncs twice with the other clients. |
| [Preset character slot state on load](ls-avatar-slot-restore.md) | fsm | 4 | 4 | 5 | source | While ls_LoadAvatarStates reads the saved avatar list, each of the 32 preset character slots is first marked unseen. A saved record with the slot's key restores its state. Slots that no record named end with state 0. |
| [Saving and loading overview](loadsave-overview.md) | dispatcher | 1 | 8 | 14 | source | Savegames on disk and the transfer of a world between the players of a network game. |
| [srv_RecvGame: server loads the uploaded savegame](ls-server-recv-game.md) | sequence | 2 | 14 | 23 | source | The server parses the savegame the host uploaded into srv_DownloadState. It reads the same blocks as the client up to the Aemter and then turns saved ids into pointers. It reads no scene and no client only blocks. |
