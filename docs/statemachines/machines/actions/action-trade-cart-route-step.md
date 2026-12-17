# Trade cart route step

Generated from [`data/actions/action-trade-cart-route-step.json`](../../data/actions/action-trade-cart-route-step.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Trade cart route supervisor (action 0xa6)](action-route-supervisor.md)

Decides what one routed trade cart does on each supervisor sweep. The cart's route index (+0x2d) walks the route points in a ring. At point 0 the cart first dwells for a number of sweeps set by its step pattern. A cart at the door of its target building advances to the next point; otherwise it is sent a Transport action toward the target. A worn cart is sent to repair first.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-trade-cart-route-step)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 15 | `rec->transport_route_index (+0x2d), rec->transport_step_progress (+0x32)` |

![Trade cart route step](../../svg/actions/action-trade-cart-route-step.svg)

```mermaid
stateDiagram-v2
    state "Route point 0" as s0
    state "Route point 1..n-1" as s1
    [*] --> s0
    s0 --> s0: visit [busy]
    s0 --> s0: visit [condition ＜ threshold]
    s0 --> s0: visit [!target_found]
    s0 --> s0: visit [progress + 1 ＜ need]
    s0 --> s1: visit [near_door && warehouse_ok && route_len ＞ 1]
    s0 --> s0: visit [near_door && warehouse_ok]
    s0 --> s0: visit [source_found]
    s0 --> s0: visit
    s1 --> s1: visit [busy]
    s1 --> s1: visit [condition ＜ threshold]
    s1 --> s1: visit [!target_found]
    s1 --> s0: visit [near_door && warehouse_ok && route_index + 1 ≥…]
    s1 --> s1: visit [near_door && warehouse_ok]
    s1 --> s1: visit [source_found]
    s1 --> s1: visit
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Route point 0 |  | initial | The cart is due at the first point of its route and pauses before it may go on. transport_route_index == 0; visits are counted in +0x32. |  |
| Route point 1..n-1 |  | normal | The cart is due at one of the later points of its route and does not pause. transport_route_index != 0, no dwell counter. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Route point 0 | visit | `busy` | Route point 0 | The cart is already busy with another job, so its route waits. +0x24 != 0. |  |  | `he_ProcessTradeCartRoute.c:70` |
| 1 | Route point 0 | visit | `condition < threshold` | Route point 0 | Worn cart: pays price * 0.008 * (100 - condition) from the owner (cm_RequestMoveCredits to -1) and requests action kind 0x10 for the cart, due 10 seconds later, with amount 100 - condition. | `repair_orders++` | `gm_ResolveParentEntity` `gm_RandomMod` `gm_AddTime` `eval_ObjektPreis2Credits` `cm_RequestMoveCredits` `cm_SendCopyEntityData` | `he_ProcessTradeCartRoute.c:76` |
| 2 | Route point 0 | visit | `!target_found` | Route point 0 | No route point or no building for it. |  |  | `he_ProcessTradeCartRoute.c:103` |
| 3 | Route point 0 | visit | `progress + 1 < need` | Route point 0 | Dwell counter not yet at the pattern's value. | `progress++` |  | `0x0057073d` |
| 4 | Route point 0 | visit | `near_door && warehouse_ok && route_len > 1` | Route point 1..n-1 | Arrived: sends the new index by attribute command and stores the command id in the supervisor record (+0x84). | `progress = 0`<br>`route_index = 1` | `cm_BeginPacketFieldDelta` `cm_AppendCommandSyncField` `cm_SendSetAttribute` `rt_CountRoutePoints` | `0x00570785` |
| 5 | Route point 0 | visit | `near_door && warehouse_ok` | Route point 0 | One-point route: the index wraps to 0. | `progress = 0`<br>`route_index = 0` | `cm_BeginPacketFieldDelta` `cm_AppendCommandSyncField` `cm_SendSetAttribute` `rt_CountRoutePoints` | `0x00570787` |
| 6 | Route point 0 | visit | `source_found` | Route point 0 | The cart is sent from the building where it stands toward the first point of its route. Action kind 0x0f is requested from the source object found by gm_EntityAccumulate, the building that holds the cart (+0x5c), to the target building (+0x60), flag byte +0x9e = 1. | `progress = 0`<br>`transport_orders++` | `gm_EntityAccumulate` `cm_SendCopyEntityData` | `0x0057085b` |
| 7 | Route point 0 | visit |  | Route point 0 | The cart stands in no building it could be sent off from, so nothing is ordered on this visit. gm_EntityAccumulate, which looks for the building that holds the cart, returns 0. | `progress = 0` | `gm_EntityAccumulate` | `0x005707dc` |
| 8 | Route point 1..n-1 | visit | `busy` | Route point 1..n-1 | The cart is already busy with another job, so its route waits. +0x24 != 0. |  |  | `he_ProcessTradeCartRoute.c:70` |
| 9 | Route point 1..n-1 | visit | `condition < threshold` | Route point 1..n-1 | Worn cart: pays price * 0.008 * (100 - condition) from the owner (cm_RequestMoveCredits to -1) and requests action kind 0x10 for the cart, due 10 seconds later, with amount 100 - condition. | `repair_orders++` | `gm_ResolveParentEntity` `gm_RandomMod` `gm_AddTime` `eval_ObjektPreis2Credits` `cm_RequestMoveCredits` `cm_SendCopyEntityData` | `he_ProcessTradeCartRoute.c:76` |
| 10 | Route point 1..n-1 | visit | `!target_found` | Route point 1..n-1 | No route point or no building for it. |  |  | `he_ProcessTradeCartRoute.c:103` |
| 11 | Route point 1..n-1 | visit | `near_door && warehouse_ok && route_index + 1 >= route_len` | Route point 0 | Last point reached: the index wraps to 0. | `route_index = 0` | `cm_BeginPacketFieldDelta` `cm_AppendCommandSyncField` `cm_SendSetAttribute` `rt_CountRoutePoints` | `0x00570787` |
| 12 | Route point 1..n-1 | visit | `near_door && warehouse_ok` | Route point 1..n-1 | Advance to the next route point. | `route_index++` | `cm_BeginPacketFieldDelta` `cm_AppendCommandSyncField` `cm_SendSetAttribute` `rt_CountRoutePoints` | `0x00570785` |
| 13 | Route point 1..n-1 | visit | `source_found` | Route point 1..n-1 | The cart is sent on from the building where it stands toward the next point of its route. Action kind 0x0f is requested from that building, found by gm_EntityAccumulate, to the target building. | `transport_orders++` | `gm_EntityAccumulate` `cm_SendCopyEntityData` | `0x0057085b` |
| 14 | Route point 1..n-1 | visit |  | Route point 1..n-1 | The cart stands in no building it could be sent on from, so nothing is ordered on this visit. gm_EntityAccumulate, which looks for the building that holds the cart, returns 0. |  | `gm_EntityAccumulate` | `0x005707dc` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `visit` | he_ProcessTradeCartRoute(action, cart) | One visit from the supervisor sweep. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `busy` | input | bool | 0 |  | Cart field +0x24 is nonzero. The cart is skipped. |
| `condition` | input | int | 100 | 0..100 | Cart field +0x12 (unsigned byte, 0 to 100). |
| `threshold` | input | int | 40 | 40..71 | gm_RandomMod(0x20) + 0x28, rolled on every visit. |
| `target_found` | input | bool | 1 |  | The route point at route_index exists and gm_SearchTable67 found its building. |
| `need` | input | int | 4 | 0 = pattern 4, 2 = pattern 3, 4 = pattern 2, 8 = pattern 1, 12 = pattern 0 | Dwell length from the table {12, 8, 4, 2, 0} indexed by the cart's step pattern (+0x31). |
| `near_door` | input | bool | 0 |  | ch_IsEntityNearBuildingDoor(cart, target building). |
| `warehouse_ok` | input | bool | 1 |  | The target is not a warehouse, or the cart's parent entity is the one in he_TradeCartSearchList. |
| `source_found` | input | bool | 1 |  | gm_EntityAccumulate(cart) returned a building: the one that holds the cart and from which it can be sent off. It is not cargo. |
| `route_len` | input | int | 3 | 1..16 | rt_CountRoutePoints(route). |
| `route_index` | internal | int | 0 |  | Cart field +0x2d, the current route point. |
| `progress` | internal | int | 0 |  | Cart field +0x32, visits counted at route point 0. |
| `repair_orders` | output | int | 0 |  | Action 0x10 (Reparatur) requests sent. |
| `transport_orders` | output | int | 0 |  | Action 0x0f (Transport) requests sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_ProcessTradeCartRoute` | native disassembly | NEAR_MATCHING | GOLDTL `0x005705a0` | [`he_ProcessTradeCartRoute.c`](../../../../src/Develop/DieGildeAddOn/game/he_ProcessTradeCartRoute.c) |

## Notes

- he_ProcessTradeCartRoute is NEAR_MATCHING in GOLDTL and GOLDDETL and SIZE_MISMATCH in GOLD. The GOLDTL native code at 0x005705a0 (718 bytes) was read in full; its branches, constants and calls agree with the C body. The GOLD row (0x005681f0, 960 bytes) was disassembled: its first 206 instructions, up to the ret at 0x005684bd, equal GOLDTL apart from addresses and the _ftol call, with the same float constant; the rest of the 960 bytes is 2 nop bytes and the next function, he_RunRouteSupervisor at 0x005684c0 (it calls 0x005681f0), which functions.tsv does not list for GOLD.
- The new route index is not written locally. It is sent with cm_SendSetAttribute and applied by the command; the machine applies it at once.
- The dwell counter is incremented and stored before the comparison, and reset to 0 when it reaches the pattern value. After a reset without arrival the next visit counts from 0 again.
- The repair path runs before the route lookup, so a worn cart gets a repair request on every sweep until its condition is at or above the rolled threshold (40 to 71).
