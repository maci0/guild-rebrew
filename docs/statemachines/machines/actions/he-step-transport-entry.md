# Transport stepper, entry into a Gebaeude (type 4)

Generated from [`data/actions/he-step-transport-entry.json`](../../data/actions/he-step-transport-entry.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Transport action (kind 0x0f)](he-run-transport.md) / [Transport travel tick dispatch by type](he-run-transport-travel-step.md)

Travel stepper that walks the transporter to the destination door, moves it into the building interior scene and requests state 3. While under way it restarts a stalled walk after more than 0x10 ticks.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-step-transport-entry)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 4 | `ev[0xd0]` |

Reviewed: a second reader compared every transition with the code.

![Transport stepper, entry into a Gebaeude (type 4)](../../svg/actions/he-step-transport-entry.svg)

```mermaid
stateDiagram-v2
    state "0 Not departed" as s0
    state "1 Under way" as s1
    state "Inside, state 3 requested" as s2
    [*] --> s0
    s0 --> s1: step [transport_found]
    s1 --> s2: step [transport_found && near_door]
    s1 --> s1: step [transport_found && stalled]
    s1 --> s1: step [!(transport_found && (near_door || stalled))]
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Not departed | `0` | initial | The transporter is still at the origin building. |  |
| 1 Under way | `1` | normal | The transporter is walking toward the door of the destination building. |  |
| Inside, state 3 requested |  | final | The transporter went inside the destination building and the transport action is told to continue with its arrival state. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Not departed | step | `transport_found` | 1 Under way | The transporter sets off toward the destination and is booked out of the origin building. |  | `gm_StartFilteredEntitySearch` `gm_FindRecordById` `he_ApplyTransportSpeedModifiers` `cm_SendCancelCharacterActions` `ch_StartMovement` `cm_RequestMoveObjekt` | `he_StepTransportEntry.c:86` |
| 1 | 1 Under way | step | `transport_found && near_door` | Inside, state 3 requested | The transporter reached the door: it steps into the building interior and the owner gets an arrival message. Moves the object into the destination, sends the character into the building universe, optionally walks it to a path cell of the interior, clears bit 0x40 of +0x13, posts the arrival message (code 0x609; text 0x1c3b, 0x1c3d, 0x1c3f, 0x1c43 or 0x1c44 chosen as in the carrier stepper) unless the trade panel shows the destination, transporter +0x20 bit 1 is set or record byte +0xf2 is nonzero, and calls cm_SendSetHE(3). |  | `gm_StartFilteredEntitySearch` `gm_FindRecordById` `he_ApplyTransportSpeedModifiers` `ch_IsEntityNearBuildingDoor` `cm_RequestMoveObjekt` `cm_RequestChrMoveToUniverse` `init_AllocateGebaeudeSceneSlot` `d3_SelectSceneContext` `he_PickRandomTransporterDummy` `d3sm_3D2SuperMap` `cm_RequestWalkOnPath` `cm_RequestChangeBits` `gm_IsWarehouse` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `cm_SendSetHE` | `he_StepTransportEntry.c:92` |
| 2 | 1 Under way | step | `transport_found && stalled` | 1 Under way | The transporter stopped walking without reaching the door, so it is sent on its way again. Restarts the walk and sets +0xd4 = 0. | `restarts++` | `ch_StartMovement` | `he_StepTransportEntry.c:222` |
| 3 | 1 Under way | step | `!(transport_found && (near_door \|\| stalled))` | 1 Under way | The transporter is still walking (or is gone), so nothing changes on this call. |  | `gm_StartFilteredEntitySearch` `gm_FindRecordById` `he_ApplyTransportSpeedModifiers` `ch_IsEntityNearBuildingDoor` | `he_StepTransportEntry.c:92` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | he_StepTransportEntry() | One call from state 1 of he_RunTransport. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `transport_found` | input | bool | 1 |  | gm_FindRecordById(+0xac) finds the transporter. Without it the stepper returns at once. |
| `near_door` | input | bool | 0 |  | ch_IsEntityNearBuildingDoor(transporter, destination). |
| `stalled` | input | bool | 0 |  | +0xd4 > 0x10 and the scene object has no running character action (+0x128 == 0). |
| `restarts` | output | int | 0 |  | Number of movement restarts. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StepTransportEntry` | C source | RELOC | GOLDTL `0x0055e4a0` | [`he_StepTransportEntry.c`](../../../../src/Develop/DieGildeAddOn/game/he_StepTransportEntry.c) |

## Notes

- GOLD 0x005562d0 is 3 bytes shorter than GOLDTL and GOLDDETL (1408 against 1411); the difference was not examined.
