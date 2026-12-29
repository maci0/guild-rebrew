# Trainieren (skill training) job

Generated from [`data/actions/he-run-trainieren-skill.json`](../../data/actions/he-run-trainieren-skill.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_State.he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x16. A character trains one talent in a building. Every 30 minutes state 0 adds the gain for the work minutes since the last tick, capped at 252. When the end time at +0xb8 is reached or the talent is full, state 1 tells the owner and releases the character. Kind 0x16 is HE_SPIELER_TRAINIEREN (train the player character) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-trainieren-skill)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 9 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Trainieren (skill training) job](../../svg/actions/he-run-trainieren-skill.svg)

```mermaid
stateDiagram-v2
    state "0 Training" as s0
    state "1 Finish" as s1
    state "-1/-2 Cancel requested" as s2
    state "Freed" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s2: cancel
    s2 --> s3: step
    s0 --> s1: step [!trainee_ok || skill_full]
    s0 --> s3: step [!building_ok]
    s0 --> s0: step [!end_reached]
    s0 --> s1: step
    s1 --> s3: step [!building_ok || !trainee_ok]
    s1 --> s3: step [ai_managed]
    s1 --> s3: step
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Training | `0` | initial | The character is training in the building and gains talent points step by step. Due every 0x1e minutes. |  |
| 1 Finish | `1` | normal | Training is over. The next call tells the owner and lets the character go back to normal work. |  |
| -1/-2 Cancel requested | `-1, -2` | normal | A cancel or abort request is stored in action_state and is handled on the next call. Frees the record. The trainee's slot is not released here. |  |
| Freed |  | final | The action is over: he_FreeHandlungsEinheit released the record and its slot can be reused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | cancel |  | -1/-2 Cancel requested | Code outside the handler requests a stop: the game cancels it (-1) or the entity's actions are cleared (-2). |  |  | `he_RunSpielerTrainieren:89` |
| 1 | -1/-2 Cancel requested | step |  | Freed | Training cancelled: the record is released without a message. |  | `he_FreeHandlungsEinheit` | `he_RunSpielerTrainieren:95` |
| 2 | 0 Training | step | `!trainee_ok \|\| skill_full` | 1 Finish | The trainee is gone or the talent is already at its maximum of 252: go to the finish step. |  |  | `he_RunSpielerTrainieren:48` |
| 3 | 0 Training | step | `!building_ok` | Freed | The training building no longer exists: the job ends silently. |  | `he_FreeHandlungsEinheit` | `he_RunSpielerTrainieren:21` |
| 4 | 0 Training | step | `!end_reached` | 0 Training | Gain = minutes / 30 * 8 * (1 + tech effect 0xc / 100) / (1 + talent / 252), capped so the talent stays at 252. The tick time at +0x60 is reset. | `ticks++` | `gm_CalcElapsedWorkMinutes` `gm_GetBuildingTechEffect` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `gm_AddTime` | `he_RunSpielerTrainieren:45` |
| 5 | 0 Training | step |  | 1 Finish | Last tick: the gain is computed up to the end time and action_state becomes 1. | `ticks++` | `gm_CalcElapsedWorkMinutes` `gm_GetBuildingTechEffect` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `gm_AddTime` | `he_RunSpielerTrainieren:30` |
| 6 | 1 Finish | step | `!building_ok \|\| !trainee_ok` | Freed | Building or trainee is gone at the finish step: the job ends without a message. |  | `he_FreeHandlungsEinheit` | `he_RunSpielerTrainieren:54` |
| 7 | 1 Finish | step | `ai_managed` | Freed | A manager runs the building (owner bit 0x01 at +0x1b4), so no message is shown; the trainee is released. |  | `gm_FindBuildingOwner` `he_AssignActionSlot` `he_FreeHandlungsEinheit` | `he_RunSpielerTrainieren:87` |
| 8 | 1 Finish | step |  | Freed | Message 0x1bc8 with icon 0x5f2 and sound _NACHRICHTEN_HS_81 to the house. The quick jump target is object 0x60 in a category 4 building, 0x145 in category 0x13, otherwise the result of gm_SetupEntityQuery. Without a target no message is sent. | `notified = 1` | `gm_ff_Objekt` `gm_SetupEntityQuery` `io_sprintf` `he_MessageBoxQuickjump` `he_AssignActionSlot` `he_FreeHandlungsEinheit` | `he_RunSpielerTrainieren:87` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | he_RunSpielerTrainieren() | One call of the run handler for this action record. |
| `cancel` | action_state = -1 or -2 | A cancel (-1) or abort (-2) request is written to action_state from outside, for example by cm_SendSetHE(-1) or by the code that clears an entity's actions. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `trainee_ok` | input | bool | 1 |  | gm_LookupEntityRecordById(f_b0) finds the character. |
| `building_ok` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, f_10) finds the building. |
| `skill_full` | input | bool | 0 |  | The talent byte (slot +0x80 + byte at +0xac) is 252 or more. |
| `end_reached` | input | bool | 0 |  | The game time is not earlier than the end time at +0xb8. |
| `ai_managed` | input | bool | 0 |  | The building owner has bit 0 of +0x1b4 set: the master runs the business (see character-script-flag). |
| `ticks` | output | int | 0 | 0.. | Training ticks applied. |
| `notified` | output | bool | 0 |  | Message 0x1bc8 was posted. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunSpielerTrainieren` | C source | EXACT | GOLDTL `0x00560eb0` | [`he_actions.c`](../../../../src/Develop/DieGildeAddOn/game/he_actions.c) |

## Notes

- The create handler he_AllocSpielerTrainieren is not covered by this machine.
- GOLD 0x00558c90 and GOLDDETL 0x00547080 are RELOC with the same size.
