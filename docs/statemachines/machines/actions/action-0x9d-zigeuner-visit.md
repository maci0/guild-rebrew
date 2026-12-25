# Action 0x9d Zigeuner service

Generated from [`data/actions/action-0x9d-zigeuner-visit.json`](../../data/actions/action-0x9d-zigeuner-visit.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs kind 0x9d, registered by he_RegisterZigeunerHandlers (Zigeuner: the travelling fortune teller of the add-on). Creation records crime 0x1c against the target (+0xb0). The first dispatch delivers the chosen service (+0xac) with he_DispatchZigeunerEvent, the second, next day between 6:05 and 6:50, runs he_ChargeOrCurseZigeuner and ends the action.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x9d-zigeuner-visit)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 12 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x9d Zigeuner service](../../svg/actions/action-0x9d-zigeuner-visit.svg)

```mermaid
stateDiagram-v2
    state "Being created" as s0
    state "0 Service pending" as s1
    state "1 Settlement pending" as s2
    state "-1 Finished or cancelled" as s3
    state "-2 Owner invalid" as s4
    state "Freed" as s5
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create [replica]
    s0 --> s3: create [!target_found]
    s0 --> s1: create
    s1 --> s1: tick [replica || !cmd_done]
    s2 --> s2: tick [replica || !cmd_done]
    s1 --> s3: tick [!target_found]
    s2 --> s3: tick [!target_found]
    s1 --> s2: tick
    s2 --> s3: tick
    any_state --> s4: cancel
    s3 --> s5: tick
    s4 --> s5: tick
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Being created |  | initial | The request for this action was accepted and its create handler is about to run once. |  |
| 0 Service pending | `0` | normal | The customer has asked the Zigeuner (fortune teller) for a service and the offence is on record. The service itself has not been delivered yet. | [Zigeuner effect dispatch (he_DispatchZigeunerEvent)](action-zigeuner-event-dispatch.md) |
| 1 Settlement pending | `1` | normal | The service has been delivered and the customer must settle for it the next morning. due_time = next day, 6:00 plus 5 + 15 * gm_RandomMod(4) minutes. |  |
| -1 Finished or cancelled | `-1` | normal | The visit is settled, or the target was gone. Set through cm_SendSetHE(-1). The next dispatch frees the record. |  |
| -2 Owner invalid | `-2` | normal | The customer no longer exists, so the visit ends without settlement. Set by he_CancelInvalidBuildingAction. |  |
| Freed |  | final | The visit to the Zigeuner (fortune teller) is over. he_FreeAction cleared the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Being created | create | `replica` | 0 Service pending | This peer only mirrors the action. It waits for the driving peer to announce the next state. |  |  | `he_StartAction0x9d:7` |
| 1 | Being created | create | `!target_found` | -1 Finished or cancelled | The person the service is aimed at does not exist. Nothing is delivered. |  | `cm_SendSetHE` | `he_StartAction0x9d:14` |
| 2 | Being created | create |  | 0 Service pending | The service is booked. Buying it counts as offence 0x1c by the customer against the target. |  | `gm_TryRecordCrime` `cm_SendSetHE` | `he_StartAction0x9d:24` |
| 3 | 0 Service pending | tick | `replica \|\| !cmd_done` | 0 Service pending | Either this peer only mirrors the action, or the last state change is still on its way through the network. Nothing happens. |  |  | `he_RunAction0x9d:7` |
| 4 | 1 Settlement pending | tick | `replica \|\| !cmd_done` | 1 Settlement pending | Either this peer only mirrors the action, or the last state change is still on its way through the network. Nothing happens. |  |  | `he_RunAction0x9d:7` |
| 5 | 0 Service pending | tick | `!target_found` | -1 Finished or cancelled | The target person no longer exists. The action ends without further effect. |  | `cm_SendSetHE` | `he_RunAction0x9d:19` |
| 6 | 1 Settlement pending | tick | `!target_found` | -1 Finished or cancelled | The target person no longer exists. The action ends without further effect. |  | `cm_SendSetHE` | `he_RunAction0x9d:19` |
| 7 | 0 Service pending | tick |  | 1 Settlement pending | The Zigeuner delivers the chosen service to the customer and target. The bill comes tomorrow morning. | `served = 1` | `he_DispatchZigeunerEvent` `gm_AddTime` `gm_RandomMod` `cm_SendSetHE` | `he_RunAction0x9d:29` |
| 8 | 1 Settlement pending | tick |  | -1 Finished or cancelled | The morning after: the customer is charged or, depending on he_ChargeOrCurseZigeuner, cursed. The visit is over. | `settled = 1` | `he_ChargeOrCurseZigeuner` `cm_SendSetHE` | `he_RunAction0x9d:33` |
| 9 | any state | cancel |  | -2 Owner invalid | The owner of this action no longer exists or its entity slot was reused. The framework marks the action as cancelled so the handler can clean up. Kind 0x9d is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 10 | -1 Finished or cancelled | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `he_RunAction0x9d:38` |
| 11 | -2 Owner invalid | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `he_RunAction0x9d:38` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartAction0x9d | Create handler, run once by he_CreateEventFromRequest. |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |
| `cancel` | he_CancelInvalidBuildingAction | The owner entity slot no longer matches the record or is empty: the framework writes action_state = -2 and due_time = now before the next dispatch. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `replica` | input | bool | 0 |  | flags & 4 (+0x78): this peer holds a replica and does not drive the action. |
| `cmd_done` | input | bool | 1 |  | cm_GetCommandStatus(pending_command_id) != 0, or no command pending. |
| `target_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xb0) != 0 and the owner slot is in use. |
| `served` | output | bool | 0 |  | 1 after he_DispatchZigeunerEvent. |
| `settled` | output | bool | 0 |  | 1 after he_ChargeOrCurseZigeuner. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAction0x9d` | C source | RELOC | GOLDTL `0x0057bd80` | [`he_RunAction0x9d.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAction0x9d.c) |
| `he_StartAction0x9d` | C source | RELOC | GOLDTL `0x0057bcb0` | [`he_StartAction0x9d.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAction0x9d.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Sub-machines

- [Zigeuner effect dispatch (he_DispatchZigeunerEvent)](action-zigeuner-event-dispatch.md): Routes the effect number of a Zigeuner (gypsy) service to one of six effect functions. Called when a Zigeuner visit action delivers its service and when a charge or curse is applied directly. Every effect posts its line inside text 0x41dc "You have been cursed!" to the target, or 0x41dd "A curse falls back on you! The spirits are enraged because you cannot pay the tribute ..." when actor and target are the same (he_ChargeOrCurseZigeuner:30 passes the payer as both).

## Notes

- he_DispatchZigeunerEvent(owner, target, +0xac) is detailed in action-zigeuner-event-dispatch. he_ChargeOrCurseZigeuner(owner, +0xac) takes 2 to 7 points (by level) from the owner's +0x194 with gm_ModifyHealth and posts text 0x41db; when the owner has fewer points it calls he_DispatchZigeunerEvent(owner, owner, level), so the curse falls on the customer.
