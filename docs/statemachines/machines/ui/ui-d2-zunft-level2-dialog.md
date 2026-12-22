# Zunft (guild) level 2 Aufruhr dialog

Generated from [`data/ui/ui-d2-zunft-level2-dialog.json`](../../data/ui/ui-d2-zunft-level2-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Guild action against a target building for a price of 1 percent of the player's wealth, at least the float constant flt_160_0. Returns 0 without a form when the player cannot pay, otherwise 1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-zunft-level2-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Zunft (guild) level 2 Aufruhr dialog](../../svg/ui/ui-d2-zunft-level2-dialog.svg)

```mermaid
stateDiagram-v2
    state "Price check" as s0
    state "Returned 0∶ cannot pay" as s1
    state "Form LOCATIONS ZUNFTHAUS LEVEL2 open" as s2
    state "Form destroyed" as s3
    [*] --> s0
    s0 --> s1: call [!canPay]
    s0 --> s2: call
    s2 --> s3: rmb
    s2 --> s3: pick-yes [canPay]
    s2 --> s3: pick-no
    s1 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Price check |  | initial | The guild master wants to stir up unrest against a competitor and must be able to pay for it. |  |
| Returned 0: cannot pay |  | final | The player cannot afford the price, so the offer is not shown. |  |
| Form LOCATIONS ZUNFTHAUS LEVEL2 open |  | normal | Texts 0x165f and 0x1660. Loop flags 0x677c7. |  |
| Form destroyed |  | final | The Zunft (guild) dialog for causing an Aufruhr (unrest) is gone and the player is back in the game. main_RunFrameLoop returned 0 after d2_DialogCloseRequested was set; d2_DestroyForm ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Price check | call | `!canPay` | Returned 0: cannot pay | The player lacks the money for this guild action. | `result = 0` |  | `d2_RunZunftLevel2Dialog.c:64` |
| 1 | Price check | call |  | Form LOCATIONS ZUNFTHAUS LEVEL2 open | The offer is shown with the price and the target building. | `result = 1` | `d2_LoadForm` | `d2_RunZunftLevel2Dialog.c:71` |
| 2 | Form LOCATIONS ZUNFTHAUS LEVEL2 open | rmb |  | Form destroyed | The player right clicks to decline. | `closeCode = 1` | `d2_DestroyForm` | `d2_RunZunftLevel2Dialog.c:90` |
| 3 | Form LOCATIONS ZUNFTHAUS LEVEL2 open | pick-yes | `canPay` | Form destroyed | Request kind 2 with the target id and the cost. | `executed = 1`<br>`closeCode = 2` | `gm_ExecZunftAufruhr` `d2_DestroyForm` | `d2_RunZunftLevel2Dialog.c:94` |
| 4 | Form LOCATIONS ZUNFTHAUS LEVEL2 open | pick-no |  | Form destroyed | The player declines. The dialog closes without doing anything. | `closeCode = 1` | `d2_DestroyForm` | `d2_RunZunftLevel2Dialog.c:109` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `pick-yes` | First list entry clicked | The player clicks the first answer in the text list, the one that agrees. |
| `pick-no` | Second list entry clicked | The player clicks the second answer in the text list, the one that declines. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `canPay` | input | bool | 1 |  | gm_CheckEntityStock(player, cost, town) != 0. |
| `executed` | output | bool | 0 |  | gm_ExecZunftAufruhr ran. |
| `closeCode` | output | int | 0 |  | Value written to d2_DialogCloseRequested. |
| `result` | output | int | 0 |  | Value returned to the caller. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunZunftLevel2Dialog` | C source | RELOC | GOLDTL `0x005aa120` | [`d2_RunZunftLevel2Dialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunZunftLevel2Dialog.c) |

## Notes

- The stock check is repeated at the click; if it fails then, the first entry does nothing.
- The function returns 1 whenever the form was shown, also after cancel.
