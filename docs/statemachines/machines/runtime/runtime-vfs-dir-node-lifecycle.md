# Directory node lifecycle

Generated from [`data/runtime/runtime-vfs-dir-node-lifecycle.json`](../../data/runtime/runtime-vfs-dir-node-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) / [Virtual file system lifecycle](runtime-vfs-lifecycle.md) / [Mount of one path](runtime-vfs-mount-path.md)

A directory node collects its files in a linked list of pending entries while the tree is scanned. vfs_FinishFiles turns the list into a table sorted by name and marks the node loaded. Lookups use binary search and only see loaded nodes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-vfs-dir-node-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 3 | 16 | `dir->loaded` |

Reviewed: a second reader compared every transition with the code.

![Directory node lifecycle](../../svg/runtime/runtime-vfs-dir-node-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "No node" as s0
    state "Collecting entries" as s1
    state "Sorted and searchable" as s2
    [*] --> s0
    s0 --> s1: get-subdir
    s1 --> s1: get-subdir
    s2 --> s2: get-subdir
    s1 --> s1: add-file [name_known]
    s1 --> s1: add-file
    s1 --> s1: find-file
    s1 --> s1: remove-file
    s1 --> s2: finish
    s2 --> s2: finish
    s2 --> s2: add-file [name_known && count ＞ 0]
    s2 --> s2: add-file
    s2 --> s2: find-file
    s2 --> s2: remove-file [name_known && count ＞ 0 && entry_is_loose]
    s2 --> s2: remove-file
    s1 --> s0: free-dirs
    s2 --> s0: free-dirs
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No node |  | initial | The folder or archive has not been seen yet, or the tree was freed. |  |
| Collecting entries | `loaded == 0` | normal | Files found by the scan are appended to a list. The directory is invisible to lookups until it is finished. |  |
| Sorted and searchable | `loaded != 0` | normal | The directory has a name sorted file table. Game code can find, add and remove files in it. | [File entry source override](runtime-vfs-file-entry-override.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No node | get-subdir |  | Collecting entries | First mention of this folder or archive: an empty node is appended to the parent's child list. | `pending = 0`<br>`count = 0` | `m_alloc` | `vfs_GetSubDir:15` |
| 1 | Collecting entries | get-subdir |  | Collecting entries | The folder was already seen in this scan, for example as a folder on disk and as an archive of the same name. Both feed the same node. |  |  | `vfs_GetSubDir:11` |
| 2 | Sorted and searchable | get-subdir |  | Sorted and searchable | A later lookup of the same name returns the existing node. |  |  | `vfs_GetSubDir:11` |
| 3 | Collecting entries | add-file | `name_known` | Collecting entries | The same file name was already collected from another source. A "vfs: name collision" text is formatted and the override rule decides which copy is kept. |  | `vfs_GetDirPath` `sprintf` | `0x0042eaf7` |
| 4 | Collecting entries | add-file |  | Collecting entries | A new file name is appended to the pending list with its source, date and archive number. | `pending++` | `m_PoolAlloc` | `0x0042eca0` |
| 5 | Collecting entries | find-file |  | Collecting entries | A directory that is still collecting cannot be searched, so the lookup finds nothing here. | `found = 0` |  | `vfs_FindFile:10` |
| 6 | Collecting entries | remove-file |  | Collecting entries | Nothing can be found in an unfinished directory, so nothing is removed. | `removed = 0` |  | `vfs_RemoveFile:11` |
| 7 | Collecting entries | finish |  | Sorted and searchable | The pending list is copied into one block that holds the table and the names, the list items go back to the pool and the table is sorted by name. | `count = pending`<br>`pending = 0` | `m_alloc` `m_pool_free` `qsort` | `vfs_FinishFiles:46` |
| 8 | Sorted and searchable | finish |  | Sorted and searchable | Finishing a loaded directory again finds no pending items and sets the table count to 0, so vfs_FindFile no longer sees its files although the block is kept. Only the two scan roots call vfs_FinishFiles and no caller re-finishes a loaded node, so this path looks unreachable. | `count = 0` |  | `vfs_FinishFiles:43` |
| 9 | Sorted and searchable | add-file | `name_known && count > 0` | Sorted and searchable | The name exists in the table. The override rule decides whether the entry now points at the new copy. |  |  | `0x0042ea0b` |
| 10 | Sorted and searchable | add-file |  | Sorted and searchable | A new name is inserted at its sorted position. The table is rebuilt in a new block one entry larger and the old block freed. | `count++` | `m_alloc` `m_FreeTracked` | `0x0042e862` |
| 11 | Sorted and searchable | find-file |  | Sorted and searchable | Binary search over the sorted table. With the recurse option the search continues in child directories. | `found = name_known && count > 0` | `bsearch` | `vfs_FindFile:11` |
| 12 | Sorted and searchable | remove-file | `name_known && count > 0 && entry_is_loose` | Sorted and searchable | A file on disk is deleted: its table entry is closed up (the table is freed when it was the last entry) and the file removed from disk. The entry is dropped even when the disk delete fails; the call then returns 0. | `count--`<br>`removed = disk_ok` | `vfs_GetFilePath` `remove` `m_FreeTracked` | `vfs_RemoveFile:14` |
| 13 | Sorted and searchable | remove-file |  | Sorted and searchable | The file is unknown or lives inside an archive. Archive members cannot be deleted. | `removed = 0` |  | `vfs_RemoveFile:26` |
| 14 | Collecting entries | free-dirs |  | No node | Unmount: pending entries go back to the pool and the node is freed together with its children and siblings. | `pending = 0`<br>`count = 0` | `m_pool_free` `m_FreeTracked` | `vfs_FreeDirs:14` |
| 15 | Sorted and searchable | free-dirs |  | No node | Unmount: the file table and the node are freed together with its children and siblings. | `pending = 0`<br>`count = 0` | `m_FreeTracked` | `vfs_FreeDirs:18` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `get-subdir` | vfs_GetSubDir(name, parent) | The scan needs the node for a folder or archive name. |
| `add-file` | vfs_AddFile(name, dir, ...) | The scan, or a file opened for writing, enters a file name. |
| `finish` | vfs_FinishFiles(dir, recurse) | End of the scan, or a new directory created for a written file. |
| `find-file` | vfs_FindFile(name, dir, ...) | A path lookup reaches this directory. |
| `remove-file` | vfs_RemoveFile(path, root) | Game code deletes a file, for example a save game. |
| `free-dirs` | vfs_FreeDirs(node) | The file system is unmounted. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `name_known` | input | bool | 0 |  | The name given to the call already exists in this directory. |
| `entry_is_loose` | input | bool | 1 |  | The found entry is a file on disk (source == 0), not an archive member. |
| `disk_ok` | input | bool | 1 |  | The C runtime remove() of the file on disk succeeded (returned 0). |
| `pending` | internal | int | 0 | 0.. | Entries in the pending list (dir->items). |
| `count` | internal | int | 0 | 0.. | dir->count: entries in the sorted table. |
| `found` | output | bool | 0 |  | vfs_FindFile returned an entry. |
| `removed` | output | bool | 0 |  | Return value of vfs_RemoveFile: 1 when the entry was dropped and remove() deleted the file on disk. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `vfs_GetSubDir` | C source | RELOC | GOLDTL `0x0042e5a0` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |
| `vfs_FindFile` | C source | RELOC | GOLDTL `0x0042e690` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |
| `vfs_AddFile` | native disassembly | RELOC | GOLDTL `0x0042e740` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |
| `vfs_FinishFiles` | C source | RELOC | GOLDTL `0x0042ee50` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |
| `vfs_RemoveFile` | C source | RELOC | GOLDTL `0x0042fe60` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |
| `vfs_FreeDirs` | C source | RELOC | GOLDTL `0x0042fc50` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |

## Sub-machines

- [File entry source override](runtime-vfs-file-entry-override.md): When the same file name is offered more than once, vfs_AddFile decides which copy the game will read: the loose file on disk or a member of one of the archives. The newer date wins, an archive listed earlier in the extension table wins over a later one, a loose file wins a tie, and a file the game has written carries the highest date, so only an archive that ranks before its kept archive number can take it back.

## Notes

- The branches of vfs_AddFile were checked in the native code: lookup call 0x0042e76d, sorted insert 0x0042e862, first entry of an empty table 0x0042e9a4, pending list walk 0x0042ea5c, pool allocations 0x0042eaa0 and 0x0042eca0.
- The sort uses vfs_CompareFilesNoCase when the flag given to vfs_init is nonzero and vfs_CompareFiles otherwise (vfs_FinishFiles:36).
- The collision text is only logged in SERVER builds. The client formats it and drops it.
