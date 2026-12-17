# Action 0x9f Zigeuner 24 hour marker

Generated from [`data/actions/action-0x9f-zigeuner-cooldown.json`](../../data/actions/action-0x9f-zigeuner-cooldown.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Kind 0x9f, registered by he_RegisterZigeunerHandlers. The create handler writes action_state = -1 at once and sets due_time 24 hours ahead, so the record only marks its house for one day (he_HasZigeunerAction0x9f searches kind 0x9f by house). The first dispatch frees it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x9f-zigeuner-cooldown)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 1 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x9f Zigeuner 24 hour marker](../../svg/actions/action-0x9f-zigeuner-cooldown.svg)

```mermaid
stateDiagram-v2
    state "-1 Marker active" as s0
    state "Freed" as s1
    [*] --> s0
    s0 --> s1: tick
    s1 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| -1 Marker active | `-1` | initial | Written by he_ScheduleZigeunerActionExpiry.c:13. due_time = creation + 24 hours. |  |
| Freed |  | final | The waiting day is over and the house may use the Zigeuner (fortune teller) again. he_FreeAction cleared the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | -1 Marker active | tick |  | Freed | A day has passed. The house is no longer marked and may use the Zigeuner again. |  | `he_FreeAction` | `he_RunAction0x9f.c:11` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAction0x9f` | C source | RELOC | GOLDTL `0x0057c8d0` | [`he_RunAction0x9f.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAction0x9f.c) |
| `he_ScheduleZigeunerActionExpiry` | C source | RELOC | GOLDTL `0x0057c860` | [`he_ScheduleZigeunerActionExpiry.c`](../../../../src/Develop/DieGildeAddOn/game/he_ScheduleZigeunerActionExpiry.c) |

## Notes

- State -2 is freed the same way (he_RunAction0x9f.c:10). Any other state would leave the record in place; no writer of another state was found.
