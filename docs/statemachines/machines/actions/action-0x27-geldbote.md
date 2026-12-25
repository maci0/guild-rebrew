# Action 0x27 (HE_GELDBOTE) money messenger

Generated from [`data/actions/action-0x27-geldbote.json`](../../data/actions/action-0x27-geldbote.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs kind 0x27, named HE_GELDBOTE (money messenger). The create handler schedules it 24 hours ahead. The single dispatch tells the owner (text 0x190b) and books the amount at +0xb4 for the town at +0xb0 with cm_SendSellObjekt, then frees the record.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x27-geldbote)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 4 | 6 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x27 (HE_GELDBOTE) money messenger](../../svg/actions/action-0x27-geldbote.svg)

```mermaid
stateDiagram-v2
    state "Being created" as s0
    state "0 In transit" as s1
    state "-2 Owner invalid" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s1: create [building_found]
    s0 --> s3: create
    s1 --> s3: tick [building_found]
    s1 --> s3: tick
    s1 --> s2: cancel
    s2 --> s3: tick
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Being created |  | initial | Inside he_CreateEventFromRequest, action_state = 0. |  |
| 0 In transit | `0` | normal | The messenger is on the road with the money and arrives one day after leaving. due_time = creation + 24 hours with the minute field +0x58 set to 0, so it is due at the start of that hour. |  |
| -2 Owner invalid | `-2` | normal | The character who should get the money no longer exists, so nothing is delivered. Set by he_CancelInvalidBuildingAction. |  |
| Freed |  | final | The messenger has delivered the money, or the delivery was dropped. he_FreeAction cleared the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Being created | create | `building_found` | 0 In transit | The messenger sets off. The money will arrive in 24 hours. |  | `gm_GetBuildingTechEffect` `gm_AddTime` | `he_StartAction0x27:8` |
| 1 | Being created | create |  | Freed | The building that should receive the money does not exist, so no messenger is sent. |  | `he_FreeAction` | `he_StartAction0x27:13` |
| 2 | 0 In transit | tick | `building_found` | Freed | The messenger arrives: the owner reads how much money came from which town and the amount is booked. | `delivered = 1` | `io_FormatTextBuffer` `he_PostEntityMessage` `cm_SendSellObjekt` `he_FreeAction` | `he_RunAction0x27:8` |
| 3 | 0 In transit | tick |  | Freed | Building gone: free without delivery. |  | `he_FreeAction` | `he_RunAction0x27:33` |
| 4 | 0 In transit | cancel |  | -2 Owner invalid | The owner of this action no longer exists or its entity slot was reused. The framework marks the action as cancelled so the handler can clean up. Kind 0x27 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 5 | -2 Owner invalid | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `he_RunAction0x27:37` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartAction0x27 | Create handler, run once by he_CreateEventFromRequest. |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |
| `cancel` | he_CancelInvalidBuildingAction | The owner entity slot no longer matches the record or is empty: the framework writes action_state = -2 and due_time = now before the next dispatch. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0xac) found the building. |
| `delivered` | output | bool | 0 |  | 1 after the message and cm_SendSellObjekt were issued. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAction0x27` | C source | RELOC | GOLDTL `0x00565880` | [`he_RunAction0x27.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAction0x27.c) |
| `he_StartAction0x27` | C source | RELOC | GOLDTL `0x00565800` | [`he_StartAction0x27.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAction0x27.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- State -1 is handled like -2 (he_RunAction0x27:36) but no writer of -1 for this kind was found.
