# Cart dispatch

Generated from [`data/commands/cm-cart-transfer.json`](../../data/commands/cm-cart-transfer.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Client command pipeline](cm-client-command-pipeline.md)

Sends a loaded cart from one building to another. Running actions for the cart are ended, a tutorial hook may veto the dispatch, then a transport action is requested and the escort fee is charged.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-cart-transfer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 8 |  |

Not yet reviewed by a second reader.

![Cart dispatch](../../svg/commands/cm-cart-transfer.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "End running cart actions" as s1
    state "Not allowed, returns 0" as s2
    state "Transport action requested" as s3
    state "Escort fee charged" as s4
    state "No escort, no fee" as s5
    [*] --> s0
    s0 --> s1: dispatch
    s1 --> s2: [!allowed]
    s1 --> s3
    s3 --> s4: [escorts != 0]
    s3 --> s5
    s4 --> s0: return
    s5 --> s0: return
    s2 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No cart is being dispatched. |  |
| End running cart actions |  | choice | Whatever the cart was doing is ended first. Every action found for the cart id gets the current game time as end stamp and action_state -1. |  |
| Not allowed, returns 0 |  | normal | The tutorial does not allow this trip right now. The cart stays. |  |
| Transport action requested |  | choice | The trip is ordered. The cart will set off when the action starts. Message type 0xf with owner id, start time now plus one unit, cart id, origin id, target id and escort count, sent with cm_SendCopyEntityData. |  |
| Escort fee charged |  | normal | The owner has paid for the armed escort. cm_RequestTransferCurrencyNoKill from the owner to nobody (-1). |  |
| No escort, no fee |  | normal | The cart travels without escort and without fee. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | dispatch |  | End running cart actions | The player sends a cart from one building to another. | `ret = 0` | `he_StartHandlungSearch` `he_fn_Handlung` | `cm_DispatchCartTransfer.c:47` |
| 1 | End running cart actions | automatic | `!allowed` | Not allowed, returns 0 | The tutorial script refuses the destination. |  |  | `cm_DispatchCartTransfer.c:51` |
| 2 | End running cart actions | automatic |  | Transport action requested | The trip is allowed, so the cart gets its transport order. |  | `gm_AddTime` `cm_SendCopyEntityData` | `cm_DispatchCartTransfer.c:64` |
| 3 | Transport action requested | automatic | `escorts != 0` | Escort fee charged | The cart has escorts, which cost money by cart value and number of guards. | `ret = fee` | `gm_CalcEntityInventoryStats` `gm_CalcEscortCost` `cm_RequestTransferCurrencyNoKill` | `cm_DispatchCartTransfer.c:68` |
| 4 | Transport action requested | automatic |  | No escort, no fee | The cart travels without guards, so there is nothing to pay. |  |  | `cm_DispatchCartTransfer.c:75` |
| 5 | Escort fee charged | return |  | Idle | The caller learns the escort fee, or 0. |  |  | `cm_DispatchCartTransfer.c:79` |
| 6 | No escort, no fee | return |  | Idle | The caller learns the escort fee, or 0. |  |  | `cm_DispatchCartTransfer.c:79` |
| 7 | Not allowed, returns 0 | return |  | Idle | The caller learns the escort fee, or 0. |  |  | `cm_DispatchCartTransfer.c:79` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `dispatch` | cm_DispatchCartTransfer(player, cart, origin, dest) | The player or the AI sends a cart on a trip. |
| `return` | return to caller | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `allowed` | input | bool | 1 |  | d2_DispatchTutorialEvent(0x24, dest, 0, 0) == 1. |
| `escorts` | input | int | 0 | 0..10 | Cart byte +0x28. |
| `fee` | input | int | 100 | 0.. | gm_CalcEscortCost for the cart value and escort count. |
| `is_local` | input | bool | 1 |  | The owner is the local player. |
| `ret` | output | int | 0 |  | Return value: the escort fee, or 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_DispatchCartTransfer` | C source | RELOC | GOLDTL `0x005b9df0` | [`cm_DispatchCartTransfer.c`](../../../../src/Develop/DieGildeAddOn/command/cm_DispatchCartTransfer.c) |

## Notes

- For the local player the function also calls d2_DispatchTutorialInput(0x24, dest, 0, 0) (cm_DispatchCartTransfer.c:75-77).
- The escort count is also stored in cm_LastCartEscortCount.
- cm_SendCopyEntityData is an inherited name. Here it sends an action message.
