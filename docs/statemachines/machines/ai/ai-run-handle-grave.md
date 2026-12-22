# Run: handle a family grave

Generated from [`data/ai/ai-run-handle-grave.json`](../../data/ai/ai-run-handle-grave.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x3e: the character rents a grave for a dead relative or moves the remains to another slot.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-handle-grave)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Run: handle a family grave](../../svg/ai/ai-run-handle-grave.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Rejected" as s1
    state "Grave rented" as s2
    state "Remains moved" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [!target_ok]
    any_state --> s2: run [op == 4]
    any_state --> s3: run [op == 5]
    any_state --> s1: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |
| Grave rented |  | normal | A rent request for 10 years was sent for the slot type in field a of the first order, at the price in field b. |  |
| Remains moved |  | normal | A move request was sent: the remains leave the slot named in the second order (slot type field a, slot index field +0x10) for the slot type in field a of the first order, at the cost in field b of the first order. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `!target_ok` | Rejected | The dead relative gets no new grave, because the graveyard named in the order no longer exists. | `ret = 0`<br>returns `0` |  | `ai_RunHandleGrave.c:15` |
| 1 | any state | run | `op == 4` | Grave rented | The family rents a grave for its dead relative. Operation 4 calls gv_RequestRentGrave with a lease of 10 years. | `ret = 0x3e`<br>returns `0x3e` | `gv_RequestRentGrave` | `ai_RunHandleGrave.c:18` |
| 2 | any state | run | `op == 5` | Remains moved | The family moves its dead from the slot named in the second order to another slot type of the same graveyard. | `ret = 0x3e`<br>returns `0x3e` | `gv_SendMoveSlotEntry` | `ai_RunHandleGrave.c:22` |
| 3 | any state | run |  | Rejected | Nothing happens to the dead, because the order names neither renting (4) nor moving (5). | `ret = 0`<br>returns `0` |  | `ai_RunHandleGrave.c:33` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunHandleGrave() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `target_ok` | input | bool | 1 |  | The graveyard object named in field c resolves. |
| `op` | input | int | 4 | 4 = 4 rent grave, 5 = 5 move to other slot | Field +0x10 of the first order. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunHandleGrave` | C source | RELOC | GOLDTL `0x00490130` | [`ai_RunHandleGrave.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunHandleGrave.c) |

## Notes

- The constant 10 is the lease term in years. gv_RequestRentGrave puts it in command field +0x11; gv_RentGravePlot (spiel_client_004f.c:62) stores the year counter (first dword of gm_GameTime, year minus 1400, see gm_PackGameTime.c:6) plus that term in plot field +0xa. gv_UpdateGraveyardPlots.c:148 acts on a plot when that year comes: the owner renews for another 10 or the plot is released. The player dialog d2_ConfirmRentAGrave.c:83 passes the same 10.
