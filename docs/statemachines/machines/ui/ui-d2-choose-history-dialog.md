# New game: history wizard

Generated from [`data/ui/ui-d2-choose-history-dialog.json`](../../data/ui/ui-d2-choose-history-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [New game: choose city](ui-d2-choose-city-dialog.md)

Speed selection dialog that also drives the rest of the single player setup: mission choice, player data, character creation mode, then parents or profession. Each nested dialog can send the wizard back.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-choose-history-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 11 | 19 | `locals v2, retry and again` |

Reviewed: a second reader compared every transition with the code.

![New game: history wizard](../../svg/ui/ui-d2-choose-history-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Speed options" as s1
    state "Mission dialog" as s2
    state "Player data wizard" as s3
    state "Creation mode dialog" as s4
    state "Parent profession selection" as s5
    state "Profession dialog" as s6
    state "Speed options, resume pending" as s7
    state "Return value?" as s8
    state "Returned nonzero" as s9
    state "Returned 0" as s10
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: accept
    s1 --> s8: click-cancel
    s1 --> s8: key-esc
    s1 --> s8: right-click
    s2 --> s3: mission-set
    s2 --> s1: mission-back
    s3 --> s4: player-ok
    s3 --> s2: player-back
    s4 --> s5: intro-parents
    s4 --> s6: intro-profession
    s4 --> s7: intro-back
    s5 --> s9: parents-ok
    s5 --> s7: parents-back
    s6 --> s9: profession-ok
    s6 --> s2: profession-back
    s7 --> s3: frame
    s8 --> s9: [again]
    s8 --> s10
    s9 --> [*]
    s10 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Speed options |  | normal | Form Menu\CHOOSEHISTORY, text 0x1ac0. The radio group is preset from d2_HistorySpeedMode. |  |
| Mission dialog |  | normal | The speed form is hidden. The result is kept in v13. | [New game: mission list](ui-d2-choose-mission-dialog.md) |
| Player data wizard |  | normal | The player enters name, gender, faith and coat of arms. | [New game: player data wizard](ui-d2-choose-player-dialog.md) |
| Creation mode dialog |  | normal | The player chooses between guided creation with parents and a direct profession choice. | [Character creation mode dialog](ui-d2-choose-character-intro-dialog.md) |
| Parent profession selection |  | normal | d2_SuppressOverlay is set and a message box with the parent text is opened first. |  |
| Profession dialog |  | normal | The player picks a profession directly. |  |
| Speed options, resume pending |  | normal | Local v2 is 1. The speed form is shown for one frame, then the loop goes straight back to the player wizard without waiting for input and without a script. An Esc or right click in that frame only sets the close request before the wizard opens. |  |
| Return value? |  | choice | d2_ClearRadioGroup and d2_DestroyForm. |  |
| Returned nonzero |  | final | The character is defined and the game can start. |  |
| Returned 0 |  | final | The player backed out to the city map. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Speed options | The wizard starts with the game speed question. | `again = 0`<br>`ret = 0` | `d2_LoadForm` `main_GetLanguage` `d2_CreateRadioGroup` `d2_SelectRadioGroup` | `0x0053dc20` |
| 1 | Speed options | accept |  | Mission dialog | The player confirms a game speed and moves on to the mission choice. | `scroll_mode = option == 0 ? 1 : (option == 1 ? 2 : 0)` | `hst_SetHistoryScrollModeFlag` `d2_SelectRadioGroup` `d2_SetFormVisibility` `d2_RunChooseMissionDialog` | `0x0053de0b` |
| 2 | Speed options | click-cancel |  | Return value? | The player presses the cancel button. |  |  | `0x0053ddd1` |
| 3 | Speed options | key-esc |  | Return value? | The player presses Esc to leave the dialog. |  |  | `0x0053dd9f` |
| 4 | Speed options | right-click |  | Return value? | The player right clicks, which dismisses the dialog. |  |  | `0x0053dd9f` |
| 5 | Mission dialog | mission-set |  | Player data wizard | The mission value goes to g_7e242c. Script Startmenu/B_Persoenliches.esc plays with loop flags 0x12d6. |  | `cut_PlayEventScript` `cut_WaitForScript` `d2_RunChoosePlayerDialog` | `0x0053de80` |
| 6 | Mission dialog | mission-back |  | Speed options | The player backed out of the mission list. |  | `d2_SetFormVisibility` | `0x0053de7a` |
| 7 | Player data wizard | player-ok |  | Creation mode dialog | The player data is complete. | `again = 1` | `d2_RunChooseCharacterIntroDialog` | `0x0053def0` |
| 8 | Player data wizard | player-back |  | Mission dialog | Script Startmenu/A_Stadtwahl.esc plays and retry is set, so the next frame runs the accept path again without input. | `again = 0` | `cut_PlayEventScript` `cut_WaitForScript` `hst_SetHistoryScrollModeFlag` `d2_RunChooseMissionDialog` | `0x0053dec7` |
| 9 | Creation mode dialog | intro-parents |  | Parent profession selection | The player wants to choose parents. |  | `d2_OpenMessageBox` `d2_RunParentProfessionSelection` | `0x0053defd` |
| 10 | Creation mode dialog | intro-profession |  | Profession dialog | The player wants to pick a profession directly. |  | `d2_ShowChooseProfessionDialog` | `0x0053df33` |
| 11 | Creation mode dialog | intro-back |  | Speed options, resume pending | The player steps back from the creation mode question. | `again = 0` |  | `0x0053dfac` |
| 12 | Parent profession selection | parents-ok |  | Returned nonzero | Parents and profession are chosen; the setup is complete. | `ret = 1` |  | `0x0053df85` |
| 13 | Parent profession selection | parents-back |  | Speed options, resume pending | again keeps the nonzero player result. |  | `d3_SelectSceneContext` | `0x0053df25` |
| 14 | Profession dialog | profession-ok |  | Returned nonzero | The player chose a profession and the new character is complete. The profession stat record is copied to the menu player setup and the head icon is set to patrizier_MANN2 + 0x639. | `ret = 1` | `gm_GetStatRecord` `gm_FindHeadIconIndex` | `0x0053df4a` |
| 15 | Profession dialog | profession-back |  | Mission dialog | The player backed out of the profession choice, so the wizard starts over at the mission choice. Sets retry like player-back. | `again = 0` | `d3_SelectSceneContext` `hst_SetHistoryScrollModeFlag` `d2_RunChooseMissionDialog` | `0x0053df96` |
| 16 | Speed options, resume pending | frame |  | Player data wizard | In the next frame the wizard reopens the player data dialog on its own, whatever the player did; the mission value is kept and no script plays. again then takes the new player result. |  | `d2_SetFormVisibility` `d2_RunChoosePlayerDialog` | `0x0053ddbc` |
| 17 | Return value? | automatic | `again` | Returned nonzero | A complete player record exists, so the wizard reports success. | `ret = 1` |  | `0x0053dfea` |
| 18 | Return value? | automatic |  | Returned 0 | Nothing was completed, so the wizard reports a cancel. | `ret = 0` |  | `0x0053e004` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunChooseHistoryDialog() | The game calls this function. |
| `accept` | Accept (action 2) or Enter (0x1c) | d2_DialogButtonAction is -1 when idle, 2 for the accept button (0 in the GOLD build) and 1 for the cancel button. |
| `click-cancel` | Cancel (action 1) | The player presses the cancel button. d2_DialogButtonAction is 1. |
| `key-esc` | Esc (scancode 1) | The player presses Esc. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `frame` | Next frame | One more pass of the frame loop without player input. |
| `mission-set` | d2_RunChooseMissionDialog returns a value other than 0xff | The nested dialog ends with this result and control comes back to this dialog. |
| `mission-back` | d2_RunChooseMissionDialog returns 0xff | The nested dialog ends with this result and control comes back to this dialog. |
| `player-ok` | d2_RunChoosePlayerDialog returns nonzero | The nested dialog ends with this result and control comes back to this dialog. |
| `player-back` | d2_RunChoosePlayerDialog returns 0 | The nested dialog ends with this result and control comes back to this dialog. |
| `intro-parents` | d2_RunChooseCharacterIntroDialog returns 1 | The nested dialog ends with this result and control comes back to this dialog. |
| `intro-profession` | d2_RunChooseCharacterIntroDialog returns 0 | The nested dialog ends with this result and control comes back to this dialog. |
| `intro-back` | d2_RunChooseCharacterIntroDialog returns -1 | The nested dialog ends with this result and control comes back to this dialog. |
| `parents-ok` | d2_RunParentProfessionSelection returns nonzero | The nested dialog ends with this result and control comes back to this dialog. |
| `parents-back` | d2_RunParentProfessionSelection returns 0 | The nested dialog ends with this result and control comes back to this dialog. |
| `profession-ok` | d2_ShowChooseProfessionDialog returns nonzero | The nested dialog ends with this result and control comes back to this dialog. |
| `profession-back` | d2_ShowChooseProfessionDialog returns 0 | The nested dialog ends with this result and control comes back to this dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `option` | input | int | 0 | 0..2 | Radio item under d2_CurrentElementId: first, middle (absent when main_GetLanguage() is nonzero) or last. |
| `again` | internal | bool | 0 |  | Local again: last d2_RunChoosePlayerDialog result, cleared when the profession or intro dialog is left backwards. |
| `scroll_mode` | output | int | 0 |  | Argument of hst_SetHistoryScrollModeFlag, copied to d2_HistorySpeedMode. |
| `ret` | output | int | 0 |  | Return value: the last d2_RunChoosePlayerDialog result kept in again. Nonzero also sets mask 8 in gm_ClientModeFlags; zero clears the whole flag word. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunChooseHistoryDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0053dc20` | [`d2_RunChooseHistoryDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunChooseHistoryDialog.c) |

## Sub-machines

- [Character creation mode dialog](ui-d2-choose-character-intro-dialog.md): New game step that shows two radio options for how the character is created. The radio choice is never read: the result depends only on the button, 1 on accept or Enter, 0 on the cancel button and -1 on Esc or right click.
- [New game: mission list](ui-d2-choose-mission-dialog.md): Radio list of the free game and the missions. Accept on a mission calls d2_ChooseMission; the dialog closes once a result other than 0xff exists.
- [New game: player data wizard](ui-d2-choose-player-dialog.md): Six step wizard for first name, family name, gender, faith and coat of arms. A local step counter reveals one more form section per step; back input steps down or closes at step 0.

## Findings

Native code differs from the recovered C source here.

- d2_RunChooseHistoryDialog.c:153-243 runs apply_mission_selection for v2 only when accept, Enter or retry is set, and closes on the cancel button only while v2 is 0; native GOLDTL 0x0053ddbc-0x0053ddc2 jumps to apply_mission_selection (0x0053de5c) whenever v2 is set, also in a frame without accept, so the player wizard reopens at once. The function is SIZE_MISMATCH.

## Notes

- The C body has status SIZE_MISMATCH. The transitions were read from GoldTL 0x0053dc20 and agree with the C body unless a note says otherwise.
- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- After a failed parent selection the local again keeps the nonzero player result (0x0053df2d jumps past the clear at 0x0053dfac), but the resume frame reopens the player dialog, which overwrites again (0x0053deb1). How a nested dialog reacts to a close request set in the resume frame (Esc or right click) was not traced in main_RunFrameLoop.
- The retry paths read d2_CurrentElementId again before the mission dialog opens, so the speed flag is set from whatever control was clicked last.
- GOLD and GoldDETL share the structure. GOLD uses accept action 0 and a byte sized scroll mode global (C lines 36 to 77).
- Loop flags 0xc6.
