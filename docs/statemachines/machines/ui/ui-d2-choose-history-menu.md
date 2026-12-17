# Mission start menu

Generated from [`data/ui/ui-d2-choose-history-menu.json`](../../data/ui/ui-d2-choose-history-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

GoldTL only variant of the history wizard. The radio list selects a mission slot directly, then the player data wizard and the character creation dialogs run. Ends with a fade and a start script when accepted.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-choose-history-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 8 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![Mission start menu](../../svg/ui/ui-d2-choose-history-menu.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Mission list" as s1
    state "Player data wizard" as s2
    state "Creation mode dialog" as s3
    state "Parent profession selection" as s4
    state "Profession dialog" as s5
    state "Returned 1" as s6
    state "Returned 0" as s7
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-accept
    s1 --> s7: click-cancel
    s1 --> s7: key-esc
    s1 --> s7: right-click
    s2 --> s1: player-back
    s2 --> s3: player-ok
    s3 --> s4: intro-parents
    s3 --> s5: intro-profession
    s3 --> s2: intro-back
    s4 --> s6: parents-done
    s5 --> s6: profession-ok
    s5 --> s2: profession-back
    s6 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Mission list |  | normal | Form Menu\CHOOSEHISTORY, text 0x1ac5 with 0x1ac7 to 0x1aca. With more than one player an extra item 0x1acb is added. |  |
| Player data wizard |  | normal | The player enters name, gender, faith and coat of arms. | [New game: player data wizard](ui-d2-choose-player-dialog.md) |
| Creation mode dialog |  | normal | The player chooses between guided creation with parents and a direct profession choice. |  |
| Parent profession selection |  | normal | The player picks the parents' profession. |  |
| Profession dialog |  | normal | The player picks a profession directly. |  |
| Returned 1 |  | final | Black screen fade and the event script at 0x6a4060 play before returning. |  |
| Returned 0 |  | final | Script Startmenu/A_Stadtwahl.esc plays before returning. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Mission list | The game calls the function, which starts this dialog. | `ret = 0` | `d2_LoadForm` `d2_CreateRadioGroup` `d2_SelectRadioGroup` `d2_AddToRadioGroup` | `d2_RunChooseHistoryMenu.c:66` |
| 1 | Mission list | click-accept |  | Player data wizard | Script Startmenu/B_Persoenliches.esc plays with loop flags 0x12d6. | `mission_index = option == 0 ? 0xff : (option == 4 ? 5 : option)` | `d2_SelectRadioGroup` `d2_SetFormVisibility` `cut_PlayEventScript` `cut_WaitForScript` `d2_RunChoosePlayerDialog` | `d2_RunChooseHistoryMenu.c:104` |
| 2 | Mission list | click-cancel |  | Returned 0 | The player presses the cancel button. |  |  | `d2_RunChooseHistoryMenu.c:100` |
| 3 | Mission list | key-esc |  | Returned 0 | The player presses Esc to leave the dialog. |  |  | `d2_RunChooseHistoryMenu.c:100` |
| 4 | Mission list | right-click |  | Returned 0 | The player right clicks, which dismisses the dialog. |  |  | `d2_RunChooseHistoryMenu.c:100` |
| 5 | Player data wizard | player-back |  | Mission list | The player backed out of the player data; the list returns. |  | `cut_PlayEventScript` `cut_WaitForScript` `d2_SetFormVisibility` | `d2_RunChooseHistoryMenu.c:134` |
| 6 | Player data wizard | player-ok |  | Creation mode dialog | The player data is complete. |  | `d2_RunChooseCharacterIntroDialog` | `d2_RunChooseHistoryMenu.c:140` |
| 7 | Creation mode dialog | intro-parents |  | Parent profession selection | The player wants to choose parents. |  | `d2_OpenMessageBox` `d2_RunParentProfessionSelection` | `d2_RunChooseHistoryMenu.c:141` |
| 8 | Creation mode dialog | intro-profession |  | Profession dialog | The player wants to pick a profession directly. |  | `d2_ShowChooseProfessionDialog` | `d2_RunChooseHistoryMenu.c:149` |
| 9 | Creation mode dialog | intro-back |  | Player data wizard | The player backed out of the creation mode, so the player data wizard opens again. retry_selection makes the next frame run the accept path again. |  | `cut_PlayEventScript` `d2_RunChoosePlayerDialog` | `d2_RunChooseHistoryMenu.c:161` |
| 10 | Parent profession selection | parents-done |  | Returned 1 | Both results end here: a failed selection only sets retry_selection and leaves accepted_selection nonzero. | `mode_flag8 = players >= 1`<br>`ret = 1` |  | `d2_RunChooseHistoryMenu.c:167` |
| 11 | Profession dialog | profession-ok |  | Returned 1 | A profession was picked; the setup is complete. | `mode_flag8 = players >= 1`<br>`ret = 1` | `gm_GetStatRecord` `gm_FindHeadIconIndex` | `d2_RunChooseHistoryMenu.c:150` |
| 12 | Profession dialog | profession-back |  | Player data wizard | The player backed out of the profession choice. |  | `d3_SelectSceneContext` `cut_PlayEventScript` `d2_RunChoosePlayerDialog` | `d2_RunChooseHistoryMenu.c:156` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunChooseHistoryMenu() | The game calls this function. |
| `click-accept` | Accept (action 2) | The player presses the accept button. d2_DialogButtonAction is 2 (0 in the GOLD build). |
| `click-cancel` | Cancel (action 1) | The player presses the cancel button. d2_DialogButtonAction is 1. |
| `key-esc` | Esc (scancode 1) | The player presses Esc. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `player-ok` | d2_RunChoosePlayerDialog returns nonzero | The nested dialog ends with this result and control comes back to this dialog. |
| `player-back` | d2_RunChoosePlayerDialog returns 0 | The nested dialog ends with this result and control comes back to this dialog. |
| `intro-parents` | d2_RunChooseCharacterIntroDialog returns 1 | The nested dialog ends with this result and control comes back to this dialog. |
| `intro-profession` | d2_RunChooseCharacterIntroDialog returns 0 | The nested dialog ends with this result and control comes back to this dialog. |
| `intro-back` | d2_RunChooseCharacterIntroDialog returns -1 | The nested dialog ends with this result and control comes back to this dialog. |
| `parents-done` | d2_RunParentProfessionSelection returns | The nested dialog ends with this result and control comes back to this dialog. |
| `profession-ok` | d2_ShowChooseProfessionDialog returns nonzero | The nested dialog ends with this result and control comes back to this dialog. |
| `profession-back` | d2_ShowChooseProfessionDialog returns 0 | The nested dialog ends with this result and control comes back to this dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `option` | input | int | 0 | 0..4 | Radio item under d2_CurrentElementId: 0 default, 1 to 3 missions, 4 the multiplayer item. |
| `players` | input | int | 1 | 0..8 | gm_PlayerCount. |
| `mission_index` | output | int | -1 |  | gm_SelectedMissionIndex, also kept in the global at 0x776700. |
| `mode_flag8` | output | bool | 0 |  | Mask 8 of gm_ClientModeFlags, set on acceptance when gm_PlayerCount is at least 1. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunChooseHistoryMenu` | C source | RELOC | GOLDTL `0x0053e020` | [`d2_RunChooseHistoryMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunChooseHistoryMenu.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Only GoldTL has this function (0x0053e020).
- The unsigned byte 0xff stored for the default item reads back as -1 through the signed gm_SelectedMissionIndex (line 121).
- Quirk kept from the code: when d2_RunParentProfessionSelection fails, accepted_selection stays nonzero and the menu still closes as accepted (lines 144 to 173).
- Loop flags 0xc6.
