# Domizil cabinet busy dialog

Generated from [`data/ui/ui-d2-domizil-kabinett-dialog.json`](../../data/ui/ui-d2-domizil-kabinett-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Residence rooms](map-ui-residence.md) / [Domizil cabinet menu](ui-d2-domizil-kabinett-menu.md)

Shown instead of the cabinet contacts while the cabinet record has a pending entry (field +0x1c). Confirming costs the amount stored in field +0x20 and clears both fields.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-domizil-kabinett-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Domizil cabinet busy dialog](../../svg/ui/ui-d2-domizil-kabinett-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Question shown" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-ok [can_pay]
    s1 --> s1: click-ok
    s1 --> s2: click-cancel
    s1 --> s2: right-click
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Question shown |  | normal | Form Locations\Domizil\kabinett with text 0x407d, which names text 0x4171 and the cost. |  |
| Closed |  | final | The form is destroyed and the camera mode ends. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Question shown | The player clicked something in the room while the cabinet was busy. | `cleared = 0` | `d2_LoadForm` `d2_InitWindowBounds` | `d2_RunDomizilKabinettDialog.c:42` |
| 1 | Question shown | click-ok | `can_pay` | Closed | The player pays the cost and the pending cabinet entry is removed. The dialog waits for the server before closing. | `cleared = 1` | `d2_CheckActionBlocker` `gm_ModifyHealth` `cm_RequestChangeAttribute` | `d2_RunDomizilKabinettDialog.c:60` |
| 2 | Question shown | click-ok |  | Question shown | The player cannot pay the cost, so the question stays. |  |  | `d2_RunDomizilKabinettDialog.c:60` |
| 3 | Question shown | click-cancel |  | Closed | The player presses the cancel button. |  |  | `d2_RunDomizilKabinettDialog.c:76` |
| 4 | Question shown | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  |  | `d2_RunDomizilKabinettDialog.c:55` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunDomizilKabinettDialog(unused, p) | The game calls this function. |
| `click-ok` | First item of text 0x407e | The player presses the OK entry. |
| `click-cancel` | Second item of text 0x407e | The player presses the cancel entry; the code compares d2_CurrentElementId with the second list item, not the action code. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `can_pay` | input | bool | 1 |  | d2_CheckActionBlocker(local player, cost) == 1. |
| `cleared` | output | bool | 0 |  | Fields +0x1c and +0x20 were reset to 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunDomizilKabinettDialog` | C source | RELOC | GOLDTL `0x0058acb0` | [`d2_RunDomizilKabinettDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunDomizilKabinettDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- What the pending entry is (a running poison or spy action, by the contacts of the menu) is not visible in this file. The cost is in action points: gm_ModifyHealth changes field +0x194.
- The wait loop calls main_RunFrameLoop(0, 0x20007). Loop flags 0x677c7.
