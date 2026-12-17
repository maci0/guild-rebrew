# New game: choose city

Generated from [`data/ui/ui-d2-choose-city-dialog.json`](../../data/ui/ui-d2-choose-city-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

First step of the new game setup. Lists the city map files, spawns a marker per city on the 3D map and lets the player pick one. Accepting leads to the difficulty menu and the history wizard, or returns at once in a network game.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-choose-city-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 10 | 16 |  |

Reviewed: a second reader compared every transition with the code.

![New game: choose city](../../svg/ui/ui-d2-choose-city-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Map headers readable?" as s1
    state "Returned 0 early" as s2
    state "City map" as s3
    state "Opponent bonus dialog" as s4
    state "Network game?" as s5
    state "Difficulty menu" as s6
    state "History wizard" as s7
    state "Returned 1" as s8
    state "Returned 0" as s9
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: [!maps_ok]
    s1 --> s3
    s3 --> s3: click-city
    s3 --> s4: click-opponents
    s4 --> s3: opponents-closed
    s3 --> s5: click-ok
    s3 --> s5: key-enter
    s5 --> s8: [network]
    s5 --> s6
    s6 --> s7: intro-ok
    s6 --> s3: intro-back
    s7 --> s8: history-ok
    s7 --> s3: history-back
    s3 --> s9: right-click
    s3 --> s9: key-esc
    s2 --> [*]
    s8 --> [*]
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Map headers readable? |  | choice | The city map files are being read. |  |
| Returned 0 early |  | final | Returns from inside the load loop. Markers created so far are not destroyed. |  |
| City map |  | normal | Hover picks a scene object each frame. Selecting another city moves the tower marker, shows its description text and stores the name in d2_SelectedPlayerName. |  |
| Opponent bonus dialog |  | normal | Both city forms are hidden meanwhile. The argument is the free slot count of the selected map. | [New game: opponent starting bonus](ui-d2-choose-opponents-dialog.md) |
| Network game? |  | choice | Both city forms are hidden. |  |
| Difficulty menu |  | normal | The player picks the difficulty level. | [New game: difficulty menu](ui-d2-choose-intro-menu.md) |
| History wizard |  | normal | The player goes through the speed, mission and character steps. | [New game: history wizard](ui-d2-choose-history-dialog.md) |
| Returned 1 |  | final | The new game setup is complete. |  |
| Returned 0 |  | final | The player left the city choice; no game starts. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Map headers readable? | The new game setup starts with the map of cities. | `ret = 0` | `d3_ClearSceneObjectCache` `d2_ClearStatusTextSlots` `vfs_ListFilesByExtension` `ls_LoadSavegameHeader` `d3_SpawnCityMapMarker` `RegisterStatusText` | `0x0053ed60` |
| 1 | Map headers readable? | automatic | `!maps_ok` | Returned 0 early | A city map file could not be opened or its header could not be read, so the player gets no city choice (C lines 172 to 179). |  |  | `0x0053ed60` |
| 2 | Map headers readable? | automatic |  | City map | The fifth listed city is preselected and the tower model is placed on it. The script Startmenu/A_Stadtwahl.esc plays with loop flags 0x12d6. Two forms are loaded: header and info. |  | `d3_CreateSceneModelObject` `d3_ApplyObjectAnimation` `cut_PlayEventScript` `cut_WaitForScript` `d2_LoadForm` `d2_CreateButtonRow` | `0x0053ed60` |
| 3 | City map | click-city |  | City map | The player picks another city on the map. |  | `d3_AnimateObjectTransform` `txt_FindEntryIndex` `d3_SetObjectVisible` | `0x0053f1a8` |
| 4 | City map | click-opponents |  | Opponent bonus dialog | The player opens the opponent strength settings. |  | `d2_SetFormVisibility` `d2_RunChooseOpponentsDialog` | `0x0053f337` |
| 5 | Opponent bonus dialog | opponents-closed |  | City map | The opponent settings are closed and the map returns. |  | `d2_SetFormVisibility` | `0x0053f33e` |
| 6 | City map | click-ok |  | Network game? | The player confirms the selected city. |  | `d2_SetFormVisibility` | `0x0053f357` |
| 7 | City map | key-enter |  | Network game? | The player confirms the selected city with Enter. |  | `d2_SetFormVisibility` | `0x0053f364` |
| 8 | Network game? | automatic | `network` | Returned 1 | In a network game the city choice is all this dialog decides. | `ret = 1` |  | `0x0053f38b` |
| 9 | Network game? | automatic |  | Difficulty menu | In a single player game the difficulty menu follows. |  | `d2_RunChooseIntroMenu` | `0x0053f397` |
| 10 | Difficulty menu | intro-ok |  | History wizard | A difficulty was chosen, so the history wizard follows. |  | `d2_RunChooseHistoryDialog` | `0x0053f3a0` |
| 11 | Difficulty menu | intro-back |  | City map | The player backed out of the difficulty menu. |  | `d2_SetFormVisibility` | `0x0053f39e` |
| 12 | History wizard | history-ok |  | Returned 1 | All setup steps were completed. | `ret = 1` |  | `0x0053f3ab` |
| 13 | History wizard | history-back |  | City map | The player backed out of the history wizard. |  | `d2_SetFormVisibility` | `0x0053f3a7` |
| 14 | City map | right-click |  | Returned 0 | The player right clicks, which dismisses the dialog. |  |  | `0x0053f3e8` |
| 15 | City map | key-esc |  | Returned 0 | The player presses Esc to leave the dialog. |  |  | `0x0053f3e8` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunChooseCityDialog(unused, network) | The game calls this function. |
| `click-city` | Left click on a city marker (object name starts with the stadt prefix) | The player clicks this control of the dialog. |
| `click-ok` | First row button (text g_14b5e50) | The player presses the OK entry. |
| `click-opponents` | Second row button (text g_14b5e54) | The player clicks this control of the dialog. |
| `key-enter` | Enter (scancode 0x1c) | The player presses Enter. |
| `key-esc` | Esc (scancode 1) | The player presses Esc. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `opponents-closed` | d2_RunChooseOpponentsDialog returns | The nested dialog ends with this result and control comes back to this dialog. |
| `intro-ok` | d2_RunChooseIntroMenu returns nonzero | The nested dialog ends with this result and control comes back to this dialog. |
| `intro-back` | d2_RunChooseIntroMenu returns 0 | The nested dialog ends with this result and control comes back to this dialog. |
| `history-ok` | d2_RunChooseHistoryDialog returns nonzero | The nested dialog ends with this result and control comes back to this dialog. |
| `history-back` | d2_RunChooseHistoryDialog returns 0 | The nested dialog ends with this result and control comes back to this dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `network` | input | bool | 0 |  | Second argument. Lists NET maps instead of CTY maps and skips the single player wizard. |
| `maps_ok` | input | bool | 1 |  | Every listed map file opened and ls_LoadSavegameHeader succeeded. |
| `ret` | output | int | 0 |  | Return value: 1 when the setup was completed. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunChooseCityDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x0053ed60` | [`d2_RunChooseCityDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunChooseCityDialog.c) |

## Sub-machines

- [New game: difficulty menu](ui-d2-choose-intro-menu.md): Radio list with five difficulty levels. Accept stores the selected level in gm_DifficultyLevel and returns 1; cancel, Esc and right click return 0.
- [New game: history wizard](ui-d2-choose-history-dialog.md): Speed selection dialog that also drives the rest of the single player setup: mission choice, player data, character creation mode, then parents or profession. Each nested dialog can send the wizard back.
- [New game: opponent starting bonus](ui-d2-choose-opponents-dialog.md): Shows one five step gauge per opponent slot, preset from cm_StartingBonusChoices. Any close writes the gauge values back.

## Notes

- The C body has status NEAR_MATCHING (GOLD: SIZE_MISMATCH). The transitions were read from GoldTL 0x0053ed60 and agree with the C body unless a note says otherwise.
- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The load part before 0x0053f1a0 was checked against the C body only by its call order; its src refs use the function address.
- After the opponents dialog returns, the code tests the button action and current element again (0x0053f34a), so a click that ended that dialog can count as the first row button. The model returns to browsing.
- Loop flags 0x10d6. On exit both forms, the tower object and all city markers are destroyed.
- GOLD uses accept action 0 and absolute addresses for the strings (C lines 61 to 96).
