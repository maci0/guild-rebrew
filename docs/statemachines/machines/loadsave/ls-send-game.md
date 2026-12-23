# ls_SendGame: host uploads the savegame

Generated from [`data/loadsave/ls-send-game.json`](../../data/loadsave/ls-send-game.json). Do not edit.

[Atlas](../../README.md) / [loadsave](README.md) / [All systems of the game](../app/game-systems.md) / [Saving and loading overview](loadsave-overview.md) / [ls_StartNetworkGame: client start of a new network game](ls-start-network-game.md)

The host client reads a savegame file into memory, announces its size rounded up to the next multiple of 128 and queues it in 128 byte chunks for the server, pumping the command queue between chunks. It returns when the client packet queue is empty.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ls-send-game)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 3 (Component) | 6 | 10 | `bytes_queued (local), cm_ClientPacketQueueHead` |

Reviewed: a second reader compared every transition with the code.

![ls_SendGame: host uploads the savegame](../../svg/loadsave/ls-send-game.svg)

```mermaid
stateDiagram-v2
    state "Not sending" as s0
    state "Read file" as s1
    state "Queue chunks" as s2
    state "Wait for queue" as s3
    state "Upload queued" as s4
    state "Upload failed" as s5
    [*] --> s0
    s0 --> s5: call [!open_ok]
    s0 --> s1: call
    s1 --> s5: [!alloc_ok || !read_ok]
    s1 --> s2
    s2 --> s2: pass [chunk_ok && queued + 128 ＜ transfer && chunks %…]
    s2 --> s2: pass [chunk_ok && queued + 128 ＜ transfer]
    s2 --> s3: pass [chunk_ok]
    s2 --> s2: pass
    s3 --> s3: pass [!queue_empty]
    s3 --> s4: pass
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not sending |  | initial | No upload is running. |  |
| Read file |  | choice | The whole file is read into a buffer of the rounded size. |  |
| Queue chunks |  | normal | The size announcement is queued (cm_RequestSendGameHeader) and the file follows in 128 byte chunks. |  |
| Wait for queue |  | normal | All chunks are queued. The host keeps pumping until every packet has left. |  |
| Upload queued |  | final | Buffer and file are released and 1 is returned. |  |
| Upload failed |  | final | The file could not be opened, held in memory or read. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not sending | call | `!open_ok` | Upload failed | The savegame file does not exist. | `ret = 0` | `vfs_Tfopen` | `ls_SendGame.c:36` |
| 1 | Not sending | call |  | Read file | The file size is measured and rounded up so that it divides into whole chunks. An exact multiple of 128 still gets one extra chunk. | `transfer = (size / 128 + 1) * 128`<br>`queued = 0`<br>`chunks = 0` | `vfs_fseek` `vfs_TellStream` | `ls_SendGame.c:41` |
| 2 | Read file | automatic | `!alloc_ok \|\| !read_ok` | Upload failed | There is not enough memory or the file cannot be read. After a failed read the buffer is freed as well. | `ret = 0` | `m_alloc` `vfs_ReadData` `m_FreeTracked` `CloseVfsStream` | `ls_SendGame.c:44` |
| 3 | Read file | automatic |  | Queue chunks | The server is told how many bytes will come (command 8 on the server side). |  | `cm_RequestSendGameHeader` | `ls_SendGame.c:53` |
| 4 | Queue chunks | pass | `chunk_ok && queued + 128 < transfer && chunks % 16 == 0` | Queue chunks | A chunk is queued. On the first chunk and every sixteenth after it (1st, 17th, 33rd) the host pauses 15 ms. | `queued += 128`<br>`chunks++`<br>`sleeps++` | `cm_SendLoadChunk` `main_PumpWindowMessages` `cm_StepCommandQueue` | `ls_SendGame.c:60` |
| 5 | Queue chunks | pass | `chunk_ok && queued + 128 < transfer` | Queue chunks | A chunk is queued for the server. | `queued += 128`<br>`chunks++` | `cm_SendLoadChunk` `main_PumpWindowMessages` `cm_StepCommandQueue` | `ls_SendGame.c:57` |
| 6 | Queue chunks | pass | `chunk_ok` | Wait for queue | The whole savegame is queued and only has to leave the host's computer. | `queued += 128`<br>`chunks++` | `cm_SendLoadChunk` `main_PumpWindowMessages` `cm_StepCommandQueue` | `ls_SendGame.c:57` |
| 7 | Queue chunks | pass |  | Queue chunks | The client's packet queue is full. The same chunk is tried again after the queue was pumped. |  | `main_PumpWindowMessages` `cm_StepCommandQueue` | `ls_SendGame.c:64` |
| 8 | Wait for queue | pass | `!queue_empty` | Wait for queue | Packets are still waiting to be sent. |  | `main_PumpWindowMessages` `cm_StepCommandQueue` | `ls_SendGame.c:67` |
| 9 | Wait for queue | pass |  | Upload queued | The whole savegame has left the host's computer. | `ret = 1` | `m_FreeTracked` `CloseVfsStream` | `ls_SendGame.c:71` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ls_SendGame(path) | Called by ls_StartNetworkGame and ls_LoadNetworkGame on the host. |
| `pass` | Loop pass | One pass of the chunk loop or the drain loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `open_ok` | input | bool | 1 |  | vfs_Tfopen returned a stream. |
| `alloc_ok` | input | bool | 1 |  | m_alloc returned a buffer. |
| `read_ok` | input | bool | 1 |  | vfs_ReadData did not return -1. |
| `size` | input | int | 300 | 0..4096 | File size in bytes. |
| `chunk_ok` | input | bool | 1 |  | cm_SendLoadChunk did not return -1. |
| `queue_empty` | input | bool | 1 |  | cm_ClientPacketQueueHead is 0. |
| `transfer` | internal | int | 0 |  | transfer_size = (size / 128 + 1) * 128. |
| `queued` | output | int | 0 |  | bytes_queued. |
| `chunks` | output | int | 0 |  | chunks_queued. |
| `sleeps` | output | int | 0 |  | Sleep(15) calls. |
| `ret` | output | int | 0 | 0 = failed, 1 = sent | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ls_SendGame` | C source | RELOC | GOLDTL `0x005259f0` | [`ls_SendGame.c`](../../../../src/Develop/DieGildeAddOn/loadsave/loadsave_c/ls_SendGame.c) |

## Notes

- The sleep follows the count before the increment, so it comes on the 1st, 17th, 33rd chunk and so on. When the final chunk is one of them it also sleeps; the model leaves that sleep out for brevity (ls_SendGame.c:60).
- The bytes between the file size and the rounded size are whatever m_alloc returned. They are sent as part of the last chunk.
- The server stores the chunks in server-save-upload (server slice). GOLD 0x00520a60 and GOLDDETL 0x0050ecc0 build the same body, status RELOC.
