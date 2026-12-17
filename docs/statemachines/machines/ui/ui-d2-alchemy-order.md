# Alchemy order confirmation

Generated from [`data/ui/ui-d2-alchemy-order.json`](../../data/ui/ui-d2-alchemy-order.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Places an order in the alchemist workshop from the alchemy screen. The player needs enough money and the workshop must be free. After a yes or no question the order is sent as a command, the screen keeps drawing until the command is answered, and on success the price is charged.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-alchemy-order)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 11 |  |

![Alchemy order confirmation](../../svg/ui/ui-d2-alchemy-order.svg)

```mermaid
stateDiagram-v2
    state "Order selected" as s0
    state "Money and workshop check" as s1
    state "Workshop busy notice" as s2
    state "Confirm the order" as s3
    state "Waiting for the command" as s4
    state "Order placed" as s5
    state "No order" as s6
    [*] --> s0
    s0 --> s1: order
    s1 --> s6: [!can_pay]
    s1 --> s2: [workshop_busy]
    s1 --> s3
    s2 --> s6: answered
    s3 --> s6: answered [!confirmed]
    s3 --> s4: answered [command_valid]
    s3 --> s6: answered
    s4 --> s4: frame [status == 0]
    s4 --> s5: frame [status == 1]
    s4 --> s6: frame
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order selected |  | initial | The player picked a recipe slot in the alchemy screen. |  |
| Money and workshop check |  | choice | Without enough money nothing happens. A busy workshop gets a notice instead of the question. |  |
| Workshop busy notice |  | normal | A message box with one button tells the player the workshop is occupied (box style 0x100). |  |
| Confirm the order |  | normal | A yes or no box names the order, built from text 0x4044 and two name tables indexed by the slot's row and column. |  |
| Waiting for the command |  | normal | The order command is on its way. The screen keeps running with frame mask 0x20007 until the command has a status. |  |
| Order placed |  | final | The recipe slot is cleared and the price is moved from the player's money. |  |
| No order |  | final | Nothing was ordered and nothing was charged. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Order selected | order |  | Money and workshop check | The alchemy screen asks to place the order. | `ret = 0` | `ahm_GetWorkshopOwner` `gm_CheckEntityStock` | `d2_DispatchAlchemyOrder.c:41` |
| 1 | Money and workshop check | automatic | `!can_pay` | No order | The player cannot pay the price. The function returns without any message. |  |  | `d2_DispatchAlchemyOrder.c:42` |
| 2 | Money and workshop check | automatic | `workshop_busy` | Workshop busy notice | The workshop already has an owner record for a running job. |  | `d2_ShowModalMessageBox` | `d2_DispatchAlchemyOrder.c:45` |
| 3 | Money and workshop check | automatic |  | Confirm the order | The order is possible, so the player is asked to confirm it. |  | `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_DispatchAlchemyOrder.c:48` |
| 4 | Workshop busy notice | answered |  | No order | The player closed the notice. |  |  | `d2_DispatchAlchemyOrder.c:72` |
| 5 | Confirm the order | answered | `!confirmed` | No order | The player answered no, so nothing is ordered and nothing is charged. |  |  | `d2_DispatchAlchemyOrder.c:54` |
| 6 | Confirm the order | answered | `command_valid` | Waiting for the command | The player answered yes and the order command was queued. |  | `ahm_DispatchAlchemistCommand` | `d2_DispatchAlchemyOrder.c:55` |
| 7 | Confirm the order | answered |  | No order | The command could not be queued (id -1). The status of id -1 is then read once; the model assumes it is not 1. |  |  | `d2_DispatchAlchemyOrder.c:59` |
| 8 | Waiting for the command | frame | `status == 0` | Waiting for the command | The command has no answer yet. |  | `main_RunFrameLoop` `cm_GetCommandStatus` | `d2_DispatchAlchemyOrder.c:57` |
| 9 | Waiting for the command | frame | `status == 1` | Order placed | The command was accepted. The player pays. | `ret = 1` | `ahm_ClearDrawSlot` `cm_RequestMoveCredits` | `d2_DispatchAlchemyOrder.c:60` |
| 10 | Waiting for the command | frame |  | No order | The game refused the order. Nothing is made and the player keeps the money. |  |  | `d2_DispatchAlchemyOrder.c:72` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `order` | d2_DispatchAlchemyOrder(building, order, cost) | The player chose a recipe slot on the alchemy screen and asked to have it made. |
| `answered` | Message box closes | The player closed the notice or answered the yes or no question. |
| `frame` | One frame while waiting | One screen frame passed while the order command waits for its answer from the game logic or the network. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `can_pay` | input | bool | 1 |  | gm_CheckEntityStock(local player, cost, town) is nonzero. |
| `workshop_busy` | input | bool | 0 |  | ahm_GetWorkshopOwner(building) is not null. |
| `confirmed` | input | bool | 1 |  | d2_ShowModalMessageBox(question, 1) returned nonzero. |
| `command_valid` | input | bool | 1 |  | ahm_DispatchAlchemistCommand returned an id other than -1. |
| `status` | input | int | 1 | 0 = 0 pending, 1 = 1 accepted, 2 = other: refused | cm_GetCommandStatus(id). |
| `ret` | output | bool | 0 |  | Return value: 1 when the order was placed and paid. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_DispatchAlchemyOrder` | C source | RELOC | GOLDTL `0x00584f00` | [`d2_DispatchAlchemyOrder.c`](../../../../src/Develop/Units/d2.v1/d2_DispatchAlchemyOrder.c) |

## Notes

- RELOC in GOLD (0x0057c820), GOLDDETL (0x0056abc0) and GOLDTL (301 bytes).
- ahm_GetWorkshopOwner is read here as a busy test because a non null result leads to the notice at string pointer 0x14b5440 (GOLDTL). The text itself was not read.
