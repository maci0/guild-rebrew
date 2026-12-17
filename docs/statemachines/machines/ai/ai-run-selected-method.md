# Execute the stored method and book its effects

Generated from [`data/ai/ai-run-selected-method.json`](../../data/ai/ai-run-selected-method.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

ai_RunSelectedMethod calls the run routine of the stored method. On success it lowers the character's drives by half of the effect values of the goal method and of the executed method, raises drive 0xd (TRAEGHEIT) by 500 (goal reached) or 250 (only a prerequisite done), and restores the executed method's working effect table. When the entity belongs to the same relationship as the published feud target, the outcome is added to its feud counter byte +0x215.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-selected-method)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![Execute the stored method and book its effects](../../svg/ai/ai-run-selected-method.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Plan stored" as s0
    state "Goal method executed" as s1
    state "Prerequisite executed" as s2
    state "Nothing executed" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [saved_method != 0 && run_ok && current_method =…]
    any_state --> s2: run [saved_method != 0 && run_ok]
    any_state --> s3: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Plan stored |  | initial | The entity holds a method id and two order records. |  |
| Goal method executed |  | normal | The character did exactly what it wanted. Its drives drop by half of the method's effects and drive 0xd gets the full bonus. |  |
| Prerequisite executed |  | normal | The character did a preparatory step (for example bought the item it needs). Drive 0xd gets half the bonus. |  |
| Nothing executed |  | normal | No method stored, no run routine, or the run routine refused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `saved_method != 0 && run_ok && current_method == saved_method` | Goal method executed | The executed method is the goal itself. | `drive_d_bonus = 500`<br>`attr215 = watched ? 2 : 0`<br>`ret = 1`<br>returns `1` | `cm_BeginSecondaryPacketDelta` `cm_AppendDesireDelta` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `cm_SendChangeDesire` | `ai_RunSelectedMethod.c:45` |
| 1 | any state | run | `saved_method != 0 && run_ok` | Prerequisite executed | The executed method only prepares the goal. | `drive_d_bonus = 250`<br>`attr215 = watched ? 1 : 0`<br>`ret = 1`<br>returns `1` | `cm_BeginSecondaryPacketDelta` `cm_AppendDesireDelta` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `cm_SendChangeDesire` | `ai_RunSelectedMethod.c:54` |
| 2 | any state | run |  | Nothing executed | The run routine reported nothing done. Some routines still acted before returning 0 (ai_RunKreditNehmen always pays the loan out and returns 0), but the drives are not lowered; only the feud counter of a watched entity grows by 3. | `drive_d_bonus = 0`<br>`attr215 = watched ? 3 : 0`<br>`ret = 0`<br>returns `0` | `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` | `ai_RunSelectedMethod.c:73` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunSelectedMethod(entity) | Called by ai_UpdateEntityTurn after a new plan was stored. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `saved_method` | input | int | 9 | 0..72 | Method to execute, 0 when none is stored. |
| `current_method` | input | int | 9 | 0..72 | Goal method the plan belongs to. |
| `run_ok` | input | bool | 1 |  | The run routine exists and returned nonzero. |
| `watched` | input | bool | 0 |  | ai_FeudTargetEntity is set and its field +4 equals the entity's relationship_id. |
| `attr215` | output | int | 0 | 0 = nothing added, 1 = 1 prerequisite executed, 2 = 2 goal executed, 3 = 3 failed | Amount added to the feud counter byte +0x215 when watched: 1 prerequisite done, 2 goal done, 3 nothing done. |
| `drive_d_bonus` | output | int | 0 |  | Amount added to drive 0xd (TRAEGHEIT). |
| `ret` | output | bool | 0 |  | 1 when a method ran. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunSelectedMethod` | C source | RELOC | GOLDTL `0x00495690` | [`ai_RunSelectedMethod.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunSelectedMethod.c) |

## Notes

- Run routines scale am_Methods[n].saved_effects before returning (for example ai_RunBeatUp, ai_RunSabotieren, the use object routines). ai_RunSelectedMethod applies saved_effects of the executed method and then copies effects back over saved_effects (0x20 bytes), so the scaling lasts for one run.
- The second loop tests effects[i].type < 0xe but sends saved_effects[i] (ai_RunSelectedMethod.c:38).
- Drive 0xd is TRAEGHEIT (inertia): amt_GetDesireByName returns 13 for that name (amt_GetDesireByName.c:76), and drives[13] is the focus score described in ai-entity-drives. Byte +0x215 is the feud progress counter of ai_UpdateEntityFeud (ai-entity-feud). cm_AppendPacketFieldValue sends the byte as is and cm_ExChangeAttribute adds it to the field (command.c:4794), so a watched entity's counter grows by 2 (goal), 1 (prerequisite) or 3 (nothing done); ai_UpdateEntityFeud escalates the feud once the counter passes 3. Watched means the entity has the relationship_id of ai_FeudTargetEntity, the published feud target.
- Run routines of this part are documented in the ai-run-* machines; ai-run-unconditional-methods collects those without any branch.
