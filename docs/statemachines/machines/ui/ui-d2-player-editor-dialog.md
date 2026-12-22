# Player editor wizard

Generated from [`data/ui/ui-d2-player-editor-dialog.json`](../../data/ui/ui-d2-player-editor-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Network player setup wizard (form Menu\CHOOSEPLAYER). The local step counter sel walks first name, family name, gender, faith and coat of arms, revealing one more form window per step. Enter or a button advances, back steps down and closes at step 0. Step 5 commits the crest and closes. On close the values are written to the Network section of the game ini file.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-player-editor-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 27 | `sel` |

Reviewed: a second reader compared every transition with the code.

![Player editor wizard](../../svg/ui/ui-d2-player-editor-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "0 First name" as s1
    state "1 Family name" as s2
    state "2 Gender" as s3
    state "3 Faith" as s4
    state "4 Coat of arms" as s5
    state "5 Commit" as s6
    state "Closed" as s7
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: enter
    any_state --> s7: frame [close_requested]
    s1 --> s1: back
    s2 --> s1: back
    s3 --> s2: back
    s4 --> s3: back
    s5 --> s4: back
    s6 --> s5: back
    s1 --> s2: key-enter
    s2 --> s3: key-enter
    s3 --> s4: click-sex0
    s3 --> s4: click-sex1
    s4 --> s5: click-faith1
    s4 --> s5: click-faith0
    s5 --> s6: key-enter
    s5 --> s6: click-crest
    s6 --> s6: frame
    s1 --> s1: frame
    s2 --> s2: frame
    s3 --> s3: frame
    s4 --> s4: frame
    s5 --> s5: frame
    s1 --> s1: lobby-update [scene_changed]
    s2 --> s2: lobby-update [scene_changed]
    s3 --> s3: lobby-update [scene_changed]
    s4 --> s4: lobby-update [scene_changed]
    s5 --> s5: lobby-update [scene_changed]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The character setup is not on screen. |  |
| 0 First name | `0` | normal | The player types the character's first name (ini key Name). |  |
| 1 Family name | `1` | normal | The player types the family name of the dynasty (ini key Familienname). |  |
| 2 Gender | `2` | normal | The player chooses the character's gender with one of two buttons. |  |
| 3 Faith | `3` | normal | The player chooses the character's faith (Glauben) with one of two buttons. |  |
| 4 Coat of arms | `4` | normal | The player chooses a coat of arms (Wappen) from eight. Crests held by other lobby players cannot be chosen. |  |
| 5 Commit | `5` | normal | All choices are made. The crest is taken over as the player's coat of arms and the wizard finishes with result 1. It also clears d2_MenuPlayerSetup[0] and sets g_7e23e1 = 0 and g_7e23e2 = 0x12, whose meaning is unknown. |  |
| Closed |  | final | The wizard is gone and the settings are saved to the ini file for the next session. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | 0 First name | The wizard opens with the values last saved in the ini file (name, family name, crest, gender, faith) and starts at the first name field. Crests already taken by other lobby players are greyed out. | `redraw = 1`<br>`result = 0`<br>`close_requested = 0`<br>`ini_written = 0` | `GetPrivateProfileStringA` `GetPrivateProfileIntA` `d2_LoadForm` `txt_GetCitySelectInfo` `d2_CreateButtonRow` `d2_CreateRadioGroup` `d2_AddElementToWindow` `d2_AddToRadioGroup` `d2_SelectRadioGroup` `d2_ResetSelectionAndInput` `d3_GetSceneEntry` | `d2_RunPlayerEditorDialog.c:118` |
| 1 | any state | frame | `close_requested` | Closed | The wizard closes. The current name, family name, crest, gender and faith are saved to the ini file whether the player finished or backed out. | `ini_written = 1` | `d2_ClearRadioGroup` `D2_DESTROY_FORM` `WritePrivateProfileStringA` | `d2_RunPlayerEditorDialog.c:325` |
| 2 | 0 First name | back |  | 0 First name | Back at the first step leaves the wizard without completing the character (result stays 0). | `close_requested = 1` |  | `d2_RunPlayerEditorDialog.c:221` |
| 3 | 1 Family name | back |  | 0 First name | The player goes back from the family name to the first name; the family name window is hidden again. | `redraw = 1` |  | `d2_RunPlayerEditorDialog.c:224` |
| 4 | 2 Gender | back |  | 1 Family name | The player goes back from the gender choice to the family name. | `redraw = 1` |  | `d2_RunPlayerEditorDialog.c:224` |
| 5 | 3 Faith | back |  | 2 Gender | The player goes back from the faith choice to the gender choice. | `redraw = 1` |  | `d2_RunPlayerEditorDialog.c:224` |
| 6 | 4 Coat of arms | back |  | 3 Faith | The player goes back from the crest choice to the faith choice. | `redraw = 1` |  | `d2_RunPlayerEditorDialog.c:224` |
| 7 | 5 Commit | back |  | 4 Coat of arms | A back input in the very frame after the crest was confirmed undoes the confirmation before it is committed. | `redraw = 1` |  | `d2_RunPlayerEditorDialog.c:224` |
| 8 | 0 First name | key-enter |  | 1 Family name | The player confirms the first name with Enter. It is stored as the player's first name and the family name field appears. | `redraw = 1` | `d2_GetControlValue` `strcpy` | `d2_RunPlayerEditorDialog.c:247` |
| 9 | 1 Family name | key-enter |  | 2 Gender | The player confirms the family name (the dynasty name) with Enter and the gender buttons appear. | `redraw = 1` | `d2_GetControlValue` `strcpy` | `d2_RunPlayerEditorDialog.c:256` |
| 10 | 2 Gender | click-sex0 |  | 3 Faith | The player picks Male (value 0, button text g_14abe74) and the faith buttons appear. | `gender = 0`<br>`redraw = 1` |  | `d2_RunPlayerEditorDialog.c:267` |
| 11 | 2 Gender | click-sex1 |  | 3 Faith | The player picks Female (value 1, button text g_14abe78) and the faith buttons appear. | `gender = 1`<br>`redraw = 1` |  | `d2_RunPlayerEditorDialog.c:272` |
| 12 | 3 Faith | click-faith1 |  | 4 Coat of arms | The player picks the Catharic faith (value 1) and the crest grid appears. | `faith = 1`<br>`redraw = 1` |  | `d2_RunPlayerEditorDialog.c:282` |
| 13 | 3 Faith | click-faith0 |  | 4 Coat of arms | The player picks the Catholic faith (value 0) and the crest grid appears. | `faith = 0`<br>`redraw = 1` |  | `d2_RunPlayerEditorDialog.c:287` |
| 14 | 4 Coat of arms | key-enter |  | 5 Commit | The player keeps the crest that is currently highlighted and confirms with Enter. | `redraw = 1` |  | `d2_RunPlayerEditorDialog.c:296` |
| 15 | 4 Coat of arms | click-crest |  | 5 Commit | The player clicks one of the eight coats of arms. The other crest buttons are released and the choice is taken as final. |  |  | `d2_RunPlayerEditorDialog.c:300` |
| 16 | 5 Commit | frame |  | 5 Commit | The finished character is committed: the selected crest becomes the player's coat of arms, the setup is marked complete (result 1) and the wizard asks to close. | `result = 1`<br>`close_requested = 1` |  | `d2_RunPlayerEditorDialog.c:311` |
| 17 | 0 First name | frame |  | 0 First name | An idle frame at the first name: only the first window is visible and the first name field has the text cursor. | `redraw = 0` | `d2_GetWindowListItem` `D2_SET_SLOT_VISIBILITY` `d2_SelectControl` | `d2_RunPlayerEditorDialog.c:228` |
| 18 | 1 Family name | frame |  | 1 Family name | An idle frame at the family name: two windows are visible and the family name field has the text cursor. | `redraw = 0` | `D2_SET_SLOT_VISIBILITY` `d2_SelectControl` | `d2_RunPlayerEditorDialog.c:228` |
| 19 | 2 Gender | frame |  | 2 Gender | An idle frame at the gender choice: the two gender buttons are live. | `redraw = 0` | `d2_UpdateRadioGroup` | `d2_RunPlayerEditorDialog.c:265` |
| 20 | 3 Faith | frame |  | 3 Faith | An idle frame at the faith choice: the two faith buttons are live. | `redraw = 0` | `d2_UpdateRadioGroup` | `d2_RunPlayerEditorDialog.c:280` |
| 21 | 4 Coat of arms | frame |  | 4 Coat of arms | An idle frame at the crest choice: the crest grid is live. | `redraw = 0` | `d2_UpdateRadioGroup` | `d2_RunPlayerEditorDialog.c:295` |
| 22 | 0 First name | lobby-update | `scene_changed` | 0 First name | Another player joined, left or changed crest in the lobby. The wizard waits for the refreshed player list and greys out the crests that other players hold. |  | `cm_RequestClearSceneEntries` `cm_GetCommandStatus` `cm_StepCommandQueue` `lb_GetPlayerList` `d3_GetSceneEntry` | `d2_RunPlayerEditorDialog.c:195` |
| 23 | 1 Family name | lobby-update | `scene_changed` | 1 Family name | Another player joined, left or changed crest in the lobby. The wizard waits for the refreshed player list and greys out the crests that other players hold. |  | `cm_RequestClearSceneEntries` `cm_GetCommandStatus` `cm_StepCommandQueue` `lb_GetPlayerList` `d3_GetSceneEntry` | `d2_RunPlayerEditorDialog.c:195` |
| 24 | 2 Gender | lobby-update | `scene_changed` | 2 Gender | Another player joined, left or changed crest in the lobby. The wizard waits for the refreshed player list and greys out the crests that other players hold. |  | `cm_RequestClearSceneEntries` `cm_GetCommandStatus` `cm_StepCommandQueue` `lb_GetPlayerList` `d3_GetSceneEntry` | `d2_RunPlayerEditorDialog.c:195` |
| 25 | 3 Faith | lobby-update | `scene_changed` | 3 Faith | Another player joined, left or changed crest in the lobby. The wizard waits for the refreshed player list and greys out the crests that other players hold. |  | `cm_RequestClearSceneEntries` `cm_GetCommandStatus` `cm_StepCommandQueue` `lb_GetPlayerList` `d3_GetSceneEntry` | `d2_RunPlayerEditorDialog.c:195` |
| 26 | 4 Coat of arms | lobby-update | `scene_changed` | 4 Coat of arms | Another player joined, left or changed crest in the lobby. The wizard waits for the refreshed player list and greys out the crests that other players hold. |  | `cm_RequestClearSceneEntries` `cm_GetCommandStatus` `cm_StepCommandQueue` `lb_GetPlayerList` `d3_GetSceneEntry` | `d2_RunPlayerEditorDialog.c:195` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunPlayerEditorDialog(msg, param) | The player opens the character setup for a network game. |
| `back` | Back | The player steps back: right mouse button, the back button (text 0x7e) or Escape. |
| `key-enter` | Scancode 0x1c | The player presses Enter to confirm the current text field or crest. |
| `click-sex0` | Button Male (gender 0) | The player clicks the Male button. |
| `click-sex1` | Button Female (gender 1) | The player clicks the Female button. |
| `click-faith0` | Button Catholic (faith 0) | The player clicks the Catholic button. |
| `click-faith1` | Button Catharic (faith 1) | The player clicks the Catharic button. |
| `click-crest` | Crest button | The player clicks one of the eight coats of arms (resources 0x59a to 0x5a1). |
| `lobby-update` | Lobby list changed | The network lobby reports a change in its player list. |
| `frame` | main_RunFrameLoop returns | One rendered frame has passed. The frame handler is d2_RunChoosePlayerDialog with the caller's mask. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `scene_changed` | input | bool | 0 |  | The lobby signalled that its player list changed (tp_d3_SceneState[1]). |
| `close_requested` | internal | bool | 0 |  | The wizard was asked to close (d2_DialogCloseRequested). |
| `redraw` | internal | bool | 1 |  | The set of visible wizard windows must be refreshed because the step changed: steps up to the current one are shown, later ones hidden. |
| `gender` | output | int | 0 | 0 = Male, 1 = Female | The character's gender choice (d2_PlayerGender, ini key Geschlecht): 0 male, 1 female, from the button texts. |
| `faith` | output | int | 0 | 0 = Catholic, 1 = Catharic | The character's faith choice (d2_PlayerFaith, ini key Glauben): 0 Catholic, 1 Catharic, from the button texts. |
| `result` | output | int | 0 |  | Return value: 1 if the player completed the wizard, 0 if the player backed out. |
| `ini_written` | output | bool | 0 |  | The five settings were saved to the Network section of the ini file. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunPlayerEditorDialog` | C source | RELOC | GOLDTL `0x005936f0` | [`d2_RunPlayerEditorDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunPlayerEditorDialog.c) |

## Notes

- If Enter and a crest click arrive in the same frame at step 4, sel is incremented twice to 6. No branch handles 6, so the dialog then stays open with nothing active until back is used. This is in the code at lines 305 to 318 and is not modeled as a state.
- At step 5 both branches of the gm_SelectedMissionIndex test set result = 1.
- GOLD compiles the same body with d2_CenterTopLevelWindows, d2_ApplyElementEnabled and d2_FreeWindowSlot and the GOLD control layout (macros at the top of the file). functions.tsv has no GOLD entry for this function; GOLDTL and GOLDDETL are RELOC.
- g_14abe74, g_14abe78, g_14abe80 and g_14abe84 are txt_TextEntries[0x1ad5], [0x1ad6], [0x1ad8] and [0x1ad9] (base 0x14a5320), next to the row headers 0x1ad4 "Now enter your gender!" and 0x1ad7 "What is your faith?"; d2_RunChoosePlayerDialog uses the same four. Read from the game's text data: 0x1ad5 Male, 0x1ad6 Female, 0x1ad8 Catholic, 0x1ad9 Catharic. The buttons are created in that order (d2_RunPlayerEditorDialog.c:136, 141), so gender 0 is male and faith 0 Catholic.
