# ls_SaveNetworkGame: saving a network game

Generated from [`data/loadsave/ls-save-network-game.json`](../../data/loadsave/ls-save-network-game.json). Do not edit.

[Atlas](../../README.md) / [loadsave](README.md) / [All systems of the game](../app/game-systems.md) / [Saving and loading overview](loadsave-overview.md)

Saving in a network game. The saving client syncs all clients, writes a header only file to compute a checksum of the save header, announces it with a system message, waits until every player answered, syncs again and then writes two files: the server part (.SRV, flags 6) and the client part (.SAV, flags 5).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ls-save-network-game)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 2 (Feature) | 9 | 9 | `ls_NetSavePeerChecksums[8].id, position in ls_SaveNetworkGame` |

Reviewed: a second reader compared every transition with the code.

![ls_SaveNetworkGame: saving a network game](../../svg/loadsave/ls-save-network-game.svg)

```mermaid
stateDiagram-v2
    state "Not saving" as s0
    state "Sync before save" as s1
    state "Header probe" as s2
    state "Collect answers" as s3
    state "Sync after answers" as s4
    state "Write server part" as s5
    state "Write client part" as s6
    state "Saved" as s7
    state "Nothing saved" as s8
    [*] --> s0
    s0 --> s8: call [!mode4]
    s0 --> s1: call
    s1 --> s2: step
    s2 --> s3: step
    s3 --> s3: step [answers ＜ players]
    s3 --> s4: step
    s4 --> s5: step
    s5 --> s6: step
    s6 --> s7: step
    s7 --> [*]
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not saving |  | initial | No network save is running. |  |
| Sync before save |  | normal | Bit 0x20000 is set in main_LoopFlags and the eight answer entries are cleared. cm_SaveGameAndWait brings all clients to the same point while text 7355 is shown. |  |
| Header probe |  | normal | The players are counted, the title and slot are stored, a preview is loaded and a file with only the header is written to Gamedata\network\<name>.SAV. It is read back and a CRC32 over its first 0x78 bytes is computed. |  |
| Collect answers |  | normal | System message 0x10 carries the saving player's entity id and the header checksum to everyone. The client steps the command queue until as many answers as players have arrived. |  |
| Sync after answers |  | normal | All clients come to the same point of the game, so that everyone saves the same state. cm_SaveGameAndWait runs a second time. |  |
| Write server part |  | normal | The short save that the server needs to continue the game later is written. ls_SaveGame writes <name>.SRV with flags 6. |  |
| Write client part |  | normal | The full save that each player loads from his own disk later is written. ls_SaveGame writes <name>.SAV with flags 5. |  |
| Saved |  | final | The status banner is cleared. |  |
| Nothing saved |  | final | The mode bit is clear, so only the loop flag and the answer table were touched. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not saving | call | `!mode4` | Nothing saved | The game is not in the mode that allows a network save. |  |  | `ls_SaveNetworkGame.c:56` |
| 1 | Not saving | call |  | Sync before save | A network save starts and old answers are forgotten. | `answers = 0` |  | `ls_SaveNetworkGame.c:52` |
| 2 | Sync before save | step |  | Header probe | All clients stand at the same point. |  | `cm_SaveGameAndWait` | `ls_SaveNetworkGame.c:57` |
| 3 | Header probe | step |  | Collect answers | The header checksum is known and announced to all players. |  | `ls_LoadSavePreview` `ls_WriteSaveHeader` `ls_LoadSavegameHeader` `vfs_CalcCrc32` `cm_RequestSysMessage` | `ls_SaveNetworkGame.c:84` |
| 4 | Collect answers | step | `answers < players` | Collect answers | Some players have not answered yet. |  | `cm_StepCommandQueue` | `ls_SaveNetworkGame.c:86` |
| 5 | Collect answers | step |  | Sync after answers | Every player has reported, so all can save together. |  |  | `ls_SaveNetworkGame.c:95` |
| 6 | Sync after answers | step |  | Write server part | All clients are at the same point again. |  | `cm_SaveGameAndWait` | `ls_SaveNetworkGame.c:95` |
| 7 | Write server part | step |  | Write client part | The file for the server is on disk. Next comes the player's own file. | `files++` | `ls_SaveGame` | `ls_SaveNetworkGame.c:97` |
| 8 | Write client part | step |  | Saved | The client part is on disk. It replaces the header only probe file of the same name. | `files++` | `ls_SaveGame` `d2_ShowStatusBanner` | `ls_SaveNetworkGame.c:99` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ls_SaveNetworkGame(name, title) | The player saves during a network game. |
| `step` | Next call or loop pass | The next statement group or one pass of the answer wait loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode4` | input | bool | 1 |  | gm_ClientModeFlags & 4. The same bit gates other network only code. Its exact name is not in the code. |
| `players` | input | int | 2 | 0..8 | gm_PlayerCount after the recount over all 768 entity slots: used slots (entity_index not 0xffff) whose entity_state is 6 or 7. Only 8 answer entries exist, so a count above 8 would never be reached. |
| `answers` | input | int | 0 | 0..8 | Entries of ls_NetSavePeerChecksums whose id is not -1. |
| `files` | output | int | 0 |  | Full save files written. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ls_SaveNetworkGame` | C source | RELOC | GOLDTL `0x005e41b0` | [`ls_SaveNetworkGame.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_SaveNetworkGame.c) |
| `ls_SaveGame` | C source | RELOC | GOLDTL `0x0051e080` | [`ls_SaveGame.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_SaveGame.c) |

## Notes

- Every client of the network game runs this function: system message 15 (command.c:5788) stores the save slot and title on all machines, and each main loop then calls ls_SaveNetworkGame (main_RunFrameLoop.c:756). Each client sends system message 0x10 with its own entity id and header CRC and waits for one per player. The handler of message 0x10 (command.c:5802, GOLDTL 0x004c9830 to 0x004c985f) only stores the pair in the first free slot of ls_NetSavePeerChecksums and writes no file. Each client then writes its own .SRV and .SAV files, and ls_WriteSaveHeader stores the eight collected CRCs in the header (ls_WriteSaveHeader.c:192).
- The results of both ls_SaveGame calls and of ls_WriteSaveHeader in the header probe are not checked. When the probe file cannot be opened for writing or reading, that step is skipped and the CRC sent stays 0 (ls_SaveNetworkGame.c:71,76).
- The answer wait loop has no timeout and does not pump window messages (ls_SaveNetworkGame.c:86).
- GOLD 0x005d7680 and GOLDDETL 0x005c55c0 build the same body, status RELOC.
