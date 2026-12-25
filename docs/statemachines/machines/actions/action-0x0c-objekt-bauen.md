# Action 0x0c (HE_OBJEKT_BAUEN) object creation

Generated from [`data/actions/action-0x0c-objekt-bauen.json`](../../data/actions/action-0x0c-objekt-bauen.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs kind 0x0c, named HE_OBJEKT_BAUEN (build object) in he_ActionNames. It requests one object with cm_SendSellObjekt, waits for the command result to learn the new object id, then polls once per minute until the progress counter at +0xc4 passes the limit at +0xc0 and binds the scene object.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x0c-objekt-bauen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 9 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x0c (HE_OBJEKT_BAUEN) object creation](../../svg/actions/action-0x0c-objekt-bauen.svg)

```mermaid
stateDiagram-v2
    state "0 Wait for start" as s0
    state "1 Wait for create command" as s1
    state "2 Building" as s2
    state "-2 Owner invalid" as s3
    state "Freed" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: tick [start_due]
    s0 --> s0: tick
    s1 --> s4: tick [cmd_status == 2]
    s1 --> s2: tick [cmd_status == 1]
    s1 --> s1: tick
    s2 --> s4: tick [progress_done]
    s2 --> s2: tick
    any_state --> s3: cancel
    s3 --> s4: tick
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Wait for start | `0` | initial | The order exists but the object has not been requested yet. The action waits one minute after creation. |  |
| 1 Wait for create command | `1` | normal | Command id in +0xc8. |  |
| 2 Building | `2` | normal | Object id in +0xb8, limit 0x20 in +0xc0, counter 0 in +0xc4 (set at 0x00573b44). Nothing counts the counter up, so the action stays in this state and polls once per minute without end; this looks like a bug of the original. |  |
| -2 Owner invalid | `-2` | normal | The character who ordered the object no longer exists, so the order is void. Set by he_CancelInvalidBuildingAction; the next dispatch removes the record. |  |
| Freed |  | final | The building order is over, either with the finished object or without one. he_FreeAction cleared the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Wait for start | tick | `start_due` | 1 Wait for create command | The start delay is over and the new object is ordered from the server. cm_SendSellObjekt(+0xac, -1, +0xb4, 1, gm_ActiveTownIndex, 0) asks for one object of type +0xb4 in the container +0xac, without a seller (-1). |  | `cm_SendSellObjekt` | `he_RunAction0x0c:10` |
| 1 | 0 Wait for start | tick |  | 0 Wait for start | Still inside the one minute start delay. Nothing happens. |  |  | `he_RunAction0x0c:7` |
| 2 | 1 Wait for create command | tick | `cmd_status == 2` | Freed | The server refused to create the object, so the order is dropped without result. |  | `he_FreeAction` | `he_RunAction0x0c:24` |
| 3 | 1 Wait for create command | tick | `cmd_status == 1` | 2 Building | The object now exists. The action remembers its id and starts checking its build progress once per minute. |  | `cm_GetCommandResult` `gm_AddTime` | `he_RunAction0x0c:27` |
| 4 | 1 Wait for create command | tick |  | 1 Wait for create command | The create request is still travelling to the server and back. |  |  | `he_RunAction0x0c:21` |
| 5 | 2 Building | tick | `progress_done` | Freed | The build counter passed its limit of 0x20 (32). The finished object would be shown in the scene and the order would end, but no code raises the counter, so this never happens. | `bound = 1` | `gm_ResolveEntityById` `d3_BindEntitySceneObject` `he_FreeAction` | `he_RunAction0x0c:41` |
| 6 | 2 Building | tick |  | 2 Building | The object is still under construction. The action looks again one game minute later: due_time advances by 1 minute per loop pass. |  | `gm_AddTime` | `he_RunAction0x0c:40` |
| 7 | any state | cancel |  | -2 Owner invalid | The owner of this action no longer exists or its entity slot was reused. The framework marks the action as cancelled so the handler can clean up. Kind 0x0c is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 8 | -2 Owner invalid | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `he_RunAction0x0c:51` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |
| `cancel` | he_CancelInvalidBuildingAction | The owner entity slot no longer matches the record or is empty: the framework writes action_state = -2 and due_time = now before the next dispatch. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `start_due` | input | bool | 1 |  | gm_CompareGameTime(action+0x52, gm_GameTime) <= 0: the start time (creation + 1 minute) has passed. |
| `cmd_status` | input | int | 0 | 0 = pending, 1 = done, 2 = failed | cm_GetCommandStatus(f_c8): 0 pending, 1 done, 2 failed. |
| `progress_done` | input | bool | 0 |  | f_c4 (+0xc4) > f_c0 (+0xc0, set to 0x20). |
| `bound` | output | bool | 0 |  | 1 after d3_BindEntitySceneObject showed the finished object. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAction0x0c` | C source | RELOC | GOLDTL `0x00573a80` | [`he_RunAction0x0c.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAction0x0c.c) |
| `he_StartAction0x0c` | C source | RELOC | GOLDTL `0x00573a10` | [`he_StartAction0x0c.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAction0x0c.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- he_RunAction0x0c never increments +0xc4: state 2 sets it to 0 at 0x00573b44 and neither the game sources nor the native code (searched by the maintainer) contain a writer that counts it up, so progress_done never becomes true and state 2 never ends. It looks like a bug of the original.
- State -1 is freed like -2 (he_RunAction0x0c:49) but no writer of -1 for this kind was found; it is left out of the state list.
- In state 2 the loop at he_RunAction0x0c:38-46 leaves at once after he_FreeAction (the break exits the do-while), so the freed record is not read again.
