# ls_LoadSavegameHeader

Generated from [`data/loadsave/ls-load-savegame-header.json`](../../data/loadsave/ls-load-savegame-header.json). Do not edit.

[Atlas](../../README.md) / [loadsave](README.md) / [All systems of the game](../app/game-systems.md) / [Saving and loading overview](loadsave-overview.md) / [ls_LoadSavegame read sequence](ls-load-savegame.md)

Reads the save header field by field. The first dword is the format version and decides which later fields exist. The header also carries the 160 by 120 preview picture shown in the load dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ls-load-savegame-header)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 12 | `ls_FileVersion, position in ls_LoadSavegameHeader` |

Reviewed: a second reader compared every transition with the code.

![ls_LoadSavegameHeader](../../svg/loadsave/ls-load-savegame-header.svg)

```mermaid
stateDiagram-v2
    state "Version" as s0
    state "Basic fields" as s1
    state "Session fields" as s2
    state "Preview picture" as s3
    state "Tail fields" as s4
    state "Header read" as s5
    state "Read failed" as s6
    state "Version too old" as s7
    [*] --> s0
    s0 --> s6: step [!read_ok]
    s0 --> s1: step
    s1 --> s6: step [!read_ok]
    s1 --> s2: step [version ≥ 0x10028]
    s1 --> s4: step
    s2 --> s6: step [!read_ok]
    s2 --> s3: step
    s3 --> s6: step [!read_ok]
    s3 --> s4: step
    s4 --> s7: step [version ＜ 0x10025]
    s4 --> s6: step [!read_ok]
    s4 --> s5: step
    s5 --> [*]
    s6 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Version |  | initial | A 0xe100 byte scratch buffer is allocated and the version dword is read into ls_FileVersion. |  |
| Basic fields |  | normal | Flag byte (+4), 0x20 byte title (+5), 8 bytes (+0x28) and one byte (+0x30). From version 0x10033 the player count byte (+0x31). |  |
| Session fields |  | normal | Only from version 0x10028: game clock (+0x32), player first name (+0x40), from 0x10054 the last name (+0x50) and two more fields, session settings (+0x60 to +0x6d), two dwords at +0x70 (from 0x1002b, else -1) and from 0x10034 eight dwords at +0x78. |  |
| Preview picture |  | normal | 0xe100 bytes of 24 bit pixels (160 by 120). The client converts them to the screen format for the load dialog. The server only skips them. |  |
| Tail fields |  | normal | The scratch buffer is freed. A dword at +0x98 (from 0x10038, else 2) and 0x60 bytes at +0x9c (from 0x10039, else the legacy title) follow. |  |
| Header read |  | final | The caller can test version and flags. |  |
| Read failed |  | final | The file ended early. 0 is returned straight from the failing read. |  |
| Version too old |  | final | Files below version 0x10025 are refused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Version | step | `!read_ok` | Read failed | The file is empty or unreadable. | `ret = 0` | `m_alloc` | `ls_LoadSavegameHeader:18` |
| 1 | Version | step |  | Basic fields | The format version is known. |  | `m_alloc` | `ls_LoadSavegameHeader:21` |
| 2 | Basic fields | step | `!read_ok` | Read failed | The file ends inside the basic fields. | `ret = 0` |  | `ls_LoadSavegameHeader:22` |
| 3 | Basic fields | step | `version >= 0x10028` | Session fields | The file is new enough to hold session fields and a preview. |  |  | `ls_LoadSavegameHeader:39` |
| 4 | Basic fields | step |  | Tail fields | A very old file has neither session fields nor a preview. |  | `m_FreeTracked` | `ls_LoadSavegameHeader:107` |
| 5 | Session fields | step | `!read_ok` | Read failed | The file ends inside the session fields. | `ret = 0` |  | `ls_LoadSavegameHeader:40` |
| 6 | Session fields | step |  | Preview picture | The session fields are read. |  |  | `ls_LoadSavegameHeader:94` |
| 7 | Preview picture | step | `!read_ok` | Read failed | The file ends inside the preview picture. | `ret = 0` |  | `ls_LoadSavegameHeader:94` |
| 8 | Preview picture | step |  | Tail fields | The preview is stored in ls_SavePreviewPixels (client only). |  | `d2_PackColorForPixelFormat` `m_FreeTracked` | `ls_LoadSavegameHeader:107` |
| 9 | Tail fields | step | `version < 0x10025` | Version too old | The game no longer reads this format. | `ret = 0` |  | `ls_LoadSavegameHeader:110` |
| 10 | Tail fields | step | `!read_ok` | Read failed | The file ends inside the tail fields. | `ret = 0` |  | `ls_LoadSavegameHeader:114` |
| 11 | Tail fields | step |  | Header read | Everything about the savegame is known: version, title, options and preview picture. | `ret = 1` |  | `ls_LoadSavegameHeader:130` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | Next field group | The next group of ls_ReadVfsDataChecked calls runs. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `read_ok` | input | bool | 1 |  | The reads of the current step all returned data. |
| `version` | input | int | 65626 | 65536..65632 | First dword of the file. |
| `ret` | output | int | 0 | 0 = failed, 1 = header read | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ls_LoadSavegameHeader` | C source | RELOC | SERVER `0x10012470` | [`loadsave.c`](../../../../src/Develop/DieGildeAddOn/loadsave/loadsave.c) |
| `ls_LoadSavegameHeader` | C source | RELOC | GOLDTL `0x00521eb0` | [`loadsave.c`](../../../../src/Develop/DieGildeAddOn/loadsave/loadsave.c) |

## Notes

- Field meanings named here come from users of the header: ls_LoadNetworkSaveHeader reads +0x31 as player count, +0x40 and +0x50 as first and last name, +0x60, +0x63, +0x64 and +0x6c as session settings. The flag byte at +4 is tested with 2 and 4 by srv_RecvGame, ls_WaitAndLoadNetSave and ServerMainThread. Other fields are not named.
- Every early return 0 before ls_LoadSavegameHeader:107 leaves the 0xe100 byte scratch buffer allocated.
- The server build allocates with the tag "ls:tmp" and has no pixel conversion (ls_LoadSavegameHeader:3). SERVERDE 0x100111a0, GOLD 0x0051cf10 and GOLDDETL 0x0050b180 build the same function.
