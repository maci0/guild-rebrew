# Wirbelsturm (whirlwind) event, kind 0x50

Generated from [`data/actions/he-run-weather-storm.json`](../../data/actions/he-run-weather-storm.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Forces storm weather for the next three hours (hourly slots hour + 1 to hour + 3), then at hour + 2, while that storm still lasts, damages the condition of up to 16 Gebaeude around the storm center and frees the record. Kind 0x50 is HE_EVT_WIRBELSTURM (event: whirlwind) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-weather-storm)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 6 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Wirbelsturm (whirlwind) event, kind 0x50](../../svg/actions/he-run-weather-storm.svg)

```mermaid
stateDiagram-v2
    state "New record" as s0
    state "0 Raise storm" as s1
    state "1 Apply damage" as s2
    state "-1 / -2 End" as s3
    state "Freed" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: start
    any_state --> s3: cancel
    s3 --> s4: step
    s1 --> s2: step
    s2 --> s4: step [authority && damage_armed]
    s2 --> s4: step
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| New record |  | initial | A storm event has been created and has not picked its victims yet. |  |
| 0 Raise storm | `0` | normal | The storm is about to break over the town. |  |
| 1 Apply damage | `1` | normal | The storm is raging; at the full hour two hours after it broke, the buildings in its path take damage. |  |
| -1 / -2 End | `-1` | normal | The action was cancelled or told to end; the next handler call only cleans up. |  |
| Freed |  | final | The action record is released and the action no longer exists. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | New record | start |  | 0 Raise storm | The storm picks a center building and the neighbours within its radius as the buildings it will damage. Collects Gebaeude that are not excluded by gm_CheckEntityType, are no warehouse and have a scene object. The center id at +0xac is kept or drawn at random; up to 15 more ids within the radius stored at +0xf0 are written to +0xb0 and following. +0x100 = 0, +0x104 = 0, due = now. |  | `gm_StartFilteredEntitySearch` `gm_FindNextFilteredEntity` `gm_CheckEntityType` `gm_IsWarehouse` `gm_RandomMod` `CompareVector3WithinTolerance` | `he_StartWeatherStorm.c:31` |
| 1 | any state | cancel |  | -1 / -2 End | The action is cancelled from outside before it finished its work. |  |  | `he_RunWeatherStorm.c:44` |
| 2 | -1 / -2 End | step |  | Freed | A cancelled action is dropped without doing anything more. |  | `he_FreeAction` | `he_RunWeatherStorm.c:46` |
| 3 | 0 Raise storm | step |  | 1 Apply damage | The storm breaks: the weather turns to a strong storm for the next three hours. Hourly weather slots hour+1..hour+3 get strength 1000 and variant 3. The due time's hour word (+0x56) = hour + 2 and +0x58 = 0. action_state is incremented directly. |  |  | `he_RunWeatherStorm.c:21` |
| 4 | 1 Apply damage | step | `authority && damage_armed` | Freed | In the middle of the storm each building in its path loses some condition. Each listed Gebaeude that still resolves loses gm_RandomMod(5) + 5 condition; +0xec is cleared. | `damaged = 1` | `gm_StartFilteredEntitySearch` `gm_RandomMod` `gm_AdjustGebaeudeCondition` `he_FreeAction` | `he_RunWeatherStorm.c:30` |
| 5 | 1 Apply damage | step |  | Freed | The storm ends without damage, because this machine is not the one that applies it or the damage was already applied. |  | `he_FreeAction` | `he_RunWeatherStorm.c:42` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | he_StartWeatherStorm() | Start handler call for a new record. |
| `step` | Run handler call | One call of the Run function for this action record, made when the due time at +0x52 is reached. |
| `cancel` | action_state := -1 or -2 | Something outside the handler (a cancel command or a cm_SendSetHE(-1) from another step) ends the action early. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `authority` | input | bool | 1 |  | flags & 2 at +0x78. |
| `damage_armed` | input | bool | 1 |  | Byte +0xec is nonzero. |
| `damaged` | output | bool | 0 |  | The building damage pass ran. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunWeatherStorm` | C source | RELOC | GOLDTL `0x0056da20` | [`he_RunWeatherStorm.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunWeatherStorm.c) |
| `he_StartWeatherStorm` | C source | RELOC | GOLDTL `0x0056d8c0` | [`he_StartWeatherStorm.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartWeatherStorm.c) |

## Notes

- RELOC in GOLD, GOLDTL (0x0056da20, start 0x0056d8c0) and GOLDDETL.
- he_StartWeatherStorm indexes its candidate list with gm_RandomMod(n) without testing n for 0.
- The cancel event is modeled from every state including the new record; in the code it only matters once the Run handler is called.
