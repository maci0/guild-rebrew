# ls_LoadNetworkSaveHeader: host picks a saved network game

Generated from [`data/loadsave/ls-load-network-save-header.json`](../../data/loadsave/ls-load-network-save-header.json). Do not edit.

[Atlas](../../README.md) / [loadsave](README.md) / [All systems of the game](../app/game-systems.md) / [Saving and loading overview](loadsave-overview.md)

Runs the load network game dialog and, for the chosen save, reads its header to set up the session the host is about to publish: player count, names, save name and session settings.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ls-load-network-save-header)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 6 | 7 | `result of d2_RunLoadNetworkGameDialog; nt_PublishedSessionSlot` |

Reviewed: a second reader compared every transition with the code.

![ls_LoadNetworkSaveHeader: host picks a saved network game](../../svg/loadsave/ls-load-network-save-header.svg)

```mermaid
stateDiagram-v2
    state "Menu" as s0
    state "Load dialog" as s1
    state "Open save" as s2
    state "Old or new header" as s3
    state "Session prepared" as s4
    state "Nothing chosen" as s5
    [*] --> s0
    s0 --> s1: call
    s1 --> s5: [!picked]
    s1 --> s2
    s2 --> s5: [!open_ok]
    s2 --> s3
    s3 --> s4: [version ≥ 0x10054]
    s3 --> s4
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Menu |  | initial | The player has not chosen a save. |  |
| Load dialog |  | choice | The player picks a saved network game from the list or cancels. |  |
| Open save |  | choice | The client part of the save is opened to read its header. |  |
| Old or new header |  | choice | Headers from version 0x10054 on also hold the player's family name, faith and coat of arms. |  |
| Session prepared |  | final | The host name is 127.0.0.1, gm_ClientModeFlags has bits 0x50 set and the session record (type 4, size 0x6a) holds the saved player count, player name, save name and the eight dwords from header offset 0x78. |  |
| Nothing chosen |  | final | The dialog was cancelled or the file is missing. The menu stays as it was. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Menu | call |  | Load dialog | The host wants to continue a saved network game and sees the list of saves. |  | `d2_RunLoadNetworkGameDialog` | `ls_LoadNetworkSaveHeader.c:54` |
| 1 | Load dialog | automatic | `!picked` | Nothing chosen | The player closed the list without choosing a save. | `ret = 0` |  | `ls_LoadNetworkSaveHeader.c:105` |
| 2 | Load dialog | automatic |  | Open save | The player chose a save, whose header is read next. |  | `vfs_Tfopen` | `ls_LoadNetworkSaveHeader.c:55` |
| 3 | Open save | automatic | `!open_ok` | Nothing chosen | The chosen file cannot be opened. | `ret = 0` |  | `ls_LoadNetworkSaveHeader.c:105` |
| 4 | Open save | automatic |  | Old or new header | The header is read and the session record is filled from it. | `slot_state = 0x7f` | `ls_LoadSavegameHeader` | `ls_LoadNetworkSaveHeader.c:58` |
| 5 | Old or new header | automatic | `version >= 0x10054` | Session prepared | A current save also restores the player's family name, faith (+0x63) and coat of arms (+0x64). | `ret = 1` | `CloseVfsStream` | `ls_LoadNetworkSaveHeader.c:91` |
| 6 | Old or new header | automatic |  | Session prepared | An older save restores the first name, profession (+0x60) and gender (+0x6c) only. The family name, faith and coat of arms stay 0: the memset of 0x30 bytes at lb_SavedPlayerFirstName (GOLDTL 0x9bada0) also clears lb_SavedPlayerLastName and the four lb_NetSession* dwords at 0x9badb0 to 0x9badcf. | `ret = 1` | `CloseVfsStream` | `ls_LoadNetworkSaveHeader.c:101` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | ls_LoadNetworkSaveHeader() | The host chooses to continue a saved network game in the menu. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `picked` | input | bool | 1 |  | d2_RunLoadNetworkGameDialog returned non zero. |
| `open_ok` | input | bool | 1 |  | Gamedata/network/<name>.SAV could be opened. |
| `version` | input | int | 65626 | 65536..65632 | First dword of the header. |
| `slot_state` | output | int | 0 | 127 = 0x7f: long session record | nt_PublishedSessionSlot.slot_state. |
| `ret` | output | int | 0 | 0 = nothing chosen, 1 = session prepared | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ls_LoadNetworkSaveHeader` | C source | RELOC | GOLDTL `0x00539600` | [`ls_LoadNetworkSaveHeader.c`](../../../../src/Develop/DieGildeAddOn/loadsave/ls_LoadNetworkSaveHeader.c) |

## Notes

- The result of ls_LoadSavegameHeader is not checked.
- lb_NetSessionFlags, lb_NetSessionDifficulty, lb_NetSessionMapOrSpeed and lb_NetSessionStartYear (GOLDTL 0x9badc0, 0x9badc4, 0x9badc8, 0x9badcc) are not session settings. Their only reader, d2_RunNetLobbySetup (0x005928b8 to 0x005928e6, d2_RunNetLobbySetup.c:195-202), copies them into the local player's lobby entry when the published slot state is 0x7f, in place of the values it reads from the [Network] section of the ini file: header +0x60 to Beruf (profession, entry +0xb), +0x6c to Geschlecht (gender, +0x10), +0x63 to Glauben (faith, +0x11) and +0x64 minus 0x59a to Wappen (coat of arms, +0xc), together with the saved first and family names. A loaded network game thus re-creates the saved player character in the lobby. The names are inherited and misleading.
- GOLD 0x00532ae0 and GOLDDETL 0x00520e00 build the same body, status RELOC.
