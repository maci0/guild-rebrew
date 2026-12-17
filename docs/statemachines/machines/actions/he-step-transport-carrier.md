# Transport stepper, carrier (type 1)

Generated from [`data/actions/he-step-transport-carrier.json`](../../data/actions/he-step-transport-carrier.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Transport action (kind 0x0f)](he-run-transport.md) / [Transport travel tick dispatch by type](he-run-transport-travel-step.md)

Travel stepper for carriers on foot. The departed flag at +0xd0 splits it into a departure call and polling until the carrier stands at the destination door, then it moves the object in, posts the arrival message and requests state 3.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-step-transport-carrier)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 3 | `e[0xd0]` |

Reviewed: a second reader compared every transition with the code.

![Transport stepper, carrier (type 1)](../../svg/actions/he-step-transport-carrier.svg)

```mermaid
stateDiagram-v2
    state "0 Not departed" as s0
    state "1 Under way" as s1
    state "Arrived, state 3 requested" as s2
    [*] --> s0
    s0 --> s1: step [transport_found]
    s1 --> s2: step [transport_found && near_door]
    s1 --> s1: step [!(transport_found && near_door)]
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Not departed | `0` | initial | The carrier is still at the origin building. |  |
| 1 Under way | `1` | normal | The carrier is walking toward the destination with the goods. |  |
| Arrived, state 3 requested |  | final | The carrier reached the destination door and the transport action is told to continue with its arrival state. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Not departed | step | `transport_found` | 1 Under way | The carrier picks up the load and sets off on foot. Unless the origin is a warehouse: character action 0x38 (fade in or out, not the Gelage action of the same number) with argument 1 and the move of the object from the origin into the transit Gebaeude. | `carry_started = !origin_warehouse` | `gm_StartFilteredEntitySearch` `gm_FindRecordById` `he_ApplyTransportSpeedModifiers` `cm_SendCancelCharacterActions` `gm_IsWarehouse` `cm_SendCreateAction0x38` `ch_StartMovement` `cm_RequestMoveObjekt` | `he_StepTransportCarrier.c:76` |
| 1 | 1 Under way | step | `transport_found && near_door` | Arrived, state 3 requested | The carrier stands at the destination door: the goods are booked in and the owner gets an arrival message that names the place. Moves the object from transit into the destination. Text 0x1c3b when the destination type is 0x47, 0x1c3d when the origin type is 0x47, else 0x1c3f (or 0x1c43 / 0x1c44 with code 0x608 for prototype categories 0x1d and 0x1f). Sound tags: _NACHRICHTEN_HS_60 for destination type 0x47, _59 for origin type 0x47, else _58, _57 or _56 for destination types 0x1e, 0x1f and 0x20. The message box is shown only when the trade panel does not show the destination, transporter +0x20 bit 1 is clear and record byte +0xf2 is 0. Ends with cm_SendSetHE(3). |  | `gm_StartFilteredEntitySearch` `gm_FindRecordById` `he_ApplyTransportSpeedModifiers` `ch_IsEntityNearBuildingDoor` `cm_RequestMoveObjekt` `gm_IsWarehouse` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `cm_SendSetHE` | `he_StepTransportCarrier.c:88` |
| 2 | 1 Under way | step | `!(transport_found && near_door)` | 1 Under way | The carrier is still walking (or the transporter is gone), so nothing is booked yet; the speed modifiers are applied again when the transporter exists. |  | `gm_StartFilteredEntitySearch` `gm_FindRecordById` `he_ApplyTransportSpeedModifiers` `ch_IsEntityNearBuildingDoor` | `he_StepTransportCarrier.c:88` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | he_StepTransportCarrier() | One call from state 1 of he_RunTransport. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `transport_found` | input | bool | 1 |  | gm_FindRecordById(+0xac) finds the transporter. Without it the stepper returns at once. |
| `origin_warehouse` | input | bool | 0 |  | gm_IsWarehouse(origin). |
| `near_door` | input | bool | 0 |  | ch_IsEntityNearBuildingDoor(transporter, destination). |
| `carry_started` | output | bool | 0 |  | cm_SendCreateAction0x38(transporter, 1) was sent on departure. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StepTransportCarrier` | C source | RELOC | GOLDTL `0x0055dab0` | [`he_StepTransportCarrier.c`](../../../../src/Develop/DieGildeAddOn/game/he_StepTransportCarrier.c) |
