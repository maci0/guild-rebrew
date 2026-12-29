# File entry source override

Generated from [`data/runtime/runtime-vfs-file-entry-override.json`](../../data/runtime/runtime-vfs-file-entry-override.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) / [Virtual file system lifecycle](runtime-vfs-lifecycle.md) / [Mount of one path](runtime-vfs-mount-path.md) / [Directory node lifecycle](runtime-vfs-dir-node-lifecycle.md)

When the same file name is offered more than once, vfs_IAddFile decides which copy the game will read: the loose file on disk or an archive member. The newer date wins, an archive listed earlier in the extension table wins over a later one, a loose file wins a tie, and a file the game has written carries the highest date, so only an archive ranking before its kept archive number can take it back.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-vfs-file-entry-override)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 21 | `entry.source` |

Reviewed: a second reader compared every transition with the code.

![File entry source override](../../svg/runtime/runtime-vfs-file-entry-override.svg)

```mermaid
stateDiagram-v2
    state "Name unknown" as s0
    state "Loose file on disk" as s1
    state "Archive member" as s2
    state "Written by the game" as s3
    [*] --> s0
    s0 --> s1: add [!new_packed]
    s0 --> s2: add
    s1 --> s2: add [new_packed && new_date ＞ date]
    s1 --> s1: add [!new_packed && new_date ＞ date]
    s1 --> s1: add
    s2 --> s1: add [!new_packed && (new_date ＞ date || archive ＞ 0)]
    s2 --> s1: add [!new_packed && new_date == date]
    s2 --> s2: add [new_packed && (new_date ＞ date || new_archive ＜…]
    s2 --> s2: add
    s0 --> s0: open-write [!dirs_ok]
    s0 --> s3: open-write
    s1 --> s3: open-write
    s2 --> s2: open-write [!dirs_ok]
    s2 --> s3: open-write
    s3 --> s3: open-write
    s3 --> s2: add [new_packed && new_archive ＜ archive]
    s3 --> s1: add [!new_packed && new_archive ＜ archive]
    s3 --> s3: add
    s1 --> s0: remove
    s3 --> s0: remove
    s2 --> s2: remove
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Name unknown |  | initial | No copy of this file name has been seen in the directory. |  |
| Loose file on disk | `source == 0` | normal | Reads of this name open the file in the data folder. |  |
| Archive member | `source != 0` | normal | Reads of this name open the member inside the recorded archive. |  |
| Written by the game | `offset == 0xffffffff` | normal | The game created or overwrote this file. The stored date is the highest possible value, so no newer scan result exists. The archive number is kept from the archive member it replaced, so a later offer from a lower numbered archive, or a loose file when that number is above 0, still takes the name back. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Name unknown | add | `!new_packed` | Loose file on disk | First copy seen is a file on disk. | `date = new_date`<br>`archive = 0`<br>`replaced = 1` |  | `0x0042eca0` |
| 1 | Name unknown | add |  | Archive member | First copy seen is an archive member. | `date = new_date`<br>`archive = new_archive`<br>`replaced = 1` |  | `0x0042eca0` |
| 2 | Loose file on disk | add | `new_packed && new_date > date` | Archive member | An archive holds a newer version than the file on disk, so the archive member is used. | `date = new_date`<br>`archive = new_archive`<br>`replaced = 1` |  | `0x0042ea0b` |
| 3 | Loose file on disk | add | `!new_packed && new_date > date` | Loose file on disk | The same loose file is offered again with a newer date and the entry is refreshed. | `date = new_date`<br>`replaced = 1` |  | `0x0042ea0b` |
| 4 | Loose file on disk | add |  | Loose file on disk | The offered copy is not newer. The file on disk stays in use. | `replaced = 0` |  | `0x0042ea19` |
| 5 | Archive member | add | `!new_packed && (new_date > date \|\| archive > 0)` | Loose file on disk | A file on disk replaces the archive member when it is newer, and always when the member comes from any archive other than .BIN5, because a loose file counts as archive number 0. | `date = new_date`<br>`archive = 0`<br>`replaced = 1` |  | `0x0042ea14` |
| 6 | Archive member | add | `!new_packed && new_date == date` | Loose file on disk | Same date in a .BIN5 archive and on disk: the entry is switched to the file on disk. | `archive = 0`<br>`replaced = 1` |  | `0x0042ea19` |
| 7 | Archive member | add | `new_packed && (new_date > date \|\| new_archive < archive)` | Archive member | Another archive offers a newer member, or the archive ranks earlier in the extension table (.BIN5 before .BIN4 and so on, .BIN last). Its member is used. | `date = new_date`<br>`archive = new_archive`<br>`replaced = 1` |  | `0x0042ea14` |
| 8 | Archive member | add |  | Archive member | The offered copy loses. The recorded archive member stays in use. | `replaced = 0` |  | `0x0042ea19` |
| 9 | Name unknown | open-write | `!dirs_ok` | Name unknown | A missing folder cannot be created. vfs_Tfopen returns 0 and no entry is added. |  | `vfs_ICreateDirectories` | `0x00430412` |
| 10 | Name unknown | open-write |  | Written by the game | The game writes a new file. Missing folders are created and the name is entered with the date 0xffffffff. | `date = -1`<br>`archive = 0`<br>`replaced = 1` | `vfs_ICreateDirectories` `vfs_IAddFileAndDir` | `0x00430438` |
| 11 | Loose file on disk | open-write |  | Written by the game | The game overwrites a file on disk. Date becomes 0xffffffff, source and position 0. | `date = -1`<br>`replaced = 1` |  | `0x0043047b` |
| 12 | Archive member | open-write | `!dirs_ok` | Archive member | A missing folder cannot be created. vfs_Tfopen returns 0 and the archive member stays in use. |  | `vfs_ICreateDirectories` | `0x00430412` |
| 13 | Archive member | open-write |  | Written by the game | The game writes a file that so far only existed inside an archive. Missing folders are created and the entry is redirected to the new file on disk: date 0xffffffff, source and position 0. The archive number and the entry count stay as they were. | `date = -1`<br>`replaced = 1` | `vfs_ICreateDirectories` | `0x0043047b` |
| 14 | Written by the game | open-write |  | Written by the game | The game writes the same file again. |  |  | `0x0043047b` |
| 15 | Written by the game | add | `new_packed && new_archive < archive` | Archive member | A member of an archive that ranks before the kept archive number takes the entry back, and reads go to the archive again. | `date = new_date`<br>`archive = new_archive`<br>`replaced = 1` |  | `0x0042ea14` |
| 16 | Written by the game | add | `!new_packed && new_archive < archive` | Loose file on disk | The written file kept the archive number of the member it replaced. A loose file offer with archive number 0 ranks before it and takes the entry, with its own date. | `date = new_date`<br>`archive = 0`<br>`replaced = 1` |  | `0x0042ea14` |
| 17 | Written by the game | add |  | Written by the game | No scan result is newer than the highest date value and the offer's archive number is not lower than the stored one, so the written file stays. | `replaced = 0` |  | `0x0042ea19` |
| 18 | Loose file on disk | remove |  | Name unknown | The file is deleted from disk and from the directory table. | `replaced = 0` | `remove` | `vfs_RemoveFile:21` |
| 19 | Written by the game | remove |  | Name unknown | A file the game wrote, such as a save game, is deleted again. | `replaced = 0` | `remove` | `vfs_RemoveFile:21` |
| 20 | Archive member | remove |  | Archive member | Archive members cannot be deleted. The call reports failure. | `replaced = 0` |  | `vfs_RemoveFile:9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `add` | vfs_IAddFile(name, dir, source, pos, num, archive, date) | The scan offers one more copy of this file name. |
| `open-write` | vfs_Tfopen(path, "w") | The game opens this file for writing. |
| `remove` | vfs_RemoveFile(path) | The game deletes this file. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `new_packed` | input | bool | 0 |  | The offered copy is an archive member (source != 0). |
| `new_date` | input | int | 100 | 0.. | DOS date and time of the offered copy, passed in the argument named offset. Compared unsigned. |
| `new_archive` | input | int | 0 | 0..6 | Archive number of the offered copy: 0 for .BIN5 up to 6 for .BIN. Loose files pass 0. |
| `dirs_ok` | input | bool | 1 |  | vfs_ICreateDirectories could create the folders of the path. It runs for a new name and for an archive member, not for a loose file. |
| `date` | internal | int | 0 |  | Date stored in the entry. |
| `archive` | internal | int | 0 |  | Archive number stored in the entry. |
| `replaced` | output | bool | 0 |  | The last offer took over the entry. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `vfs_IAddFile` | native disassembly | EXACT | GOLDTL `0x0042e740` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |
| `vfs_Tfopen` | native disassembly | EXACT | GOLDTL `0x0042ff50` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |
| `vfs_RemoveFile` | C source | EXACT | GOLDTL `0x0042fe60` | [`vfs.c`](../../../../src/Develop/Units/vfs/vfs.c) |

## Notes

- Native compare in the loaded branch: `cmp new_date, entry.date; ja replace` (0x0042ea0b), `cmp new_date, -1; je replace` (0x0042ea0f), `cmp new_archive, entry.archive; jb replace` (0x0042ea14), then equality and source == 0 (0x0042ea19 to 0x0042ea24). The pending list branch repeats the same test at 0x0042ec2f to 0x0042ec4d.
- Both compares are unsigned, so the value 0xffffffff used for written files is the largest date.
- In the tie case the code clears source, zip position, entry count and archive number (0x0042ea2a). The model shows this as the switch to the loose file.
- The model treats an add with date 0xffffffff (the add call inside vfs_Tfopen) as the open-write event.
- vfs_Tfopen marks the entry as written (0x0043047b to 0x00430485) before it opens the file. If the open fails afterwards the entry keeps the date 0xffffffff.
- vfs_RemoveFile also fails, returning 0 and keeping the entry, when the directory is not loaded (vfs_RemoveFile:11).
