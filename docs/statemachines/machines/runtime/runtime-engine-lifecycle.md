# Engine runtime bring-up and teardown

Generated from [`data/runtime/runtime-engine-lifecycle.json`](../../data/runtime/runtime-engine-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md)

Order in which the client starts and stops its base services: error handler, tracked allocator, error context stack, virtual file system and the multimedia timer. main_InitRuntime walks the start order in one call, main_ShutdownClientSubsystems walks the stop order in one call.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-engine-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 12 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Engine runtime bring-up and teardown](../../svg/runtime/runtime-engine-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "Not started" as s0
    state "Error handler started" as s1
    state "Allocator ready" as s2
    state "Error context stack allocated" as s3
    state "VFS mounted" as s4
    state "Timer running" as s5
    state "Timer stopped" as s6
    state "VFS closed" as s7
    state "Error context stack freed" as s8
    state "Allocator shut down" as s9
    state "Error handler closed" as s10
    state "Video shut down" as s11
    [*] --> s0
    s0 --> s1: init-runtime
    s1 --> s2
    s2 --> s3
    s3 --> s4
    s4 --> s5
    s5 --> s6: shutdown
    s6 --> s7
    s7 --> s8
    s8 --> s9
    s9 --> s10
    s10 --> s11
    s11 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not started |  | initial | The game process has just begun. No logging, tracked memory, data files or game clock exist yet. |  |
| Error handler started |  | normal | InitializeLogAndErrorHandler(main_ShutdownEngine, main_NoopCrashCallback, main_GameWindow, 0x10). | [Log and error handler lifecycle](runtime-err-handler-lifecycle.md) |
| Allocator ready |  | normal | The game can now request memory, and each block is recorded. m_init(0xbb80): 48000 tracked block slots. | [Tracked allocator lifecycle](runtime-m-alloc-heap-lifecycle.md) |
| Error context stack allocated |  | normal | The game can now note what it is doing, so an error report can say where it happened. tr_AllocTraceBuffer(0x80): 128 frames of 0x84 bytes. | [Error context stack](runtime-err-context-stack.md) |
| VFS mounted |  | normal | The Screenshots directory is created first, then vfs_init(main_GfxPath, 0) scans the data tree. | [Virtual file system lifecycle](runtime-vfs-lifecycle.md) |
| Timer running |  | normal | The base services are up and the game clock ticks. tb_StartTimer(0xe, 0): periodic 14 ms multimedia timer. | [Time base timer lifecycle](runtime-tb-timer-lifecycle.md) |
| Timer stopped |  | normal | The game clock no longer ticks, so no timed game callback can run during the rest of the teardown. |  |
| VFS closed |  | normal | No game file can be opened any more. vfs_exit(1) reports streams that are still open. |  |
| Error context stack freed |  | normal | The record of what the game was doing (error context frames) has been returned to the allocator. |  |
| Allocator shut down |  | normal | The game's memory is given back to Windows. m_ShutdownAllocator reports and frees leaked blocks. |  |
| Error handler closed |  | normal | Log files got their closing line. From here on a report can only show the "not started" warning box. |  |
| Video shut down |  | final | ShutdownVideo is the last call. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not started | init-runtime |  | Error handler started | Client start: logging and the crash dump filter come first so that every later start step can report problems. |  | `InitializeLogAndErrorHandler` | `main_InitRuntime.c:30` |
| 1 | Error handler started | automatic |  | Allocator ready | The game gets a memory manager that notices forgotten memory. It has room for 48000 live blocks. |  | `m_init` | `main_InitRuntime.c:36` |
| 2 | Allocator ready | automatic |  | Error context stack allocated | Reserves the 128 frame stack on which game code notes what it is doing, for the tracker log. |  | `tr_AllocTraceBuffer` | `main_InitRuntime.c:37` |
| 3 | Error context stack allocated | automatic |  | VFS mounted | Creates the Screenshots folder and indexes the game data tree and its archives, so that later code can open game files by name. |  | `CreateDirectoryA` `vfs_init` | `main_InitRuntime.c:40` |
| 4 | VFS mounted | automatic |  | Timer running | Starts the 14 ms clock that drives game ticks and timed callbacks. The start function reports success from here. | `ret = 1` | `tb_StartTimer` | `main_InitRuntime.c:41` |
| 5 | Timer running | shutdown |  | Timer stopped | Client exit begins by stopping the game clock so nothing ticks during teardown. |  | `tb_ShutdownTimer` | `main_ShutdownClientSubsystems.c:17` |
| 6 | Timer stopped | automatic |  | VFS closed | The game files are closed, with a warning about any file that was left open. |  | `vfs_exit` | `main_ShutdownClientSubsystems.c:18` |
| 7 | VFS closed | automatic |  | Error context stack freed | Releases the error context stack, which must be empty at this point. |  | `tr_FreeStartupBuffer` | `main_ShutdownClientSubsystems.c:19` |
| 8 | Error context stack freed | automatic |  | Allocator shut down | Reports memory that the game never freed and releases it together with the allocator tables. |  | `m_ShutdownAllocator` | `main_ShutdownClientSubsystems.c:20` |
| 9 | Allocator shut down | automatic |  | Error handler closed | The logs get their closing line and the error handler stops. |  | `ShutdownClientLogAndErrorHandler` | `main_ShutdownClientSubsystems.c:21` |
| 10 | Error handler closed | automatic |  | Video shut down | Releases the video subsystem as the last step before the process ends. |  | `ShutdownVideo` | `main_ShutdownClientSubsystems.c:22` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init-runtime` | main_InitRuntime() | Called once during client start. |
| `shutdown` | main_ShutdownClientSubsystems() | Called once during client exit. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ret` | output | int | 0 |  | Return value of main_InitRuntime. Always 1; no start step is checked. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_InitRuntime` | C source | RELOC | GOLDTL `0x00538710` | [`main_InitRuntime.c`](../../../../src/Develop/DieGildeAddOn/game/main_InitRuntime.c) |
| `main_ShutdownClientSubsystems` | C source | RELOC | GOLDTL `0x00538790` | [`main_ShutdownClientSubsystems.c`](../../../../src/Develop/DieGildeAddOn/game/main_ShutdownClientSubsystems.c) |

## Sub-machines

- [Error context stack](runtime-err-context-stack.md): A fixed array of 0x84 byte frames that records what the game is doing (message, module, line). Code pushes a frame before a risky step and pops it after. Overflow, underflow and freeing a non-empty stack hit a breakpoint instruction.
- [Log and error handler lifecycle](runtime-err-handler-lifecycle.md): Start and stop of the Error unit. The handler counts as started while the panic callback pointer is nonzero. The output flag word given at start selects log file, message box, debugger and console output for every later report.
- [Time base timer lifecycle](runtime-tb-timer-lifecycle.md): The time base is a Windows multimedia timer. tb_StartTimer raises the timer resolution, arms a periodic or one-shot event that calls tb_TimerCallback and seeds the random generator. tb_ShutdownTimer kills the event and restores the resolution.
- [Tracked allocator lifecycle](runtime-m-alloc-heap-lifecycle.md): m_init allocates the table of block slots and resets the statistics and the root group. m_ShutdownAllocator reports blocks that are still allocated, frees them, frees the group list and the slot table. While the slot table pointer is 0 every m_alloc call returns 0.
- [Virtual file system lifecycle](runtime-vfs-lifecycle.md): vfs_init scans the game data folder and the archives inside it into a directory tree, so that game code can open files by a path relative to that root. vfs_exit frees the tree, reports and closes streams that are still open and releases the entry pool.

## Notes

- main_InitRuntime ignores the return values of tr_AllocTraceBuffer, vfs_init and tb_StartTimer.
- main_CreateGameWindowAndDevice runs a partial teardown of its own when the Direct3D device cannot be created: m_ShutdownAllocator and ShutdownClientLogAndErrorHandler only (main_CreateGameWindowAndDevice.c:327). See runtime-display-setup.
- The files main_InitRuntime.c and main_ShutdownClientSubsystems.c sit under Units/m_alloc and Units/vfs because of their address, they are client start code.
