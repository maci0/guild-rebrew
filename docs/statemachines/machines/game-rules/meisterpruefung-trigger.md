# Meisterpruefung (master exam) trigger

Generated from [`data/game-rules/meisterpruefung-trigger.json`](../../data/game-rules/meisterpruefung-trigger.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [People and dynasties](map-game-rules-people.md)

In the hourly character update gm_UpdateEntityAgingAndTraining lets craftsmen outside the dynasties (kinds below 10 other than 6 and 7) rise in their trade: when the training time for the next grade is complete and no exam is running, it starts action 0x24, the Meisterpruefung (master craftsman exam), at a cost of 4 action points.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/meisterpruefung-trigger)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Meisterpruefung (master exam) trigger](../../svg/game-rules/meisterpruefung-trigger.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Ready for the exam?" as s1
    state "Exam started" as s2
    [*] --> s0
    s0 --> s1: hour
    s2 --> s1: hour
    s1 --> s0: [kind == 6 || kind == 7 || kind ≥ 10]
    s1 --> s0: [!has_trade || exam_running || grade == 0 || gra…]
    s1 --> s2
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | Nothing is pending for this character. |  |
| Ready for the exam? |  | choice | Only non dynasty characters with a trade, finished training, no running exam and no negative action points qualify. |  |
| Exam started |  | normal | Action 0x24 was sent for the character and 4 action points were deducted. A debug text "MeisterPruefung started: player_id beruf grad" is formatted. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | hour |  | Ready for the exam? | The hourly update reaches the character. For most kinds field +0x174 is set to 1 first; its meaning is not established. |  | `cm_RequestChangeAttribute` | `gm_UpdateEntityAgingAndTraining.c:55` |
| 1 | Exam started | hour |  | Ready for the exam? | An hour has passed, and it is checked again whether the craftsman can take an exam. |  |  | `gm_UpdateEntityAgingAndTraining.c:55` |
| 2 | Ready for the exam? | automatic | `kind == 6 \|\| kind == 7 \|\| kind >= 10` | Idle | Dynasty characters (kind 6 and 7) are not promoted here and kinds 10 and above are skipped; kinds 6 and 7 only get field +0x174 set. |  | `cm_RequestChangeAttribute` | `gm_UpdateEntityAgingAndTraining.c:112` |
| 3 | Ready for the exam? | automatic | `!has_trade \|\| exam_running \|\| grade == 0 \|\| grade >= 6 \|\| !trained \|\| ap < 0` | Idle | No trade, an exam already under way, the top grade reached, training not finished or no action points. |  | `he_StartHandlungSearch` `gm_CalcActionCompletionTime` | `gm_UpdateEntityAgingAndTraining.c:87` |
| 4 | Ready for the exam? | automatic |  | Exam started | The exam action for the next grade is started. | `ap -= 4`<br>`exams++` | `cm_SendCopyEntityData` `gm_ModifyHealth` | `gm_UpdateEntityAgingAndTraining.c:92` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `hour` | gm_UpdateEntityAgingAndTraining(index) | Called per character from gm_ApplyHourlyEntityUpdates. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 5 | 0..20 | Character kind byte. |
| `has_trade` | input | bool | 1 |  | stat_category is not 0: the character has a trade. |
| `grade` | input | int | 1 | 0..6 | gm_GetOppositeStatIndex of the trade level; must be 1 to 5 for a further exam. |
| `exam_running` | input | bool | 0 |  | he_StartHandlungSearch finds an action of kind 0x24 for this character. |
| `trained` | input | bool | 0 |  | gm_CalcActionCompletionTime returned at least 1.0: the training for the next grade is complete. |
| `ap` | internal | int | 4 | -8..16 | Action points of the character (+0x194); must not be negative. |
| `exams` | output | int | 0 |  | Exams started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateEntityAgingAndTraining` | C source | RELOC | GOLDTL `0x00541ff0` | [`gm_UpdateEntityAgingAndTraining.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateEntityAgingAndTraining.c) |

## Notes

- The call named gm_ModifyHealth(id, -4) takes 4 action points (+0x194).
- The exam itself is an action of kind 0x24 in the actions slice.
- Field +0x174 is set to 1 for player characters, and for other characters when they have a workplace or are of kind 1, 2, 4 or 5.
