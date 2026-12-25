# Action 0x98 alchemist daily lab roll

Generated from [`data/actions/action-0x98-ahm-daily-lab.json`](../../data/actions/action-0x98-ahm-daily-lab.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs kind 0x98, registered by he_RegisterAhmHandlers (Ahm: the alchemist profession of the add-on) and re-created by he_EnsureAhmAction0x98. Once per day, at a random minute inside the opening hours, it either triggers a lab event (he_TriggerAhmLabEvent) or drifts the owner's lab value by a random amount that depends on the progress class from he_GetActionProgress. The state stays 0; a flag at +0xac requests a reset roll instead.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x98-ahm-daily-lab)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 8 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x98 alchemist daily lab roll](../../svg/actions/action-0x98-ahm-daily-lab.svg)

```mermaid
stateDiagram-v2
    state "0 Daily roll" as s0
    state "-1 Finished or cancelled" as s1
    state "-2 Owner invalid" as s2
    state "Freed" as s3
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: tick [replica]
    s0 --> s1: tick [!owner_ok]
    s0 --> s0: tick [reset_pending]
    s0 --> s0: tick [event_roll]
    s0 --> s0: tick
    any_state --> s2: cancel
    s1 --> s3: tick
    s2 --> s3: tick
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Daily roll | `0` | initial | The alchemist's lab waits for its daily moment of luck or trouble during opening hours. due_time = next day, random hour inside gm_BuildingOpenHours..gm_BuildingCloseHours of the next season index, minute 0, 15, 30 or 45. |  |
| -1 Finished or cancelled | `-1` | normal | The owner is gone or no longer an alchemist, so the lab has no more daily events. Set through cm_SendSetHE(-1). The next dispatch frees the record. |  |
| -2 Owner invalid | `-2` | normal | The owner of the lab no longer exists. Set by he_CancelInvalidBuildingAction. |  |
| Freed |  | final | The lab no longer changes from day to day. he_FreeAction cleared the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Daily roll | tick | `replica` | 0 Daily roll | This peer only mirrors the action. It waits for the driving peer to announce the next state. |  |  | `he_RunAhmAction0x98:17` |
| 1 | 0 Daily roll | tick | `!owner_ok` | -1 Finished or cancelled | The owner is gone or is no longer an alchemist. The daily lab roll stops for good. |  | `cm_SendSetHE` | `he_RunAhmAction0x98:22` |
| 2 | 0 Daily roll | tick | `reset_pending` | 0 Daily roll | The day after a lab incident the lab recovers instead of drifting: (rand + 1) * 0.25, so 0.25 to 0.5, is added to the lab value (ahm_SendSetFloatValue sends ahm_ACCUMULATE_CLAMPED_VALUE, which adds and clamps to 0..1). | `reset_pending = 0`<br>`days++` | `ahm_SendSetFloatValue` `cm_SendSetHE` | `he_RunAhmAction0x98:34` |
| 3 | 0 Daily roll | tick | `event_roll` | 0 Daily roll | Today the lab has an incident instead of a quiet drift. he_TriggerAhmLabEvent picks one of four at random among those possible: 1 an ingredient object (0x24b, 0x256 or 0x266) in the building is discovered, 2 an accident hits the building (its condition byte +0x5c is sent a value from -4 to -10 by building level), 3 a stat of the owner rises, 4 a recipe slot value above 0.2 falls by 0.05 to 0.15. Each posts a Domizil message, and the incident number goes to +0xac so the next roll is a reset. | `lab_events++`<br>`days++`<br>`reset_pending = 1` | `he_GetActionProgress` `he_TriggerAhmLabEvent` `cm_SendSetHE` | `he_RunAhmAction0x98:40` |
| 4 | 0 Daily roll | tick |  | 0 Daily roll | Delta: progress 1: -(rand + 1) * 0.1. 2: -(rand * 0.15 + 0.1). 3 or 4: -(rand * 0.2 + 0.1). Other: rand * 0.15 + 0.05. | `drift_sign = (progress >= 1 && progress <= 4) ? -1 : 1`<br>`days++` | `he_GetActionProgress` `ahm_SendSetFloatValue` `cm_SendSetHE` | `he_RunAhmAction0x98:59` |
| 5 | any state | cancel |  | -2 Owner invalid | The owner of this action no longer exists or its entity slot was reused. The framework marks the action as cancelled so the handler can clean up. Kind 0x98 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 6 | -1 Finished or cancelled | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `he_RunAhmAction0x98:14` |
| 7 | -2 Owner invalid | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `he_RunAhmAction0x98:14` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |
| `cancel` | he_CancelInvalidBuildingAction | The owner entity slot no longer matches the record or is empty: the framework writes action_state = -2 and due_time = now before the next dispatch. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `replica` | input | bool | 0 |  | flags & 4 (+0x78): this peer holds a replica and does not drive the action. |
| `owner_ok` | input | bool | 1 |  | Owner record found and ahm_CheckFlag(owner) != 0. |
| `reset_pending` | input | bool | 0 |  | f_ac (+0xac) != 0: a lab incident happened on the previous roll. he_TriggerAhmLabEvent:126 stores the incident number (1 to 4) there; the handler clears it after use. |
| `event_roll` | input | bool | 0 |  | (gm_RandomFloat01() + 1) * 0.25 > lab value at *(home_building + 0x65) + 4. |
| `progress` | input | int | 0 | 0..4 | Return of he_GetActionProgress(home building, ..., 1). |
| `days` | output | int | 0 |  | Daily rolls made. |
| `lab_events` | output | int | 0 |  | he_TriggerAhmLabEvent calls. |
| `drift_sign` | output | int | 0 |  | Sign of the last value drift: -1 for progress 1 to 4, +1 otherwise. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAhmAction0x98` | C source | RELOC | GOLDTL `0x005764f0` | [`he_RunAhmAction0x98.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAhmAction0x98.c) |
| `he_StartAhmAction0x98` | C source | RELOC | GOLDTL `0x00576400` | [`he_StartAhmAction0x98.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAhmAction0x98.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- he_TriggerAhmLabEvent (RELOC in all three clients) writes +0xac directly with the number of the incident it chose (he_TriggerAhmLabEvent:126); it returns without writing when the building is not of category 0x1e, and incident 3 is always possible, so on this path (+0xac was 0) every incident sets it. he_StartAhmAction0x98 clears it at creation, so only an incident leads to the reset roll.
