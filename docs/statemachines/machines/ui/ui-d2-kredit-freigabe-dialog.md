# Kreditfreigabe dialog

Generated from [`data/ui/ui-d2-kredit-freigabe-dialog.json`](../../data/ui/ui-d2-kredit-freigabe-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Kreditgeber dialog](ui-d2-kredit-geber-dialog.md)

Modal credit release dialog of the Geldleihe (money lender). Two controls set the interest value (building field +0x65) and the capital kept in the building. Accept moves the difference between owner and building and writes the field, then closes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-kredit-freigabe-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 3 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Kreditfreigabe dialog](../../svg/ui/ui-d2-kredit-freigabe-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Dialog loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: right-click
    s1 --> s1: cancel
    s1 --> s1: accept [wants_more]
    s1 --> s1: accept
    s1 --> s2: frame [close_requested]
    s1 --> s1: frame
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not open. The player has not triggered it yet. |  |
| Dialog loop |  | normal | The lender adjusts the interest setting and how much money the business may lend out. Form locations\geldleihe\geldleihe_KreditFreigabe, frame mask 0x677c7. Control it1 ranges 5 to 0x28, control it2 from 0 to the owner's funds. |  |
| Closed |  | final | The settings dialog is gone and the lender overview continues. d2_DestroyForm, d2_PendingTradeCartCostDelta = 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Dialog loop | The lender opens the credit release settings. The money display starts previewing the change. | `moved = 0`<br>`close_requested = 0`<br>`pending_shown = 1` | `d2_LoadForm` `d2_CenterDialogWindows` `gm_QueryEntitySum` `gm_AccumulateTyped2` `d2_SetElementValue` | `d2_RunKreditFreigabeDialog.c:95` |
| 1 | Dialog loop | right-click |  | Dialog loop | The player right clicks to dismiss the dialog. Nothing is sent; the loop ends on the next frame. | `close_requested = 1` |  | `d2_RunKreditFreigabeDialog.c:109` |
| 2 | Dialog loop | cancel |  | Dialog loop | The lender presses cancel and keeps the old settings. | `close_requested = 1` |  | `d2_RunKreditFreigabeDialog.c:109` |
| 3 | Dialog loop | accept | `wants_more` | Dialog loop | The lender raises the lending capital. The extra money moves from the owner to the building and the new interest value is stored. | `moved = 1`<br>`close_requested = 1` | `cm_RequestMoveCredits` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` | `d2_RunKreditFreigabeDialog.c:118` |
| 4 | Dialog loop | accept |  | Dialog loop | The lender lowers the lending capital. The surplus moves from the building back to the owner and the new interest value is stored. Also taken when the amount is unchanged, with a difference of 0. | `moved = 2`<br>`close_requested = 1` | `cm_RequestMoveCredits` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` | `d2_RunKreditFreigabeDialog.c:127` |
| 5 | Dialog loop | frame | `close_requested` | Closed | The dialog closes and the pending cost preview in the money display is cleared. | `pending_shown = 0` | `d2_DestroyForm` | `d2_RunKreditFreigabeDialog.c:141` |
| 6 | Dialog loop | frame |  | Dialog loop | A frame passes with no close request. The dialog stays on screen. |  |  | `d2_RunKreditFreigabeDialog.c:108` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunKreditFreigabeDialog(o) | The game calls this function to open the screen. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the common way to dismiss a dialog. io_RightButtonReleased is nonzero. |
| `cancel` | Button action 1 | The player presses the cancel button of the form. |
| `accept` | Button action 2 | FREIGABE_ACCEPT. GOLD uses action 0. |
| `frame` | main_RunFrameLoop returns | One pass of the modal frame loop: the game draws a frame, reads input and reports whether the dialog should go on. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `wants_more` | input | bool | 0 |  | The chosen capital is above the amount the building holds now (have < r). |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 after it is set. |
| `moved` | output | int | 0 | 0 = none, 1 = owner to building, 2 = building to owner | Direction of cm_RequestMoveCredits. |
| `pending_shown` | output | bool | 0 |  | d2_PendingTradeCartCostDelta holds have minus the chosen amount while the dialog runs. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunKreditFreigabeDialog` | C source | RELOC | GOLDTL `0x005a4bb0` | [`d2_RunKreditFreigabeDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunKreditFreigabeDialog.c) |

## Notes

- Addresses: GOLD 0x0059b9d0, GOLDDE 0x0059b880, GOLDTL 0x005a4bb0 and GOLDDETL 0x005898c0. GOLD and GOLDDE accept on button action 0 instead of 2 (FREIGABE_ACCEPT).
- This dialog does not call d3_EndCameraAndUiMode. Its caller d2_RunKreditGeberDialog keeps running.
