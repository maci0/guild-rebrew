# Transport action (kind 0x0f)

Generated from [`data/actions/he-run-transport.json`](../../data/actions/he-run-transport.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Moves one transporter (cart or carrier) from an origin Gebaeude (building) to a destination. State 1 ticks a travel stepper chosen by the transport type at +0xc8 until it reports arrival, states 3 to 5 handle arrival, unloading and buying at a trade route stop, and -1 cleans up and frees the record. Kind 0x0f is HE_TRANSPORT (transport) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-transport)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 10 | 21 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Transport action (kind 0x0f)](../../svg/actions/he-run-transport.svg)

```mermaid
stateDiagram-v2
    state "0 Start" as s0
    state "1 Travel" as s1
    state "Travel tick result" as s2
    state "2 Arrival message" as s3
    state "3 Arrived" as s4
    state "4 Unload at stop" as s5
    state "5 Buy at stop" as s6
    state "-2 Interrupted" as s7
    state "-1 Cleanup" as s8
    state "Freed" as s9
    state "any state" as any_state
    [*] --> s0
    any_state --> s8: cancel
    any_state --> s7: abort
    s1 --> s3: enter-s2
    any_state --> s9: step [(!authority || cmd_done) && !transport_found]
    any_state --> s9: step [(!authority || cmd_done) && !refs_ok]
    s0 --> s1: step [authority && cmd_done]
    s1 --> s8: step [authority && cmd_done && due && move_status == 2]
    s1 --> s2: step [authority && cmd_done && due && move_status == 1]
    s2 --> s8: [ticks == 5 && lost_roll]
    s2 --> s4: [arrived]
    s2 --> s1
    s3 --> s4: step [(!authority || cmd_done) && move_status != 0]
    s4 --> s5: step [authority && cmd_done && on_route]
    s4 --> s8: step [authority && cmd_done && !on_route]
    s5 --> s6: step [authority && cmd_done]
    s6 --> s8: step [authority && cmd_done && !stop_found]
    s6 --> s8: step [authority && cmd_done && stop_open]
    s6 --> s6: step [authority && cmd_done]
    s7 --> s1: step [(!authority || cmd_done) && (resume_at == 1 || …]
    s7 --> s8: step [(!authority || cmd_done) && resume_at == 2]
    s8 --> s9: step [!authority || cmd_done]
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Start | `0` | initial | A transport order has just been created for a cart or carrier and has not started moving yet. Seeded by he_AllocTransport: due time = start time, +0xd0 = 0, +0xd4 = 0, +0xe8 = -1. |  |
| 1 Travel | `1` | normal | The transporter is travelling from the origin building toward the destination. One travel tick per call, re-due after 5 minutes. | [Transport travel tick dispatch by type](he-run-transport-travel-step.md) |
| Travel tick result |  | choice | Bookkeeping right after one travel tick: has the transporter arrived, was it lost on the road, or is it still under way. After the stepper returned and +0xd4 was incremented. | [Transport tick counter, loss roll and wear roll](he-run-transport-wear-check.md) |
| 2 Arrival message | `2` | normal | The transporter has reached the destination and the game announces the delivery there. Sends system message 4 for the destination and plays Karrenrumpeln_r when the player is looking at it. No writer of state 2 was found in the transport sources read for this machine. |  |
| 3 Arrived | `3` | normal | The transporter stands at the destination; the game decides whether this was a single delivery or a stop on a trade route. Requested by the travel steppers. |  |
| 4 Unload at stop | `4` | normal | Trade route stop: the transporter unloads the goods it carries for this town. |  |
| 5 Buy at stop | `5` | normal | Trade route stop: the transporter buys the goods for the next leg, waiting if the stop is closed. |  |
| -2 Interrupted | `-2` | normal | The journey was interrupted (for example the transporter was taken over or its action was broken off) and the game works out where the transporter is booked. Sets the action subject to the city entity and decides by +0xc4 where to resume. |  |
| -1 Cleanup | `-1` | normal | The transport is over, by success, loss or cancellation, and the transporter is released for other work. |  |
| Freed |  | final | The action record is released and the action no longer exists. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | cancel |  | -1 Cleanup | The transport is ended from outside or by one of its own steps. |  |  | `he_RunTransport:233` |
| 1 | any state | abort |  | -2 Interrupted | The transport is interrupted from outside while it is under way. |  |  | `he_RunTransport:218` |
| 2 | 1 Travel | enter-s2 |  | 2 Arrival message | Not reachable in the game: no code sets a transport record to state 2. Kept so the case 2 body can be simulated. |  |  | `he_RunTransport:150` |
| 3 | any state | step | `(!authority \|\| cmd_done) && !transport_found` | Freed | The cart or carrier no longer exists, so the transport order is dropped silently. Transporter record missing: free without the -1 cleanup. | `result = 2` | `gm_FindRecordById` `he_FreeAction` | `0x0055eade` |
| 4 | any state | step | `(!authority \|\| cmd_done) && !refs_ok` | Freed | The origin, the destination or one of the two special transit buildings is gone, so the transport is ended and cleaned up. A referenced Gebaeude is missing: action_state is set to -1 and the -1 case runs in the same call. | `result = 1` | `gm_QueryEntities` `gm_RandomMod` `gm_ChangeObjektZustand` `d2_CloseWindow` `he_FreeAction` | `0x0055eac4` |
| 5 | 0 Start | step | `authority && cmd_done` | 1 Travel | The transport order becomes active one moment after it was created. +0xe8 = -1, due 1 second later, cm_SendSetHE(action_state + 1). | `ticks = 0` | `gm_AddTime` `cm_SendSetHE` | `0x0055eafa` |
| 6 | 1 Travel | step | `authority && cmd_done && due && move_status == 2` | -1 Cleanup | The command that booked the transporter out of a building was rejected, so the transport is abandoned. The move command at +0xec failed: cm_SendSetHE(-1). |  | `cm_GetCommandStatus` `cm_SendSetHE` | `0x0055eb92` |
| 7 | 1 Travel | step | `authority && cmd_done && due && move_status == 1` | Travel tick result | One travel tick: the stepper for this kind of transport moves the journey forward and the tick counter goes up. +0xec = -1, call the stepper for type +0xc8, +0xd4++, +0x60 = now, due = now + 5 minutes. | `ticks++` | `he_StepTransportCart` `he_StepTransportCarrier` `he_TransportStadtStadt` `he_StepTransportEntry` `gm_AddTime` | `0x0055eb98` |
| 8 | Travel tick result | automatic | `ticks == 5 && lost_roll` | -1 Cleanup | Bad luck on the road: the transporter is destroyed and its owner gets a message about the loss. Transporter lost on tick 5: message 0x1c46 to the owner, cm_SendKillTransporter, cm_SendSetHE(-1). This is sent after any state 3 request of the stepper. |  | `gm_ResolveEntityById` `gm_RandomMod` `he_PostEntityMessage` `cm_SendKillTransporter` `cm_SendSetHE` | `0x0055ec5a` |
| 9 | Travel tick result | automatic | `arrived` | 3 Arrived | The stepper reported that the transporter reached the destination. A stepper called cm_SendSetHE(3). |  |  | `he_StepTransportCart:129` |
| 10 | Travel tick result | automatic |  | 1 Travel | The transporter is still on the road and the next tick is scheduled. Still under way. The wear roll on +0xf1 runs here once ticks >= 5. |  |  | `0x0055ed06` |
| 11 | 2 Arrival message | step | `(!authority \|\| cmd_done) && move_status != 0` | 3 Arrived | The destination is told that a delivery arrived, and a player looking at that building hears the cart rumble in. The authority test here is `(flags == 0) & 2`, which is never true, so state 2 runs without authority. Native code at 0x0055ee8c confirms it (sete dl, test dl, 2). |  | `gm_StartFilteredEntitySearch` `cm_RequestSysMessage` `sb_PlayVoice` `cm_SendSetHE` | `0x0055ee9f` |
| 12 | 3 Arrived | step | `authority && cmd_done && on_route` | 4 Unload at stop | The transporter belongs to a trade route, so it goes on to unload and buy at this stop. |  | `cm_SendSetHE` | `0x0055ef99` |
| 13 | 3 Arrived | step | `authority && cmd_done && !on_route` | -1 Cleanup | A single delivery is complete and the transport ends. |  | `cm_SendSetHE` | `0x0055f11e` |
| 14 | 4 Unload at stop | step | `authority && cmd_done` | 5 Buy at stop | The transporter sells or drops its cargo at the stop. Unloads with the town index of the destination (byte +0x65 when the destination record type is 'G', else the active town). |  | `he_UnloadTransportCargoAtStop` `cm_SendSetHE` | `0x0055efef` |
| 15 | 5 Buy at stop | step | `authority && cmd_done && !stop_found` | -1 Cleanup | The trade route no longer has a valid next stop, so the transport ends. |  | `gm_GetChainNodeAtIndex` `gm_SearchTable67` `cm_SendSetHE` | `0x0055f02c` |
| 16 | 5 Buy at stop | step | `authority && cmd_done && stop_open` | -1 Cleanup | The stop is open: the transporter buys its next cargo and this transport ends; the route continues with a new transport. Buys the next cargo, then cm_SendSetHE(-1). |  | `gm_IsGebaeudeOpen` `he_BuyTransportCargoAtStop` `cm_SendSetHE` | `0x0055f076` |
| 17 | 5 Buy at stop | step | `authority && cmd_done` | 5 Buy at stop | The stop is closed, so the transporter waits and tries again later. Stop closed: due = now + 15 minutes, try again. |  | `gm_AddTime` | `0x0055f097` |
| 18 | -2 Interrupted | step | `(!authority \|\| cmd_done) && (resume_at == 1 \|\| resume_at == 3)` | 1 Travel | The transporter is still at the origin or in transit, so the journey resumes. +0xc4 is the transit Gebaeude or the origin: cm_SendSetHE(1). |  | `he_SetActionSubject` `cm_SendSetHE` | `0x0055f0fc` |
| 19 | -2 Interrupted | step | `(!authority \|\| cmd_done) && resume_at == 2` | -1 Cleanup | The transporter is already booked into the destination, so the transport simply ends. +0xc4 is the destination: cm_SendSetHE(-1). |  | `he_SetActionSubject` `cm_SendSetHE` | `0x0055f11d` |
| 20 | -1 Cleanup | step | `!authority \|\| cmd_done` | Freed | Final cleanup: the transporter is marked free again and may take slight damage from the broken journey. With authority and a transporter found by gm_QueryEntities(0, 2, 7, 1, +0xac): gm_RandomMod(100) > 0x4b damages it by -2, the window at +0xe8 is closed. The transporter's +0x24 is cleared and bit 0x40 of +0x13 removed. The record is freed in every branch. | `result = 1` | `gm_QueryEntities` `gm_RandomMod` `gm_ChangeObjektZustand` `d2_CloseWindow` `he_FreeAction` | `0x0055f14b` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | Run handler call | One call of the Run function for this action record, made when the due time at +0x52 is reached. |
| `cancel` | action_state := -1 | An outside writer (cm_SendSetHE(-1) or a cancel command) sets action_state to -1. |
| `abort` | action_state := -2 | An outside writer sets action_state to -2 (abort request). |
| `enter-s2` | action_state := 2 | No game code raises this. cm_SendSetHE call sites and direct +0x70 stores were searched; none writes 2 into a kind 0x0f record. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `authority` | input | bool | 1 |  | flags & 2 at +0x78. Every state body except 2 and -2 does nothing without it. |
| `cmd_done` | input | bool | 1 |  | pending_command_id (+0x84) is -1 or cm_GetCommandStatus reports it finished. Only tested when authority is set. |
| `refs_ok` | input | bool | 1 |  | The transit Gebaeude (type 0x44), the type 0x45 Gebaeude, the origin (+0xb0) and the destination (+0xb4) all resolve. |
| `transport_found` | input | bool | 1 |  | gm_FindRecordById(+0xac) finds the transporter object. |
| `due` | input | bool | 1 |  | gm_CompareGameTime(+0x52, gm_GameTime) < 0, the due time has passed. |
| `move_status` | input | int | 1 | 0 = pending, 1 = finished or none (+0xec == -1), 2 = failed | Status of the move command stored at +0xec. |
| `arrived` | input | bool | 0 |  | The travel stepper called in this tick requested state 3 (see he-run-transport-travel-step). |
| `lost_roll` | input | bool | 0 |  | gm_RandomMod(0x1e) > byte +0x12 of the transporter, evaluated only on tick 5. |
| `on_route` | input | bool | 0 |  | Byte +0xf2 is nonzero: the transport belongs to a trade route and continues with unload and buy. |
| `stop_found` | input | bool | 1 |  | The current route node and its Gebaeude resolve (gm_GetChainNodeAtIndex, gm_SearchTable67). |
| `stop_open` | input | bool | 1 |  | gm_IsGebaeudeOpen for the route stop. |
| `resume_at` | input | int | 1 | 0 = none of them, 1 = transit Gebaeude, 2 = destination, 3 = origin | Which Gebaeude id +0xc4 equals when -2 is handled. |
| `ticks` | internal | int | 0 |  | +0xd4, travel ticks counted in state 1. he_AllocTransport seeds 0. |
| `result` | output | int | 0 | 0 = running, 1 = freed after -1 cleanup, 2 = freed because the transporter is gone | How the action ended. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunTransport` | native disassembly | RELOC | GOLDTL `0x0055ea30` | [`he_RunTransport.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunTransport.c) |
| `he_AllocTransport` | C source | RELOC | GOLDTL `0x0055d0d0` | [`he_AllocTransport.c`](../../../../src/Develop/DieGildeAddOn/game/he_AllocTransport.c) |
| `he_StepTransportCart` | C source | RELOC | GOLDTL `0x0055d770` | [`he_StepTransportCart.c`](../../../../src/Develop/DieGildeAddOn/game/he_StepTransportCart.c) |

## Sub-machines

- [Transport tick counter, loss roll and wear roll](he-run-transport-wear-check.md): After each travel tick he_RunTransport increments the counter at +0xd4. On tick 5 the transporter can be lost. From tick 5 on, a one-time roll stored in byte +0xf1 decides whether the transporter takes 10 points of condition damage. Kind 0x0f is HE_TRANSPORT (transport) in he_ActionNames.
- [Transport travel tick dispatch by type](he-run-transport-travel-step.md): Inside state 1 of the transport action each due tick calls one travel stepper selected by the transport type stored at +0xc8. Any other type only reports an error text. Kind 0x0f is HE_TRANSPORT (transport) in he_ActionNames.

## Notes

- The whole control flow was compared with the native code at 0x0055ea30 (jump table at 0x0055f1c4, index action_state + 2) and agrees with the C body; transitions carry native addresses.
- No code that requests state 2 was found in he_RunTransport, the four steppers or he_AllocTransport. The steppers go from 1 straight to 3.
- Nothing in GOLDTL sets a transport record to state 2, so s2 is dead code. Checked: the 277 call sites of cm_SendSetHE (0x004c5620) by containing function, every literal `action_state = 2` or `+0x70 = 2` store in src/, and the two calls that pass a variable state (gm_HandleGegenspionage:31 resends the current state of a kind 0x18 record, he_RedirectStreifeSelection:99 that of its own patrol record). The kind 0x0f writers (cm_CompleteAction0x0f, gm_SabotageHandlungShipment, the trade panels, he_RunUeberfall) only write -1, he_RunTransport:51 adds 1 only in case 0, and the steppers request 3. The 'enter-s2' event is kept so the case 2 body (he_RunTransport:150) can still be simulated.
- In state -2 with +0xc4 equal to none of the three ids the function returns without a state change.
- he_RunTransport: GOLD 0x00556850, GOLDDE 0x00556600, GOLDTL 0x0055ea30 and GOLDDETL 0x00544c40. The GOLD function at 0x00556850 was not used as evidence.
- he_AllocTransport (handler pair registered for kind 0x0f in he_RegisterActionHandlers:12) frees the record at once when origin, transporter or destination do not resolve. Only its seeding of +0x52, +0xd0, +0xd4 and +0xe8 was used here; its route selection logic is not modeled.
