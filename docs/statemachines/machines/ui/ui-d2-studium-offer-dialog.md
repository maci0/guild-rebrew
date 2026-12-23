# Studium (university study) offer dialog

Generated from [`data/ui/ui-d2-studium-offer-dialog.json`](../../data/ui/ui-d2-studium-offer-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Shows three study offers from gm_CalcStudiumOffers, one per town entry 1 to 3, and a close entry. Picking an offer sends command 0x5f for the student and sets bit 0x10000 in field 0x1c8.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-studium-offer-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 2 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Studium (university study) offer dialog](../../svg/ui/ui-d2-studium-offer-dialog.svg)

```mermaid
stateDiagram-v2
    state "Form open with three offers" as s0
    state "Form destroyed" as s1
    [*] --> s0
    s0 --> s1: rmb
    s0 --> s1: pick-close
    s0 --> s1: pick0
    s0 --> s1: pick1
    s0 --> s1: pick2
    s1 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Form open with three offers |  | initial | The player sees three offers, each with the name of town entry 1 to 3, two text lines and an amount, and a closing line. Loop flags come from main_LoopFlags. A right click and an offer click in the same frame both take effect: the offer is still sent. |  |
| Form destroyed |  | final | The university offers for the child are gone from the screen and the player is back in the game. main_RunFrameLoop returned 0 after d2_DialogCloseRequested was set; d2_DestroyForm ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Form open with three offers | rmb |  | Form destroyed | The player right clicks to back out. The dialog closes and nothing is sent or changed. |  | `d2_DestroyForm` | `d2_RunStudiumOfferDialog.c:107` |
| 1 | Form open with three offers | pick-close |  | Form destroyed | The player declines. The dialog closes without doing anything. |  | `d2_DestroyForm` | `d2_RunStudiumOfferDialog.c:111` |
| 2 | Form open with three offers | pick0 |  | Form destroyed | The player sends the child to the first offered university course. | `picked = 0`<br>`result = 1` | `cm_SendCopyEntityData` `cm_RequestChangeBits` `d2_DestroyForm` | `d2_RunStudiumOfferDialog.c:116` |
| 3 | Form open with three offers | pick1 |  | Form destroyed | The player sends the child to the second offered university course. | `picked = 1`<br>`result = 1` | `cm_SendCopyEntityData` `cm_RequestChangeBits` `d2_DestroyForm` | `d2_RunStudiumOfferDialog.c:116` |
| 4 | Form open with three offers | pick2 |  | Form destroyed | The player sends the child to the third offered university course. | `picked = 2`<br>`result = 1` | `cm_SendCopyEntityData` `cm_RequestChangeBits` `d2_DestroyForm` | `d2_RunStudiumOfferDialog.c:116` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `pick0` | Offer 0 clicked | The player clicks the first study offer. |
| `pick1` | Offer 1 clicked | The player clicks the second study offer. |
| `pick2` | Offer 2 clicked | The player clicks the third study offer. |
| `pick-close` | Close entry (text 0x1ba8) clicked | The player clicks the closing line under the offers. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `picked` | output | int | -1 |  | Index of the chosen offer, -1 for none. |
| `result` | output | int | 0 |  | Value returned to the caller. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunStudiumOfferDialog` | C source | RELOC | GOLDTL `0x005dbb60` | [`d2_RunStudiumOfferDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunStudiumOfferDialog.c) |
| `d2_RunStudiumDialog` | C source | RELOC | GOLD `0x005cf640` | [`d2_RunStudiumDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunStudiumDialog.c) |

## Notes

- d2_RunStudiumDialog is the GOLD build of the same function (0x005cf640); its loop is identical.
