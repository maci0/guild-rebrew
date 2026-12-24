# Mount of one path

Generated from [`data/runtime/runtime-vfs-mount-path.json`](../../data/runtime/runtime-vfs-mount-path.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) / [Virtual file system lifecycle](runtime-vfs-lifecycle.md)

vfs_MountPath decides what a path is. A name with an archive extension is opened as a zip archive and its members are added under a directory named after the archive. Anything else is listed as a folder: sub folders recurse, archive files recurse into the archive branch and plain files are added with their last write time.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-vfs-mount-path)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 3 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![Mount of one path](../../svg/runtime/runtime-vfs-mount-path.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Classify the path" as s1
    state "Listing a folder" as s2
    [*] --> s0
    s0 --> s1: mount
    s1 --> s0: [!ends_with_slash && ext_kind == 1 && zip_opens]
    s1 --> s0: [!ends_with_slash && ext_kind == 1]
    s1 --> s0: [!ends_with_slash && ext_kind == 2]
    s1 --> s2: [dir_exists]
    s1 --> s0
    s2 --> s2: entry [entry_kind == 0]
    s2 --> s2: entry [entry_kind == 1]
    s2 --> s2: entry [entry_kind == 2]
    s2 --> s2: entry
    s2 --> s0: end-of-dir [is_root]
    s2 --> s0: end-of-dir
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No path is being mounted. The result of the last call is in ret. |  |
| Classify the path |  | choice | The path is lower or upper cased by the compare mode and its last character and extension decide between archive and folder. |  |
| Listing a folder |  | normal | A directory node exists for the folder and its entries are taken one at a time. | [Directory node lifecycle](runtime-vfs-dir-node-lifecycle.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | mount |  | Classify the path | A path arrives, either the data root from vfs_init or a sub path from the recursion. | `files = 0`<br>`subdirs = 0`<br>`archives = 0`<br>`finished = 0`<br>`ret = 0` |  | `vfs_MountPath:19` |
| 1 | Classify the path | automatic | `!ends_with_slash && ext_kind == 1 && zip_opens` | Idle | The path is a game archive. Every member with a nonzero size is entered under a directory named like the archive without its extension, with its position in the zip and its DOS date. | `archives = 1` | `vfs_ScanArchive` `unzOpen` `vfs_GetSubDir` `vfs_AddPath` `unzClose` | `vfs_MountPath:29` |
| 2 | Classify the path | automatic | `!ends_with_slash && ext_kind == 1` | Idle | The archive cannot be opened as a zip file and contributes nothing to the tree. |  |  | `vfs_ScanArchive:12` |
| 3 | Classify the path | automatic | `!ends_with_slash && ext_kind == 2` | Idle | A path with some other extension is neither archive nor folder. Nothing is mounted. |  |  | `vfs_MountPath:26` |
| 4 | Classify the path | automatic | `dir_exists` | Listing a folder | The path is a folder. Its node is found or created under the parent, named by the last path component (the full path for the root). | `ret = 1` | `FindFirstFileA` `vfs_GetSubDir` | `vfs_MountPath:60` |
| 5 | Classify the path | automatic |  | Idle | The folder does not exist or is unreadable. No node is returned. |  |  | `vfs_MountPath:41` |
| 6 | Listing a folder | entry | `entry_kind == 0` | Listing a folder | The entries "." and ".." are skipped. |  |  | `vfs_MountPath:62` |
| 7 | Listing a folder | entry | `entry_kind == 1` | Listing a folder | A sub folder is mounted below this node by a recursive call. | `subdirs++` | `vfs_MountPath` | `vfs_MountPath:69` |
| 8 | Listing a folder | entry | `entry_kind == 2` | Listing a folder | A file with an archive extension is not listed as a file. It is mounted as an archive below this node. | `archives++` | `vfs_MountPath` | `vfs_MountPath:81` |
| 9 | Listing a folder | entry |  | Listing a folder | A plain file on disk is added with its last write time packed as a DOS date, which later decides between this copy and a copy inside an archive. | `files++` | `FileTimeToLocalFileTime` `FileTimeToSystemTime` `vfs_AddFile` | `vfs_MountPath:91` |
| 10 | Listing a folder | end-of-dir | `is_root` | Idle | The outermost call is done: all pending entry lists in the tree are turned into sorted file tables, so lookups start to work. | `finished = 1` | `FindClose` `vfs_FinishFiles` | `vfs_MountPath:107` |
| 11 | Listing a folder | end-of-dir |  | Idle | A nested folder is done. Its entries stay pending until the outermost call finishes the tree. |  | `FindClose` | `vfs_MountPath:103` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `mount` | vfs_MountPath(path, parent) | One path is to be added to the tree. |
| `entry` | FindNextFileA entry | The folder listing delivers one more entry. |
| `end-of-dir` | End of folder listing | FindNextFileA has no more entries. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_root` | input | bool | 1 |  | parent == 0: this is the outermost call made by vfs_init. |
| `ends_with_slash` | input | bool | 1 |  | The path ends in '/' or '\', which marks it as a folder. |
| `ext_kind` | input | int | 0 | 0 = none, 1 = archive (.BIN5 .BIN4 .BIN3 .BIN2 .BIN1 .BIN0 .BIN), 2 = other | Extension of the path. |
| `dir_exists` | input | bool | 1 |  | FindFirstFileA finds at least one entry in the folder. |
| `zip_opens` | input | bool | 1 |  | unzOpen can read the archive. |
| `entry_kind` | input | int | 3 | 0 = . or .., 1 = sub folder, 2 = archive file, 3 = plain file | Kind of the folder entry delivered by the next entry event. |
| `files` | internal | int | 0 |  | Plain files added to this folder's node. |
| `subdirs` | internal | int | 0 |  | Sub folders mounted by recursion. |
| `archives` | internal | int | 0 |  | Archives scanned. |
| `finished` | output | bool | 0 |  | vfs_FinishFiles ran over the whole tree, which makes every directory searchable. |
| `ret` | output | int | 0 |  | 1 when a directory node is returned. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `vfs_MountPath` | C source | RELOC | GOLDTL `0x0042f6d0` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |
| `vfs_ScanArchive` | C source | RELOC | GOLDTL `0x0042fb20` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |

## Sub-machines

- [Directory node lifecycle](runtime-vfs-dir-node-lifecycle.md): A directory node collects its files in a linked list of pending entries while the tree is scanned. vfs_FinishFiles turns the list into a table sorted by name and marks the node loaded. Lookups use binary search and only see loaded nodes.

## Notes

- Archive extensions are stored 6 bytes apart in vfs_ArchiveExtensions in the order .BIN5, .BIN4, .BIN3, .BIN2, .BIN1, .BIN0, .BIN. The index in this list is the archive number stored with each packed entry (0 for .BIN5, 6 for .BIN).
- vfs_ScanArchive passes the zip position as the `stamp` argument and the member's DOS date (info[4]) as the `offset` argument of the add call. The loose file branch passes the packed last write time in the same `offset` argument (vfs_MountPath:98, vfs_ScanArchive:34). The field named offset therefore holds a DOS date and time.
- The model handles one folder level. Recursive calls are shown as calls on the entry transitions.
