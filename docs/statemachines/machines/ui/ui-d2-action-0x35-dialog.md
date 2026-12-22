# Pamphlet (smear campaign) order dialog, action 0x35

Generated from [`data/ui/ui-d2-action-0x35-dialog.json`](../../data/ui/ui-d2-action-0x35-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Orders and intrigue dialogs](map-ui-intrigue.md)

The player orders a pamphlet that lowers the town's opinion of another person. Scroll dialog (misc\perga_rolle) that starts action 0x35, HE_PAMPHLET, after five prechecks. The accept button sends the packet with a random value below 0x1d. The action itself is actions/action-0x35-pamphlet.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-action-0x35-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Pamphlet (smear campaign) order dialog, action 0x35](../../svg/ui/ui-d2-action-0x35-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Prechecks" as s1
    state "Scroll dialog open" as s2
    state "Returned" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s3: [!target_valid]
    s1 --> s3: [!has_actions]
    s1 --> s3: [!no_action_0x88]
    s1 --> s3: [count ＞ 3]
    s1 --> s3: [!blocker_ok]
    s1 --> s2
    s2 --> s2: accept
    s2 --> s2: decline
    s2 --> s2: right-click
    s2 --> s3: [close_requested]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Prechecks |  | choice | Five conditions must hold before the player may start a pamphlet against the person. The first one that fails ends the request. |  |
| Scroll dialog open |  | normal | The player sees a parchment scroll showing the target's status and accept and decline buttons. |  |
| Returned |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Prechecks | The player chose to have a pamphlet (action 0x35) written about another person. |  |  | `d2_RunAction0x35Dialog.c:54` |
| 1 | Prechecks | automatic | `!target_valid` | Returned | The target is missing, has no dynasty slot or is the player's own character. Nothing happens. |  |  | `d2_RunAction0x35Dialog.c:54` |
| 2 | Prechecks | automatic | `!has_actions` | Returned | The action count lookup for this target fails. Message 0x190f is shown (wording not in this file) and nothing starts. | `msgbox = 1` | `d2_ShowModalMessageBox` | `d2_RunAction0x35Dialog.c:63` |
| 3 | Prechecks | automatic | `!no_action_0x88` | Returned | The player already runs a Heimsuchung (haunting, action 0x88) against the target. Message 0x409f is shown and nothing starts. | `msgbox = 2` | `d2_ShowModalMessageBox` | `d2_RunAction0x35Dialog.c:72` |
| 4 | Prechecks | automatic | `count > 3` | Returned | More than three such actions already exist. Message 0x190e is shown and nothing starts. | `msgbox = 3` | `d2_ShowModalMessageBox` | `d2_RunAction0x35Dialog.c:80` |
| 5 | Prechecks | automatic | `!blocker_ok` | Returned | The player lacks the 1 action point the order costs. The blocker check shows its own message. |  |  | `d2_RunAction0x35Dialog.c:85` |
| 6 | Prechecks | automatic |  | Scroll dialog open | All checks pass. The scroll appears with the target's status drawn on it. |  | `d2_LoadForm` `d2_DrawLawCandidateStatus` | `d2_RunAction0x35Dialog.c:89` |
| 7 | Scroll dialog open | accept |  | Scroll dialog open | The player accepts. A kind 0x35 message is sent with the local player as both actor fields (+8 and +0xc), the target's id (+0x68), the current game time and a random byte 0 to 0x1c at +0x6d, whose use is not in this file; the scroll closes. The gm_StartFilteredEntitySearch(1, 5, 0xa) call before it has its result discarded. | `res = 1`<br>`close_requested = 1` | `gm_StartFilteredEntitySearch` `gm_RandomMod` `cm_SendCopyEntityData` | `d2_RunAction0x35Dialog.c:108` |
| 8 | Scroll dialog open | decline |  | Scroll dialog open | The player declines. Nothing is sent and the scroll closes. | `close_requested = 1` |  | `d2_RunAction0x35Dialog.c:135` |
| 9 | Scroll dialog open | right-click |  | Scroll dialog open | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_RunAction0x35Dialog.c:104` |
| 10 | Scroll dialog open | automatic | `close_requested` | Returned | The frame loop sees the close request. The dialog is removed from the screen and control returns to the caller. |  | `d2_DestroyForm` | `d2_RunAction0x35Dialog.c:139` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunAction0x35Dialog(target) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `accept` | Button action 2 | d2_DialogButtonAction is 2 in GOLDTL, 0 in GOLD (lines 109-113). |
| `decline` | Button action 1 | The player presses the button that backs out without ordering anything. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `target_valid` | input | bool | 1 |  | The target is not null, its slot is not 0xffff and it is not the local player. |
| `has_actions` | input | bool | 1 |  | he_CountEntityActions(player, target, &cnt) returned nonzero. |
| `no_action_0x88` | input | bool | 1 |  | he_HasNoActiveAction0x88(target, player) returned nonzero. |
| `count` | input | int | 0 | 0.. | Number of matching actions already counted by he_CountEntityActions. More than 3 blocks a new one. |
| `blocker_ok` | input | bool | 1 |  | d2_CheckActionBlocker(player, 1) returned nonzero. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `res` | output | bool | 0 |  | Return value: 1 when the player accepted and the action was sent. |
| `msgbox` | output | int | 0 | 0 = none, 1 = text 0x190f, 2 = text 0x409f, 3 = text 0x190e | Message box shown by a failed precheck. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunAction0x35Dialog` | C source | RELOC | GOLDTL `0x005c0d90` | [`d2_RunAction0x35Dialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunAction0x35Dialog.c) |

## Notes

- Action type 0x35 is HE_PAMPHLET (pamphlet) in he_ActionNames.
