# Mission choice dialog (GOLD)

Generated from [`data/ui/ui-d2-choose-mission-dialog-gold.json`](../../data/ui/ui-d2-choose-mission-dialog-gold.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

History mission menu of the GOLD edition (form Menu\CHOOSEHISTORY). Under the heading "Your Assignments" (text 0x1ac5) a radio group holds "Free Game" and five assignment levels from "Very Easy Assignments" to "Very Hard Assignments" (texts 0x1ac7 to 0x1acc), plus "Multiplayer Assignments" (0x1acd) when more than one player takes part. Picking an entry stores gm_SelectedMissionIndex and runs d2_ChooseMission. The dialog stays open when that call returns 0xff.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-choose-mission-dialog-gold)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Mission choice dialog (GOLD)](../../svg/ui/ui-d2-choose-mission-dialog-gold.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Menu loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: cancel
    s1 --> s1: pick-free-game
    s1 --> s1: pick-mission [mission_slot ＜ 5 || multiplayer]
    s1 --> s2: frame [close_requested]
    s1 --> s1: frame
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog function has not been called. Nothing of it is on screen. |  |
| Menu loop |  | normal | Frame mask main_LoopFlags. d2_UpdateRadioGroup runs every frame. |  |
| Closed |  | final | d2_ClearRadioGroup and d2_FreeWindowSlot. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | The mission menu appears with the free game entry preselected. | `result = 0`<br>`close_requested = 0` | `d2_LoadForm` `d2_CenterTopLevelWindows` `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` `d2_CreateRadioGroup` `d2_SelectRadioGroup` `d2_AddToRadioGroup` | `d2_RunChooseMissionDialogGold.c:42` |
| 1 | Menu loop | cancel |  | Menu loop | The player backs out of the mission menu. The caller receives 0xff, which means no choice. | `result = 0xff`<br>`close_requested = 1` |  | `d2_RunChooseMissionDialogGold.c:72` |
| 2 | Menu loop | pick-free-game |  | Menu loop | The player picks the free game without a mission. Mission index -1 stands for no mission. | `selected_mission = -1`<br>`result = 0`<br>`close_requested = 1` |  | `d2_RunChooseMissionDialogGold.c:77` |
| 3 | Menu loop | pick-mission | `mission_slot < 5 \|\| multiplayer` | Menu loop | The player picks a mission. The mission briefing (d2_ChooseMission) runs; if the player backs out of it the menu stays open, otherwise it closes with the briefing result. | `selected_mission = mission_slot`<br>`result = choose_result`<br>`close_requested = choose_result != 0xff` | `d2_SelectRadioGroup` `d2_ChooseMission` | `d2_RunChooseMissionDialogGold.c:82` |
| 4 | Menu loop | frame | `close_requested` | Closed | The menu closes and its radio group and window are released. |  | `d2_ClearRadioGroup` `d2_FreeWindowSlot` | `d2_RunChooseMissionDialogGold.c:111` |
| 5 | Menu loop | frame |  | Menu loop | A frame without a decision. The highlighted entry follows mouse and keyboard. |  | `d2_UpdateRadioGroup` | `d2_RunChooseMissionDialogGold.c:109` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunChooseMissionDialogGold() | The GOLD new game flow asks the player which mission to play. |
| `cancel` | Right button released, Escape, or button action 1 | The player backs out with a right click, Escape or the cancel button. |
| `pick-free-game` | Button action 0 on the first entry | The player accepts with the first list entry selected, which stands for a game without a mission. |
| `pick-mission` | Button action 0 on a mission entry | The player accepts with one of the assignment level entries selected. |
| `frame` | main_RunFrameLoop returns | One pass of the modal frame loop has drawn the screen and read the mouse and keyboard. The dialog now looks at the result. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `multiplayer` | input | bool | 0 |  | gm_PlayerCount > 1: the entry for index 5, "Multiplayer Assignments", exists. |
| `mission_slot` | input | int | 0 | 0..5 | Assignment entry under the cursor, 0 to 5: 0 Very Easy, 1 Easy, 2 Medium, 3 Hard, 4 Very Hard, 5 Multiplayer Assignments. |
| `choose_result` | input | int | 1 |  | Return value of d2_ChooseMission. 0xff means the player backed out. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested as seen by this loop. |
| `selected_mission` | output | int | -1 |  | gm_SelectedMissionIndex. -1 is the free game. |
| `result` | output | int | 0 |  | Return value. 0xff means cancelled. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunChooseMissionDialogGold` | C source | RELOC | GOLD `0x004b4040` | [`d2_RunChooseMissionDialogGold.c`](../../../../src/Develop/Units/d2.v1/d2_RunChooseMissionDialogGold.c) |

## Notes

- GOLD only (0x004b4040, RELOC). The add-on editions use d2_RunChooseMissionDialog (machine ui-d2-choose-mission-dialog).
- The back entry is text 0x7e "%in[Back]", read from the game's text data, so its action comes from the text markup and not from the form: the form Menu\CHOOSEHISTORY in the game's form data holds only a background picture and a font. The markup letter n sets flag 0x10 on the inline text button (d2_RenderMarkupText.c:576-578), and in GOLD d2_UpdateRadioGroup turns that flag into action 1 for such a button (d2_UpdateRadioGroup.c:56), while the a entries of 0x1ac5/0x1ac6 give action 0. So the back entry cancels, as the machine models. Both functions are SIZE_MISMATCH, so this rests on their C bodies; it agrees with the combat start dialog, where the %ia answer is action 0 in GOLD and 2 in the add-on editions and %in is action 1.
- If button action 0 arrives on a control that matches none of the seven ids, the else branch at line 80 still calls d2_ChooseMission with the previous gm_SelectedMissionIndex.
