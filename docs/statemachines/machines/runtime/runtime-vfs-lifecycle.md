# Virtual file system lifecycle

Generated from [`data/runtime/runtime-vfs-lifecycle.json`](../../data/runtime/runtime-vfs-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md)

vfs_init scans the game data folder and the archives inside it into a directory tree, so that game code can open files by a path relative to that root. vfs_exit frees the tree, reports and closes streams that are still open and releases the entry pool.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-vfs-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 6 | `vfs_RootDir` |

Reviewed: a second reader compared every transition with the code.

![Virtual file system lifecycle](../../svg/runtime/runtime-vfs-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "Not mounted" as s0
    state "Scanning the data folder" as s1
    state "Mounted" as s2
    [*] --> s0
    s0 --> s1: init
    s1 --> s2: [root_found]
    s1 --> s0
    s2 --> s0: exit [open_streams != 0 && verbose]
    s2 --> s0: exit
    s0 --> s0: exit
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not mounted | `vfs_RootDir == 0` | initial | No directory tree exists. Every lookup fails, so no game file can be opened for reading. |  |
| Scanning the data folder |  | choice | The root folder and everything below it, including archives, is being indexed. | [Mount of one path](runtime-vfs-mount-path.md) |
| Mounted | `vfs_RootDir != 0` | normal | Game code can open, read, write and remove files below the root. Each open file is a stream. | [Stream handle lifecycle](runtime-vfs-stream-lifecycle.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not mounted | init |  | Scanning the data folder | The open stream counter is reset, the name compare mode stored and the root folder scanned. | `warned = 0`<br>`closed_leftovers = 0` | `vfs_MountPath` `getcwd` | `vfs.c:3171` |
| 1 | Scanning the data folder | automatic | `root_found` | Mounted | The data folder was found and indexed. The game can now load its files. | `ret = 1` |  | `vfs.c:3179` |
| 2 | Scanning the data folder | automatic |  | Not mounted | The data folder does not exist relative to the working directory. The caller ignores this result, and later file opens fail. | `ret = 0` |  | `vfs.c:3179` |
| 3 | Mounted | exit | `open_streams != 0 && verbose` | Not mounted | Some game code forgot to close files. The count is reported, then every stream still in the pool is closed and the tree and the pools are freed. | `warned = 1`<br>`closed_leftovers = open_streams` | `vfs_FreeDirs` `ReportClientMessage` `m_pool_first` `CloseVfsStream` `m_pool_next` `m_pool_free_all` | `vfs.c:3214` |
| 4 | Mounted | exit |  | Not mounted | Normal unmount: the directory tree is freed, leftover streams are closed without a warning and the pools released. | `warned = 0`<br>`closed_leftovers = open_streams` | `vfs_FreeDirs` `m_pool_first` `CloseVfsStream` `m_pool_next` `m_pool_free_all` | `vfs.c:3210` |
| 5 | Not mounted | exit |  | Not mounted | Without a tree vfs_FreeDirs is skipped. Streams that do not need the tree (memory streams from vfs_OpenStream) are still reported when verbose and closed, then the stream counter and the compare mode are reset. | `warned = open_streams != 0 && verbose`<br>`closed_leftovers = open_streams` | `ReportClientMessage` `m_pool_first` `CloseVfsStream` `m_pool_next` `m_pool_free_all` | `vfs.c:3224` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | vfs_init(root, flag) | Client start mounts the data folder named by main_GfxPath. |
| `exit` | vfs_exit(verbose) | Client exit unmounts the file system. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `root_found` | input | bool | 1 |  | The root folder exists on disk, so the scan returns a directory node. |
| `verbose` | input | bool | 1 |  | Argument of vfs_exit. The client passes 1 and so asks for the leftover stream warning. |
| `open_streams` | input | int | 0 | 0.. | vfs_OpenStreamCount when vfs_exit runs: streams the game opened and never closed. |
| `case_flag` | input | bool | 0 |  | Second argument of vfs_init, stored as the name compare mode. The client passes 0. |
| `ret` | output | int | 0 |  | Return value of vfs_init: 1 when the root folder was found. |
| `warned` | output | bool | 0 |  | The message "%i vfs_file(s) were left open!" was reported. |
| `closed_leftovers` | output | int | 0 |  | Streams that vfs_exit closed on behalf of the game. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `vfs_init` | C source | RELOC | GOLDTL `0x00431070` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |
| `vfs_exit` | C source | RELOC | GOLDTL `0x004310f0` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |
| `vfs_FreeDirs` | C source | RELOC | GOLDTL `0x0042fc50` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |

## Sub-machines

- [Mount of one path](runtime-vfs-mount-path.md): vfs_MountPath decides what a path is. A name with an archive extension is opened as a zip archive and its members are added under a directory named after the archive. Anything else is listed as a folder: sub folders recurse, archive files recurse into the archive branch and plain files are added with their last write time.
- [Stream handle lifecycle](runtime-vfs-stream-lifecycle.md): A stream is a 0x140 byte record from the stream pool that stands for one open game file or one memory buffer. vfs_Tfopen opens a file by virtual path as a plain file, a gzip file or a zip member. vfs_OpenStream wraps a memory buffer for raw or deflate coded access. CloseVfsStream releases whatever the stream holds.

## Notes

- vfs_init has no guard against a second call. It would replace the root pointer without freeing the old tree.
- The SERVER builds use the names vfs_ServerItemPool and vfs_ServerStreamPool for the same pools and log "vfs_init(): enter" style lines through LogMessageInternal. The client build compiles the log macro to nothing.
- The source comment says the SERVER link discards the body of vfs_exit.
