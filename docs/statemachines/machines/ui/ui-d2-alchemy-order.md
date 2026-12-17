# Alchemist hiring confirmation

Generated from [`data/ui/ui-d2-alchemy-order.json`](../../data/ui/ui-d2-alchemy-order.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Hires one of the alchemists offered for the player's country seat (Domizil). The player needs enough money and must not have an alchemist under contract yet. After a yes or no question the hiring is sent as a command, the screen keeps drawing until the command is answered, and on success the fee is charged. The function and file names say order; the game texts it shows are those of the alchemist contract (Alchimistenvertrag).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-alchemy-order)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Alchemist hiring confirmation](../../svg/ui/ui-d2-alchemy-order.svg)

```mermaid
stateDiagram-v2
    state "Applicant selected" as s0
    state "Money and workshop check" as s1
    state "Already under contract notice" as s2
    state "Confirm hiring" as s3
    state "Waiting for the command" as s4
    state "Alchemist hired" as s5
    state "Nobody hired" as s6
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
| Applicant selected |  | initial | The player picked one of the offered alchemists in the alchemist contract dialog. |  |
| Money and workshop check |  | choice | Without enough money the player only gets the money notice from gm_CheckEntityStock. A player who already employs an alchemist gets a notice instead of the question. |  |
| Already under contract notice |  | normal | A message box with one button (style 0x100) shows text 0x4048 "You already have an alchemist under contract." |  |
| Confirm hiring |  | normal | A yes or no box asks "Do you want to engage >%s %s<?" (text 0x4044) with the alchemist's name: a first name from texts 0x417a.. (row of the slot, e.g. Arminius) and an epithet from texts 0x4193.. (column, e.g. the Wise). |  |
| Waiting for the command |  | normal | The hiring command is on its way. The screen keeps running with frame mask 0x20007 until the command has a status. |  |
| Alchemist hired |  | final | The applicant slot is cleared and the fee is moved from the player's money. |  |
| Nobody hired |  | final | Nobody was hired and nothing was charged. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Applicant selected | order |  | Money and workshop check | The dialog asks to hire the selected alchemist. | `ret = 0` | `ahm_GetWorkshopOwner` `gm_CheckEntityStock` | `d2_DispatchAlchemyOrder.c:41` |
| 1 | Money and workshop check | automatic | `!can_pay` | Nobody hired | The player cannot pay the price. gm_CheckEntityStock shows message box text 0x75 with the amount, and the function returns 0 without asking. |  |  | `d2_DispatchAlchemyOrder.c:42` |
| 2 | Money and workshop check | automatic | `workshop_busy` | Already under contract notice | The country seat (building class 0x1e) already has an alchemist bound through its field +0x65. |  | `d2_ShowModalMessageBox` | `d2_DispatchAlchemyOrder.c:45` |
| 3 | Money and workshop check | automatic |  | Confirm hiring | Hiring is possible, so the player is asked to confirm it. |  | `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_DispatchAlchemyOrder.c:48` |
| 4 | Already under contract notice | answered |  | Nobody hired | The player closed the notice. |  |  | `d2_DispatchAlchemyOrder.c:72` |
| 5 | Confirm hiring | answered | `!confirmed` | Nobody hired | The player answered no, so nobody is hired and nothing is charged. |  |  | `d2_DispatchAlchemyOrder.c:54` |
| 6 | Confirm hiring | answered | `command_valid` | Waiting for the command | The player answered yes and the hiring command was queued. |  | `ahm_DispatchAlchemistCommand` | `d2_DispatchAlchemyOrder.c:55` |
| 7 | Confirm hiring | answered |  | Nobody hired | The command could not be queued (id -1). The status of id -1 is then read once; the model assumes it is not 1. |  |  | `d2_DispatchAlchemyOrder.c:59` |
| 8 | Waiting for the command | frame | `status == 0` | Waiting for the command | The command has no answer yet. |  | `main_RunFrameLoop` `cm_GetCommandStatus` | `d2_DispatchAlchemyOrder.c:57` |
| 9 | Waiting for the command | frame | `status == 1` | Alchemist hired | The command was accepted. The player pays the fee. | `ret = 1` | `ahm_ClearDrawSlot` `cm_RequestMoveCredits` | `d2_DispatchAlchemyOrder.c:60` |
| 10 | Waiting for the command | frame |  | Nobody hired | The game refused the hiring. Nobody is hired and the player keeps the money. |  |  | `d2_DispatchAlchemyOrder.c:72` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `order` | d2_DispatchAlchemyOrder(building, order, cost) | The player chose one of up to three offered alchemists in d2_RunAlchemyDialog and asked to hire him; cost is his fee. |
| `answered` | Message box closes | The player closed the notice or answered the yes or no question. |
| `frame` | One frame while waiting | One screen frame passed while the order command waits for its answer from the game logic or the network. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `can_pay` | input | bool | 1 |  | gm_CheckEntityStock(local player, cost, town) is nonzero. When it is zero, gm_CheckEntityStock itself has already shown message box text 0x75 (not enough money). |
| `workshop_busy` | input | bool | 0 |  | ahm_GetWorkshopOwner(building) is not null: the country seat already has an alchemist under contract. |
| `confirmed` | input | bool | 1 |  | d2_ShowModalMessageBox(question, 1) returned nonzero. |
| `command_valid` | input | bool | 1 |  | ahm_DispatchAlchemistCommand returned an id other than -1. |
| `status` | input | int | 1 | 0 = 0 pending, 1 = 1 accepted, 2 = other: refused | cm_GetCommandStatus(id). |
| `ret` | output | bool | 0 |  | Return value: 1 when the alchemist was hired and paid. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_DispatchAlchemyOrder` | C source | RELOC | GOLDTL `0x00584f00` | [`d2_DispatchAlchemyOrder.c`](../../../../src/Develop/Units/d2.v1/d2_DispatchAlchemyOrder.c) |

## Notes

- RELOC in GOLD (0x0057c820), GOLDDETL (0x0056abc0) and GOLDTL (301 bytes).
- ahm_GetWorkshopOwner returns the entity referenced through the building's field +0x65 when the building class is 0x1e (Country Seat, Castle, Magnificent Palace in the building prototype data), otherwise 0. A non null result shows txt_TextEntries[0x4048] (0x14b5440 in GOLDTL, txt_TextEntries starts at 0x14a5320). The texts were read from the game's text data (AddOn Text_Domizil, keys _MN_ALCHIMISTENVERTRAG_*): 0x4048 "You already have an alchemist under contract.", 0x4044 the engage question; the two name tables (AHM_ORDER_NAME1_TBL 0x14b5908 = texts 0x417a.., AHM_ORDER_NAME2_TBL 0x14b596c = texts 0x4193..) are the alchemists' first names (_AHM_VN) and epithets (_AHM_NN).
