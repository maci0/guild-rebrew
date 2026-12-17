# Transport stepper, Stadt to Stadt (type 3)

Generated from [`data/actions/he-transport-stadt-stadt.json`](../../data/actions/he-transport-stadt-stadt.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Transport action (kind 0x0f)](he-run-transport.md) / [Transport travel tick dispatch by type](he-run-transport-travel-step.md)

Travel stepper for transports between towns. +0xc4 holds the id of the Gebaeude the transporter is currently booked in: origin, then the transit Gebaeude (type 0x44), then the destination. Arrival requests state 3 of the transport action.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-transport-stadt-stadt)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 4 | `((HE_ACTION_RECORD*) transportEvent)->f_c4.s32` |

Reviewed: a second reader compared every transition with the code.

![Transport stepper, Stadt to Stadt (type 3)](../../svg/actions/he-transport-stadt-stadt.svg)

```mermaid
stateDiagram-v2
    state "+0xc4 = origin id, not departed" as s0
    state "+0xc4 = transit Gebaeude id" as s1
    state "+0xc4 = destination id, state 3 requested" as s2
    [*] --> s0
    s0 --> s1: step [transporter_found]
    s0 --> s1: step
    s1 --> s2: step [transporter_found && !busy && (near_target || t…]
    s1 --> s1: step [!(transporter_found && !busy && (near_target ||…]
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| +0xc4 = origin id, not departed |  | initial | The transporter is still booked in the origin building and has not left for the other town. Entry condition at 0x0055dfdd: +0xc4 equals the origin id and +0xd0 is 0. |  |
| +0xc4 = transit Gebaeude id |  | normal | The transporter is on the road between the towns, booked into the off-map transit building. |  |
| +0xc4 = destination id, state 3 requested |  | final | The transporter reached the destination and the transport action is told to continue with its arrival state. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | +0xc4 = origin id, not departed | step | `transporter_found` | +0xc4 = transit Gebaeude id | The transporter leaves for the other town: it walks toward a loading spot of the destination and is booked into the transit building. Target = a random transporter dummy of the destination (or the destination itself), stored at +0xd8..+0xe0. Sends the walk on the path grid. Unless the origin is a warehouse: character action 0x38 (fade in or out, not the Gelage action of the same number) with argument 1 and the move into the transit Gebaeude (+0xec). Then +0xc4 = transit id. | `departed = 1` | `gm_StartFilteredEntitySearch` `d3_SelectSceneContext` `he_PickRandomTransporterDummy` `d3_TransformPoint` `gm_IsWarehouse` `gm_QueryEntities` `gm_FindRecordById` `he_ApplyTransportSpeedModifiers` `d3sm_GetObjectSuperMap` `d3sm_3D2SuperMap` `cm_SendCreateAction0x38` `cm_RequestWalkOnPath` `cm_RequestMoveObjekt` | `0x0055e0ac` |
| 1 | +0xc4 = origin id, not departed | step |  | +0xc4 = transit Gebaeude id | The transporter cannot be found, but the transport is still marked as in transit so the next ticks keep looking for it. Transporter not found: +0xd0 stays 0 but +0xc4 is still set to the transit id. |  | `gm_StartFilteredEntitySearch` `d3_SelectSceneContext` `he_PickRandomTransporterDummy` `d3_TransformPoint` `gm_IsWarehouse` `gm_FindRecordById` `gm_QueryEntities` | `0x0055e1a7` |
| 2 | +0xc4 = transit Gebaeude id | step | `transporter_found && !busy && (near_target \|\| ticks_over_6)` | +0xc4 = destination id, state 3 requested | The transporter stopped near its target (or took too long): it is booked into the destination and the owner gets an arrival message. Clears bit 0x40 of +0x13. Unless the destination is a warehouse: character action 0x38 (fade in or out, not the Gelage action of the same number) with argument 0 and the move from transit into the destination. Text 0x1c43 (warehouse) or 0x1c44, message box code 0x608 under the same display conditions as the cart stepper. +0xc4 = +0xb4, cm_SendSetHE(3). When ticks_over_6 forced the arrival and the position is not within 100.0, a diagnostic string is formatted and not shown. |  | `gm_StartFilteredEntitySearch` `gm_QueryEntities` `he_ApplyTransportSpeedModifiers` `CompareVector3WithinTolerance` `cm_RequestChangeBits` `gm_IsWarehouse` `cm_SendCreateAction0x38` `cm_RequestMoveObjekt` `io_FormatTextBuffer` `gm_FindBuildingPrimarySlot` `he_MessageBoxQuickjump` `cm_SendSetHE` | `0x0055e404` |
| 3 | +0xc4 = transit Gebaeude id | step | `!(transporter_found && !busy && (near_target \|\| ticks_over_6))` | +0xc4 = transit Gebaeude id | The transporter is still on the road, busy with a character action, or cannot be found, so the transport keeps waiting. A found transporter gets its speed modifiers applied again. |  | `gm_StartFilteredEntitySearch` `gm_QueryEntities` `he_ApplyTransportSpeedModifiers` `CompareVector3WithinTolerance` | `0x0055e246` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | he_TransportStadtStadt() | One call from state 1 of he_RunTransport. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `transporter_found` | input | bool | 1 |  | The transporter object is found (in the origin or transit object list, by id, or by gm_QueryEntities(0, 2, 7, 1, id)). |
| `origin_warehouse` | input | bool | 0 |  | gm_IsWarehouse(origin). |
| `busy` | input | bool | 1 |  | The transporter scene object has a running character action (+0x128 != 0). |
| `near_target` | input | bool | 0 |  | Within tolerance 300.0 of the target position at +0xd8. |
| `ticks_over_6` | input | bool | 0 |  | Whether the journey has taken more than 6 travel ticks (record field +0xd4). A late transporter is treated as arrived so it cannot get stuck. |
| `departed` | internal | bool | 0 |  | Whether the transporter has left its origin town (record byte +0xd0). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_TransportStadtStadt` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0055df80` | [`he_TransportStadtStadt.c`](../../../../src/Develop/DieGildeAddOn/game/he_TransportStadtStadt.c) |

## Notes

- SIZE_MISMATCH in all three editions (GOLD 0x00555db0, GOLDTL 0x0055df80, GOLDDETL 0x00544190). The branch structure was read from GOLDTL native code and agrees with the C body.
- While in transit, a running character action whose byte +9 is '-' copies its target position (+0x134..+0x13c) into +0xd8..+0xe0 before the busy test (0x0055e214).
- Any other value of +0xc4 makes the function return without effect (0x0055e1ba).
