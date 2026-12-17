# Transport travel tick dispatch by type

Generated from [`data/actions/he-run-transport-travel-step.json`](../../data/actions/he-run-transport-travel-step.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Transport action (kind 0x0f)](he-run-transport.md)

Inside state 1 of the transport action each due tick calls one travel stepper selected by the transport type stored at +0xc8. Any other type only reports an error text. Kind 0x0f is HE_TRANSPORT (transport) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-transport-travel-step)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 6 | 10 | `((HE_ACTION_RECORD*) action)->f_c8.s32` |

Reviewed: a second reader compared every transition with the code.

![Transport travel tick dispatch by type](../../svg/actions/he-run-transport-travel-step.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Select stepper" as s0
    state "2 Cart" as s1
    state "1 Carrier" as s2
    state "3 Stadt to Stadt" as s3
    state "4 Entry" as s4
    state "Invalid type" as s5
    [*] --> s0
    s0 --> s1: tick [travel_type == 2]
    s0 --> s2: tick [travel_type == 1]
    s0 --> s3: tick [travel_type == 3]
    s0 --> s4: tick [travel_type == 4]
    s0 --> s5: tick
    s1 --> s0: return
    s2 --> s0: return
    s3 --> s0: return
    s4 --> s0: return
    s5 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Select stepper |  | initial | The transport action is about to advance the journey and picks the routine that fits the kind of transport. |  |
| 2 Cart | `2` | normal | A cart drives through the town to the destination. | [Transport stepper, cart (type 2)](he-step-transport-cart.md) |
| 1 Carrier | `1` | normal | A carrier walks the goods to the destination on foot. | [Transport stepper, carrier (type 1)](he-step-transport-carrier.md) |
| 3 Stadt to Stadt | `3` | normal | A transport between two towns, which passes through the off-map transit building. | [Transport stepper, Stadt to Stadt (type 3)](he-transport-stadt-stadt.md) |
| 4 Entry | `4` | normal | A transporter that walks into the destination building and continues inside it. | [Transport stepper, entry into a Gebaeude (type 4)](he-step-transport-entry.md) |
| Invalid type |  | normal | The transport has an unknown kind; nothing moves and only a developer error text is reported. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Select stepper | tick | `travel_type == 2` | 2 Cart | The transport is a cart, so the cart routine advances it. |  | `he_StepTransportCart` | `0x0055eba8` |
| 1 | Select stepper | tick | `travel_type == 1` | 1 Carrier | The transport is a carrier on foot, so the carrier routine advances it. |  | `he_StepTransportCarrier` | `0x0055ebb5` |
| 2 | Select stepper | tick | `travel_type == 3` | 3 Stadt to Stadt | The transport runs between towns, so the town to town routine advances it. |  | `he_TransportStadtStadt` | `0x0055ebc2` |
| 3 | Select stepper | tick | `travel_type == 4` | 4 Entry | The transport ends inside a building, so the entry routine advances it. |  | `he_StepTransportEntry` | `0x0055ebcf` |
| 4 | Select stepper | tick |  | Invalid type | No routine exists for this kind of transport; the game reports an internal error. | `error_reported = 1` | `ReportClientMessage` | `0x0055ebdc` |
| 5 | 2 Cart | return |  | Select stepper | The cart routine is done for this tick. |  |  | `0x0055ebe6` |
| 6 | 1 Carrier | return |  | Select stepper | The carrier routine is done for this tick. |  |  | `0x0055ebe6` |
| 7 | 3 Stadt to Stadt | return |  | Select stepper | The town to town routine is done for this tick. |  |  | `0x0055ebe6` |
| 8 | 4 Entry | return |  | Select stepper | The entry routine is done for this tick. |  |  | `0x0055ebe6` |
| 9 | Invalid type | return |  | Select stepper | After the error report the tick continues as if a stepper had run. |  |  | `0x0055ebe6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | State 1 tick | he_RunTransport reached the dispatch in case 1. |
| `return` | Stepper returns | The chosen stepper has done its work for this tick and control goes back to the transport action. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `travel_type` | input | int | 2 | 1 = carrier, 2 = cart, 3 = Stadt to Stadt (city to city), 4 = entry into a Gebaeude | What kind of transport is travelling (record field +0xc8). It selects the routine that moves it this tick. |
| `error_reported` | output | bool | 0 |  | ReportClientMessage("he_RunTransport: invalid type!") was called. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunTransport` | native disassembly | NEAR_MATCHING | GOLDTL `0x0055ea30` | [`he_RunTransport.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunTransport.c) |

## Sub-machines

- [Transport stepper, carrier (type 1)](he-step-transport-carrier.md): Travel stepper for carriers on foot. The departed flag at +0xd0 splits it into a departure call and polling until the carrier stands at the destination door, then it moves the object in, posts the arrival message and requests state 3.
- [Transport stepper, cart (type 2)](he-step-transport-cart.md): Travel stepper for carts. The departed flag at +0xd0 splits it into a departure call and arrival polling. On arrival it moves the cart object into the destination, posts the arrival message and requests state 3 of the transport action.
- [Transport stepper, entry into a Gebaeude (type 4)](he-step-transport-entry.md): Travel stepper that walks the transporter to the destination door, moves it into the building interior scene and requests state 3. While under way it restarts a stalled walk after more than 0x10 ticks.
- [Transport stepper, Stadt to Stadt (type 3)](he-transport-stadt-stadt.md): Travel stepper for transports between towns. +0xc4 holds the id of the Gebaeude the transporter is currently booked in: origin, then the transit Gebaeude (type 0x44), then the destination. Arrival requests state 3 of the transport action.

## Notes

- +0xc8 is written by the create handler he_AllocTransport.c:159-172 (RELOC, GOLDTL 0x0055d0d0) and by no stepper (he_StepTransportCart, he_StepTransportCarrier, he_TransportStadtStadt, he_StepTransportEntry and he_RunTransport have no write to it). The value depends on whether the start and the goal pass gm_CheckEntityType (building prototype category 0xb, 0xc, 0xd, 0x10, 0x1c, 0x1d or 0x1f): only the start 2, only the goal 1, neither 3, both 4; with both and start == goal the record is freed with "he_AllocTransport(): Start and goal are the same!". Type 0 and 5 never occur, so the invalid branch is not reachable from a created record.
