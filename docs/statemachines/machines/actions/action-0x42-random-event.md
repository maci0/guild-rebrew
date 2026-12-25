# Action 0x42 (HE_RANDOM_EVENT) delayed entity message

Generated from [`data/actions/action-0x42-random-event.json`](../../data/actions/action-0x42-random-event.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs kind 0x42, HE_RANDOM_EVENT. The create handler schedules the record for today between 10:00 and 19:58. The single dispatch delivers the entity message stored in the payload at +0xac with gm_DispatchEntityMessage, unless the owner became invalid, and frees the record.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x42-random-event)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 3 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x42 (HE_RANDOM_EVENT) delayed entity message](../../svg/actions/action-0x42-random-event.svg)

```mermaid
stateDiagram-v2
    state "0 Scheduled" as s0
    state "-2 Owner invalid" as s1
    state "Freed" as s2
    [*] --> s0
    s0 --> s2: tick
    s0 --> s1: cancel
    s1 --> s2: tick
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Scheduled | `0` | initial | due hour = 10 + gm_RandomMod(10), minute = gm_RandomMod(59). |  |
| -2 Owner invalid | `-2` | normal | The character the event belongs to no longer exists, so its message is never delivered. Set by he_CancelInvalidBuildingAction. |  |
| Freed |  | final | The event message was delivered or dropped. he_FreeAction cleared the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Scheduled | tick |  | Freed | The time picked for the random event has come. The prepared message is delivered to its entity and the record is removed. | `dispatched = 1` | `gm_DispatchEntityMessage` `he_FreeAction` | `he_RunAction0x42EntityMsg:4` |
| 1 | 0 Scheduled | cancel |  | -2 Owner invalid | The owner of this action no longer exists or its entity slot was reused. The framework marks the action as cancelled so the handler can clean up. Kind 0x42 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 2 | -2 Owner invalid | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `he_RunAction0x42EntityMsg:6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |
| `cancel` | he_CancelInvalidBuildingAction | The owner entity slot no longer matches the record or is empty: the framework writes action_state = -2 and due_time = now before the next dispatch. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `dispatched` | output | bool | 0 |  | 1 after gm_DispatchEntityMessage ran. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAction0x42EntityMsg` | C source | RELOC | GOLDTL `0x0054d810` | [`he_RunAction0x42EntityMsg.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAction0x42EntityMsg.c) |
| `he_StartRandomEvent` | C source | RELOC | GOLDTL `0x0054d7b0` | [`he_StartRandomEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartRandomEvent.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- State -1 also dispatches the message (only -2 is tested).
