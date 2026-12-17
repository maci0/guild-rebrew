# LAN server browser (multiplayer join)

Generated from [`data/ui/ui-d2-server-browser.json`](../../data/ui/ui-d2-server-browser.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md)

Multiplayer screen that lists games announced on the local network. The list is refreshed at entry, every 1500 game ticks and on demand. Join stores the chosen host in the ini file and returns 1; the third button asks for a host address by hand.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-server-browser)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![LAN server browser (multiplayer join)](../../svg/ui/ui-d2-server-browser.svg)

```mermaid
stateDiagram-v2
    state "Server list shown" as s0
    state "Scanning the network" as s1
    state "In d2_PromptNetworkHost (browser hidden)" as s2
    state "Browser closed" as s3
    [*] --> s0
    s0 --> s1: frame [refresh]
    s0 --> s1: ticks1500
    s1 --> s0: frame
    s0 --> s0: btn-refresh
    s0 --> s3: btn-join [selected]
    s0 --> s2: btn-host
    s2 --> s3: returned [hostEntered]
    s2 --> s0: returned [!hostEntered]
    s0 --> s3: rmb
    s0 --> s3: esc
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Server list shown |  | initial | Form Menu\SEARCH_NETWORK with title text 0x1ca5. Each listed server shows its town coat of arms, name and player numbers (text 0x1cbc). Loop flags 0x24087. |  |
| Scanning the network |  | normal | A message box (text g_14ac5e4) is shown while nt_ListenForServerAnnouncements listens on port 0x3039 for up to 3000 ms and collects at most 8 announcements. |  |
| In d2_PromptNetworkHost (browser hidden) |  | normal | The player types the address of a host that did not show up in the list. |  |
| Browser closed |  | final | The radio group and the form are released; the caller continues with the join when the result is 1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Server list shown | frame | `refresh` | Scanning the network | A scan is due, at entry or after a refresh request, so the game listens for server announcements. |  | `d2_OpenMessageBox` `nt_ListenForServerAnnouncements` | `0x00539a47` |
| 1 | Server list shown | ticks1500 |  | Scanning the network | The list is older than 1500 game ticks and is refreshed automatically. |  | `d2_OpenMessageBox` `nt_ListenForServerAnnouncements` | `0x00539a47` |
| 2 | Scanning the network | frame |  | Server list shown | The list is rebuilt from the announcements. Open lobbies (announcement state 0x3f) are listed only for a new game and are greyed out when full. Running saved games (state 0x7f) are listed only in load mode and only if the local copy Gamedata\network\<name>.SAV exists and its player ids match the announcement. | `refresh = 0`<br>`scans++` | `d2_DestroyForm` `d2_ClearWindowChildren` `d2_ClearRadioGroup` `d2_CreateRadioGroup` `vfs_Tfopen` `ls_LoadSavegameHeader` `CloseVfsStream` `d2_FindResourceByName` `d2_AddElementToWindow` `d2_SetElementEnabled` `d2_AddToRadioGroup` `d2_CreateChildWindow` `d2_SetElementFont` `io_AppendText` | `0x00539a84` |
| 3 | Server list shown | btn-refresh |  | Server list shown | The player asks for a fresh scan, which runs on the next frame. | `refresh = 1` |  | `0x00539f96` |
| 4 | Server list shown | btn-join | `selected` | Browser closed | The player joins the selected server. Its address is written to the ini file as [Network] Host and copied for the connect step. In load mode with a saved game the save name is remembered, game flag 0x40 is set and town and player data are taken from the local savegame header. | `result = 1` | `WritePrivateProfileStringA` `vfs_Tfopen` `ls_LoadSavegameHeader` `CloseVfsStream` `d2_ClearRadioGroup` `d2_DestroyForm` | `0x00539e0e` |
| 5 | Server list shown | btn-host |  | In d2_PromptNetworkHost (browser hidden) | The player chooses to enter a host address by hand. |  | `d2_SetFormVisibility` `d2_PromptNetworkHost` | `0x00539fad` |
| 6 | In d2_PromptNetworkHost (browser hidden) | returned | `hostEntered` | Browser closed | An address was entered, so the browser closes and reports a chosen host. | `result = 1` | `d2_SetFormVisibility` `d2_ClearRadioGroup` `d2_DestroyForm` | `0x00539fb6` |
| 7 | In d2_PromptNetworkHost (browser hidden) | returned | `!hostEntered` | Server list shown | The prompt was cancelled and the server list is shown again. |  | `d2_SetFormVisibility` | `0x00539fc2` |
| 8 | Server list shown | rmb |  | Browser closed | The player right clicks to leave the multiplayer search without joining. |  | `d2_ClearRadioGroup` `d2_DestroyForm` | `0x00539d8b` |
| 9 | Server list shown | esc |  | Browser closed | The player presses Escape to leave the multiplayer search without joining. |  | `d2_ClearRadioGroup` `d2_DestroyForm` | `0x00539d8b` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | Frame | One pass of the browser frame loop. |
| `ticks1500` | Auto refresh due | More than 0x5dc game ticks have passed since the last scan. |
| `btn-join` | First button: join | The player presses the join button; it is enabled only while a server row is selected. |
| `btn-refresh` | Second button: refresh | The player asks for a new scan. |
| `btn-host` | Third button: enter host | The player wants to type a host address. |
| `returned` | Host prompt returns | The host address prompt has closed. |
| `rmb` | Right mouse button released | The player releases the right mouse button, the usual way to back out of a dialog. |
| `esc` | Escape key | io_LastKeyScancode == 1. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `loadMode` | input | bool | 0 |  | Argument: 1 when the player wants to continue a saved multiplayer game, 0 for a new game. |
| `selected` | input | bool | 0 |  | A server row is selected in the radio group. |
| `hostEntered` | input | bool | 1 |  | d2_PromptNetworkHost returned nonzero. |
| `refresh` | internal | bool | 1 |  | A list refresh is due. |
| `result` | output | int | 0 |  | Return value: 1 when a host was chosen. |
| `scans` | output | int | 0 |  | Number of network scans done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowServerBrowser` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00539930` | [`d2_ShowServerBrowser.c`](../../../../src/Develop/Units/d2.v1/d2_ShowServerBrowser.c) |

## Notes

- Transitions were read from the GOLDTL native code (function status SIZE_MISMATCH); the C body in the repository agrees with the native control flow where it was compared.
- Announcement states 0x3f and 0x7f are written by nt_ListenForServerAnnouncements (0x00402370, RELOC): packet type word 1 stores 0x2a bytes and marks the host 0x3f, type 4 stores 0x6a bytes and marks it 0x7f. The host builds type 1 for a new game in d2_StartLocalSessionSetup (0x00539490, RELOC) and type 4 for a loaded network save in ls_LoadNetworkSaveHeader (0x00539600, RELOC, copies the player ids from save header +0x78); the server thread broadcasts that record on port 0x3039 (server.c:343). So 0x3f is an open new game lobby and 0x7f a lobby for a saved game.
- The coat of arms resource is _STADTWAPPEN_<TOWN> with _STADTWAPPEN_BERLIN as fallback.
- GOLD (0x00532e10) is 1739 bytes, GOLDTL and GOLDDETL 1771; the difference was not analysed.
- The main menu and the multiplayer menu that call this browser are not covered by this machine.
