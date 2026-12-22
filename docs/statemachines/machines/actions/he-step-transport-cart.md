# Transport stepper, cart (type 2)

Generated from [`data/actions/he-step-transport-cart.json`](../../data/actions/he-step-transport-cart.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Transport action (kind 0x0f)](he-run-transport.md) / [Transport travel tick dispatch by type](he-run-transport-travel-step.md)

Travel stepper for carts. The departed flag at +0xd0 splits it into a departure call and arrival polling. On arrival it moves the cart object into the destination, posts the arrival message and requests state 3 of the transport action.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-step-transport-cart)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 3 | `action[0xd0]` |

Reviewed: a second reader compared every transition with the code.

![Transport stepper, cart (type 2)](../../svg/actions/he-step-transport-cart.svg)

```mermaid
stateDiagram-v2
    state "0 Not departed" as s0
    state "1 Under way" as s1
    state "Arrived, state 3 requested" as s2
    [*] --> s0
    s0 --> s1: step [transport_found]
    s1 --> s2: step [transport_found && idle && (at_target || ticks_…]
    s1 --> s1: step [!(transport_found && idle && (at_target || tick…]
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Not departed | `0` | initial | The cart is still parked at the origin building. |  |
| 1 Under way | `1` | normal | The cart is driving through town toward the destination. |  |
| Arrived, state 3 requested |  | final | The cart reached the destination and the transport action is told to continue with its arrival state. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Not departed | step | `transport_found` | 1 Under way | The cart leaves the origin: it starts driving and is booked out of the origin building. Starts the walk to the destination (tag "Trans"), moves the object from the origin into the transit Gebaeude (command id kept at +0xec). |  | `gm_StartFilteredEntitySearch` `gm_FindRecordById` `he_ApplyTransportSpeedModifiers` `cm_SendCancelCharacterActions` `ch_StartMovement` `cm_RequestMoveObjekt` | `he_StepTransportCart.c:85` |
| 1 | 1 Under way | step | `transport_found && idle && (at_target \|\| ticks_over_6)` | Arrived, state 3 requested | The cart has stopped at its target (or took too long and is treated as arrived): it is booked into the destination and the owner gets an arrival message. Clears bit 0x40 of transporter +0x13. Text 0x1c43 for a warehouse, 0x1c41 for other destinations unless the origin prototype kind is 0x1d or 0x1f (then 0x1c44). The message box (code 0x608) is shown only to slot kinds 6 and 7, not while the trade panel shows the destination, not while the trade panel is open for a warehouse destination and the selected building word is 0x92 to 0x97 or 0x2db, and only when transporter +0x20 bit 1 and +0xf2 are clear. Ends with cm_SendSetHE(3). | `moved_in = !dest_warehouse` | `gm_StartFilteredEntitySearch` `gm_FindRecordById` `he_ApplyTransportSpeedModifiers` `CompareVector3WithinTolerance` `gm_IsWarehouse` `cm_RequestMoveObjekt` `cm_SendCreateAction0x38` `cm_RequestChangeBits` `io_FormatTextBuffer` `gm_FindBuildingPrimarySlot` `he_MessageBoxQuickjump` `cm_SendSetHE` | `he_StepTransportCart.c:104` |
| 2 | 1 Under way | step | `!(transport_found && idle && (at_target \|\| ticks_over_6))` | 1 Under way | The cart is still driving, busy with a character action, or the transporter is gone, so nothing is booked yet. |  | `gm_StartFilteredEntitySearch` `gm_FindRecordById` `he_ApplyTransportSpeedModifiers` | `he_StepTransportCart.c:104` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | he_StepTransportCart() | One call from state 1 of he_RunTransport. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `transport_found` | input | bool | 1 |  | gm_FindRecordById(+0xac) finds the transporter. Without it the stepper returns at once. |
| `idle` | input | bool | 0 |  | The transporter has a scene object and its +0x128 (running character action) is 0. |
| `at_target` | input | bool | 0 |  | The scene object is in d3_Universes and within tolerance 100.0 of the target position at +0xd8. |
| `ticks_over_6` | input | bool | 0 |  | Whether the journey has taken more than 6 travel ticks (record field +0xd4). A late cart is treated as arrived so it cannot get stuck. |
| `dest_warehouse` | input | bool | 0 |  | gm_IsWarehouse(destination). |
| `moved_in` | output | bool | 0 |  | cm_RequestMoveObjekt(destination, transit, transporter) was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StepTransportCart` | C source | RELOC | GOLDTL `0x0055d770` | [`he_StepTransportCart.c`](../../../../src/Develop/DieGildeAddOn/game/he_StepTransportCart.c) |

## Notes

- The stepper saves d3_CurrentContextIndex and restores it with d3_SelectSceneContext on every path after the transporter lookup.
