# Zigeuner event 0x9e: two-step transfer of action points

Generated from [`data/actions/he-update-event09e.json`](../../data/actions/he-update-event09e.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_State.he_ActionSlots)](action-record-lifecycle.md)

Run handler of action kind 0x9e. Each call increments action_state, moves the source entity's field +0x194 to the receiver as action points (source loses all of it, receiver gains half, at least 2) and reschedules. After the second call the record is freed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-update-event09e)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 6 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Zigeuner event 0x9e: two-step transfer of action points](../../svg/actions/he-update-event09e.svg)

```mermaid
stateDiagram-v2
    state "0 First transfer pending" as s0
    state "1 Second transfer pending" as s1
    state "-1 / -2 End requested" as s2
    state "Freed" as s3
    state "any state" as any_state
    [*] --> s0
    s0 --> s3: step [!source_ok]
    s0 --> s1: step
    s1 --> s3: step [!source_ok]
    s1 --> s3: step
    s2 --> s3: step
    any_state --> s2: cancel
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 First transfer pending | `0` | initial | A Zigeuner (gypsy camp) effect links two characters. The first transfer of action points from the source to the receiver is due. |  |
| 1 Second transfer pending | `1` | normal | The first transfer is done. One more follows a day-length delay later. |  |
| -1 / -2 End requested | `-1, -2` | normal | End or cancel was requested. The next handler call cleans up and frees the record. |  |
| Freed |  | final | The effect on the two characters is over. he_FreeHandlungsEinheit released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 First transfer pending | step | `!source_ok` | Freed | The source character no longer exists, so the effect ends early. |  | `gm_LookupEntityRecordById` `he_FreeHandlungsEinheit` | `he_UpdateEvent09e:17` |
| 1 | 0 First transfer pending | step |  | 1 Second transfer pending | The victim loses all its current action points and the caster, if still there, gains half of them (at least 2); nothing moves when the victim has none. The due time is pushed 24 hours further. |  | `gm_LookupEntityRecordById` `gm_ModifyHealth` `gm_AddTime` | `he_UpdateEvent09e:31` |
| 2 | 1 Second transfer pending | step | `!source_ok` | Freed | The victim no longer exists, so the curse ends without the second transfer. |  | `gm_LookupEntityRecordById` `he_FreeHandlungsEinheit` | `he_UpdateEvent09e:17` |
| 3 | 1 Second transfer pending | step |  | Freed | The victim loses its action points to the caster a second time and the curse ends. action_state becomes 2 before the record is freed. |  | `gm_LookupEntityRecordById` `gm_ModifyHealth` `he_FreeHandlungsEinheit` | `he_UpdateEvent09e:35` |
| 4 | -1 / -2 End requested | step |  | Freed | The cancelled effect is removed without a further transfer. |  | `he_FreeHandlungsEinheit` | `he_UpdateEvent09e:11` |
| 5 | any state | cancel |  | -1 / -2 End requested | Another part of the game cancels the action (the record owner no longer exists, the building is gone or the player aborted). The next call sees -1 or -2. |  |  | `he_UpdateEvent09e:10` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | handler call | One call of the run handler, made when the due time at +0x52 is reached. |
| `cancel` | cancel (-1 / -2) | action_state is set to -1 or -2 from outside (cm_ExSetHE or a cancel request). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `source_ok` | input | bool | 1 |  | gm_LookupEntityRecordById finds the source entity (+0xb0). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_UpdateEvent09e` | C source | EXACT | GOLDTL `0x0057c7b0` | [`he_zigeuner.c`](../../../../src/Develop/DieGildeAddOn/messages/he_zigeuner.c) |

## Notes

- The transfer is skipped when the source field +0x194 is 0. The receiver (+0xac) is optional.
- Start handler he_InitEvent09e (he_RegisterZigeunerHandlers:4) belongs to another part; it sets the first due time with gm_AddTime(0x18, 0, 0) (24 hours).
- In-game this is the curse "Misfortune" (AddOn/Text_Zigeuner.res 0x41c8 and 0x41ce), effect 4 of he_DispatchZigeunerEvent. he_SendZigeunerMsg9e (RELOC, GOLDTL 0x0057c420) creates the record with +0xac = the caster (-1 when the curse falls back on the caster) and +0xb0 = the victim, and posts 0x41e2 "You are dogged by ill fortune! God have mercy on you...". The menu text 0x41d4 says the victim "will not receive any AP at the start of a round for two years": each of the two calls takes all of the victim's +0x194 (the action points of the round) and gives half of it, at least 2, to the caster.
