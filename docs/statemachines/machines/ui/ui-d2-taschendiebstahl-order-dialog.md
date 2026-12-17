# Angriff (attack) order dialog from the city map

Generated from [`data/ui/ui-d2-taschendiebstahl-order-dialog.json`](../../data/ui/ui-d2-taschendiebstahl-order-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Two button dialog that sends the selected characters of the visited building to attack a target building, packet type 0x49 (HE_ANGRIFF). If such an attack on the same target already exists, the selected characters join it instead. The functions and the form file locations\diebesgilde\taschendiebstahl are named after Taschendiebstahl (pickpocketing), but the order sent is kind 0x49, HE_ANGRIFF; pickpocketing is kind 0x61.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-taschendiebstahl-order-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Angriff (attack) order dialog from the city map](../../svg/ui/ui-d2-taschendiebstahl-order-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Dialog open" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: confirm [existing_action]
    s1 --> s1: confirm [selected_count == 0]
    s1 --> s1: confirm
    s1 --> s1: cancel
    s1 --> s1: right-click
    s1 --> s2: [close_requested != 0]
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Dialog open |  | normal | The player sees a scroll with two buttons asking whether the selected characters should attack the target. |  |
| Closed |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Dialog open | The player picked a target on the city map for an Angriff (attack) order. The two button scroll appears. |  | `d2_LoadForm` `d2_GetWindowListItem` | `d2_OpenTaschendiebstahlDialog.c:70` |
| 1 | Dialog open | confirm | `existing_action` | Dialog open | The building already has an attack running against this target. The selected characters join that action instead of starting a second one. There is no selection check on this path: with nobody selected the dialog still closes and returns 1. | `result = 1`<br>`close_requested = 2` | `he_AssignActionSlot` | `d2_OpenTaschendiebstahlDialog.c:133` |
| 2 | Dialog open | confirm | `selected_count == 0` | Dialog open | The player confirms without any character selected. A message box says nobody is selected and the dialog stays open. | `msgbox = 1` | `d2_ShowModalMessageBox` | `d2_OpenTaschendiebstahlDialog.c:123` |
| 3 | Dialog open | confirm |  | Dialog open | The player confirms with characters selected and no existing action. A new attack order is sent and a worker voice acknowledges. | `result = 1`<br>`sent = 1`<br>`close_requested = 2` | `cm_SendCopyEntityData` `d3snd_PlayWorkerOrderVoice` | `d2_OpenTaschendiebstahlDialog.c:127` |
| 4 | Dialog open | cancel |  | Dialog open | The player presses the cancel button. Nothing is ordered and the dialog closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenTaschendiebstahlDialog.c:145` |
| 5 | Dialog open | right-click |  | Dialog open | The player right-clicks to dismiss the dialog without ordering anything. | `close_requested = 1` |  | `d2_OpenTaschendiebstahlDialog.c:79` |
| 6 | Dialog open | automatic | `close_requested != 0` | Closed | The dialog is removed after a confirm or a cancel. The caller learns from the result whether an order was placed. |  | `d2_DestroyForm` | `d2_OpenTaschendiebstahlDialog.c:149` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenTaschendiebstahlDialog(unused, target) | d2_OpenAngriffDialog passes this function as the callback of d2_RunCityScrollMapDialog. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `confirm` | First button pressed | The player presses the button that confirms the choice. |
| `cancel` | Second button pressed | The player presses the button that backs out without ordering anything. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `existing_action` | input | bool | 0 |  | A type 0x49 action of the visited building already targets this entity. |
| `selected_count` | input | int | 1 | 0..8 | Context characters with byte +0x188 set, capped at 8. |
| `close_requested` | internal | int | 0 | 0..2 | d2_DialogCloseRequested. This dialog writes 2 on success and 1 on cancel. |
| `result` | output | bool | 0 |  | Return value: 1 when characters were sent or joined an existing attack. |
| `sent` | output | bool | 0 |  | A new attack order (packet 0x49) was sent to the server. |
| `msgbox` | output | bool | 0 |  | Message box txt_TextEntries[6729] (nobody selected) was shown. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenTaschendiebstahlDialog` | C source | RELOC | GOLDTL `0x005add40` | [`d2_OpenTaschendiebstahlDialog.c`](../../../../src/Develop/Units/d2.v1/d2_OpenTaschendiebstahlDialog.c) |
| `d2_OpenAngriffDialog` | C source | RELOC | GOLDTL `0x005adfa0` | [`d2_OpenAngriffDialog.c`](../../../../src/Develop/Units/d2.v1/d2_OpenAngriffDialog.c) |

## Notes

- d2_OpenAngriffDialog (d2_OpenAngriffDialog.c:31-38) builds the city map query (size 0x400, kind 7, mask 0x90010), opens the player bar and runs d2_RunCityScrollMapDialog with this dialog as callback.
- GOLD (GOLD.d2_OpenTaschendiebstahlDialog.c, 0x005a4a20, RELOC) has the same body as the GoldTL file, line for line.
