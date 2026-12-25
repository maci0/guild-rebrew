# Action 0x5a (HE_ESKORTE_VERHINDERN) 96 hour marker

Generated from [`data/actions/action-0x5a-eskorte-verhindern.json`](../../data/actions/action-0x5a-eskorte-verhindern.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Kind 0x5a, HE_ESKORTE_VERHINDERN (prevent escort). The record is a timed marker: the create handler sets due_time 96 hours ahead, the first dispatch on the creating peer ends it with cm_SendSetHE(-1) two minutes later, and the next dispatch frees it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x5a-eskorte-verhindern)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 4 | 5 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x5a (HE_ESKORTE_VERHINDERN) 96 hour marker](../../svg/actions/action-0x5a-eskorte-verhindern.svg)

```mermaid
stateDiagram-v2
    state "0 Active" as s0
    state "-1 Finished or cancelled" as s1
    state "-2 Owner invalid" as s2
    state "Freed" as s3
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: tick [host]
    s0 --> s0: tick
    any_state --> s2: cancel
    s1 --> s3: tick
    s2 --> s3: tick
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Active | `0` | initial | For four days the game remembers that an escort is to be prevented. due_time = creation + 96 hours. Which code reads the marker was not traced. |  |
| -1 Finished or cancelled | `-1` | normal | The four days are over and the marker no longer counts. Set through cm_SendSetHE(-1). The next dispatch frees the record. |  |
| -2 Owner invalid | `-2` | normal | The character who wanted to prevent the escort no longer exists. Set by he_CancelInvalidBuildingAction. |  |
| Freed |  | final | The marker against the escort is gone. he_FreeAction cleared the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Active | tick | `host` | -1 Finished or cancelled | The four days are over. The peer that created the marker tells everyone to drop it. |  | `gm_AddTime` `cm_SendSetHE` | `he_RunAction0x5a:12` |
| 1 | 0 Active | tick |  | 0 Active | Other peers wait for the creating peer's cm_SendSetHE(-1). |  |  | `he_RunAction0x5a:9` |
| 2 | any state | cancel |  | -2 Owner invalid | The owner of this action no longer exists or its entity slot was reused. The framework marks the action as cancelled so the handler can clean up. Kind 0x5a is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 3 | -1 Finished or cancelled | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `he_RunAction0x5a:17` |
| 4 | -2 Owner invalid | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `he_RunAction0x5a:17` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |
| `cancel` | he_CancelInvalidBuildingAction | The owner entity slot no longer matches the record or is empty: the framework writes action_state = -2 and due_time = now before the next dispatch. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `host` | input | bool | 1 |  | flags & 2 (+0x78): this peer created the action. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAction0x5a` | C source | RELOC | GOLDTL `0x005511a0` | [`he_RunAction0x5a.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAction0x5a.c) |
| `he_ScheduleDelayedAction` | C source | RELOC | GOLDTL `0x00551160` | [`he_ScheduleDelayedAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_ScheduleDelayedAction.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- States below -2 and above 0 are ignored by the handler (he_RunAction0x5a:6-8).
