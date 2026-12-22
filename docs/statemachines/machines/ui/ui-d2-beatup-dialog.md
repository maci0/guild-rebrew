# Beat up order dialog

Generated from [`data/ui/ui-d2-beatup-dialog.json`](../../data/ui/ui-d2-beatup-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Orders and intrigue dialogs](map-ui-intrigue.md)

Scroll dialog (misc\perga_rolle) that orders a beating of a person, action type 0x1a, HE_PRUEGEL (beating). The price is 0.85 percent of the player's wealth, halved with privilege 0x1b. Four prechecks can end it with a message box.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-beatup-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Beat up order dialog](../../svg/ui/ui-d2-beatup-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Prechecks" as s1
    state "Scroll dialog open" as s2
    state "Returned" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s3: [already_ordered]
    s1 --> s3: [!stock_ok]
    s1 --> s3: [!no_event_0x4b]
    s1 --> s3: [!no_action_0x2e]
    s1 --> s3: [!no_action_0x88]
    s1 --> s2
    s2 --> s2: right-click
    s2 --> s2: decline
    s2 --> s2: confirm
    s2 --> s3: [close_requested]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Prechecks |  | choice | The game checks that the beating is not already ordered, that the player can pay and that no fear, threat or haunting action already links the two. |  |
| Scroll dialog open |  | normal | The player sees a parchment scroll with the target's status and an entry to order the beating for the shown price. |  |
| Returned |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Prechecks | The player chose to have a person beaten up. The price is worked out from the player's wealth. |  | `gm_CalcPersonWealth` `gm_CheckPrivilege` | `d2_RunBeatupDialog.c:58` |
| 1 | Prechecks | automatic | `already_ordered` | Returned | The player already ordered a beating of this person. Message 0x170a says so and nothing starts. | `msgbox = 1` | `d2_ShowModalMessageBox` | `d2_RunBeatupDialog.c:65` |
| 2 | Prechecks | automatic | `!stock_ok` | Returned | The player cannot afford the price. The stock check shows its own message. |  |  | `d2_RunBeatupDialog.c:72` |
| 3 | Prechecks | automatic | `!no_event_0x4b` | Returned | An action 0x4b, HE_FURCHT_EINFLOESSEN (instill fear), runs with the target as its first party and the player as its second. Message 0x170b is shown and nothing starts. | `msgbox = 2` | `d2_ShowModalMessageBox` | `d2_RunBeatupDialog.c:79` |
| 4 | Prechecks | automatic | `!no_action_0x2e` | Returned | An action 0x2e, HE_DROHEN (threaten), runs with the player as its first party and the target as its second. Message 0x170c is shown and nothing starts. | `msgbox = 3` | `d2_ShowModalMessageBox` | `d2_RunBeatupDialog.c:84` |
| 5 | Prechecks | automatic | `!no_action_0x88` | Returned | The player already runs a Heimsuchung (haunting, action 0x88) against the target. Message 0x409f is shown and nothing starts. | `msgbox = 4` | `d2_ShowModalMessageBox` | `d2_RunBeatupDialog.c:89` |
| 6 | Prechecks | automatic |  | Scroll dialog open | All checks pass. The scroll appears with the target's status and the price. |  | `d2_LoadForm` `d2_GetWindowListItem` `d2_DrawLawCandidateStatus` | `d2_RunBeatupDialog.c:94` |
| 7 | Scroll dialog open | right-click |  | Scroll dialog open | The player right-clicks to dismiss the scroll without ordering. | `close_requested = 1` |  | `d2_RunBeatupDialog.c:113` |
| 8 | Scroll dialog open | decline |  | Scroll dialog open | The player declines. Nothing is ordered and the scroll closes. | `close_requested = 1` |  | `d2_RunBeatupDialog.c:113` |
| 9 | Scroll dialog open | confirm |  | Scroll dialog open | The player orders the beating. gm_SelectRandomEntityCandidate picks one building at random from the target's home building, the building the target is in, and up to 16 randomly found buildings of 20 building types; its id goes into the action at +0x58. The action (type 0x1a, player, visited building, target at +0x60, price at +0x84) is sent and message 0x1709 confirms it. | `res = 1`<br>`msgbox = 5`<br>`close_requested = 1` | `gm_SelectRandomEntityCandidate` `cm_SendLogAction` `cm_SendCopyEntityData` `cm_SendTraceEnd` `d2_ShowModalMessageBox` | `d2_RunBeatupDialog.c:121` |
| 10 | Scroll dialog open | automatic | `close_requested` | Returned | The scroll is removed. The caller learns from the result whether a beating was ordered. |  | `d2_DestroyForm` | `d2_RunBeatupDialog.c:112` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunBeatupDialog(target) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `decline` | Button action 1 | The player presses the button that backs out without ordering anything. |
| `confirm` | Order entry pressed | d2_DialogButtonAction is 2 (0 in GOLD) and d2_CurrentElementId is the list item made from text 0x1708. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `already_ordered` | input | bool | 0 |  | A type 0x1a action of the player already targets this person. |
| `stock_ok` | input | bool | 1 |  | gm_CheckEntityStock(player, price, town) returned nonzero. |
| `no_event_0x4b` | input | bool | 1 |  | he_HasNoActiveEvent04b returned nonzero: no action 0x4b, HE_FURCHT_EINFLOESSEN (instill fear), runs between the two. |
| `no_action_0x2e` | input | bool | 1 |  | he_HasNoActiveAction0x2e returned nonzero: no action 0x2e, HE_DROHEN (threaten), runs between the two. |
| `no_action_0x88` | input | bool | 1 |  | he_HasNoActiveAction0x88 returned nonzero: no action 0x88, Heimsuchung (haunting), of the player against the target. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `res` | output | bool | 0 |  | Return value: 1 when the beating was ordered. |
| `msgbox` | output | int | 0 | 0 = none, 1 = text 0x170a, 2 = text 0x170b, 3 = text 0x170c, 4 = text 0x409f, 5 = text 0x1709, order placed | Which message box the player was shown. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunBeatupDialog` | C source | RELOC | GOLDTL `0x005bf9e0` | [`d2_RunBeatupDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunBeatupDialog.c) |
