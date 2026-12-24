# Upgraden action: timed skill training of a character in a Gebaeude

Generated from [`data/actions/he-run-upgraden.json`](../../data/actions/he-run-upgraden.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Raises one skill byte of a character (offset +0xb0 + 0x80 in the entity record) in steps while the character trains in a Gebaeude. It re-runs every 30 minutes until the skill reaches 252 or the deadline at +0xb8 passes, then reports to the house and frees the record.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-upgraden)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 8 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Upgraden action: timed skill training of a character in a Gebaeude](../../svg/actions/he-run-upgraden.svg)

```mermaid
stateDiagram-v2
    state "New record" as s0
    state "0 Training" as s1
    state "-1 / -2 End" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s1: start [trainee_found && !already_training && building_…]
    s0 --> s3: start
    s1 --> s2: cancel
    s2 --> s3: step
    s1 --> s3: step [trainee_found && below_cap && before_deadline &…]
    s1 --> s1: step [trainee_found && below_cap && before_deadline]
    s1 --> s3: step [!building_found || !trainee_found]
    s1 --> s3: step
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| New record |  | initial | A character has been sent to train a skill in a building and the order has not been checked yet. |  |
| 0 Training | `0` | normal | The character is training in the building and the skill grows a little with every work period. |  |
| -1 / -2 End | `-1` | normal | The action was cancelled or told to end; the next handler call only cleans up. |  |
| Freed |  | final | The action record is released and the action no longer exists. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | New record | start | `trainee_found && !already_training && building_found` | 0 Training | The training starts: the character is tied to the building and the training gets a time limit. +0x44, +0x52 and +0x60 = now. The character takes the action slot (with the object at +0xb4 when it is found in the building). Due = now + 30 minutes; deadline +0xb8 = due + 3 hours. |  | `gm_QueryEntities` `he_AssignActionSlot` `gm_AddTime` | `he_StartUpgraden.c:27` |
| 1 | New record | start |  | Freed | The character is missing, already in training, or the building is gone, so no training starts. |  | `he_FreeAction` | `he_StartUpgraden.c:51` |
| 2 | 0 Training | cancel |  | -1 / -2 End | The action is cancelled from outside before it finished its work. |  |  | `he_RunUpgraden.c:110` |
| 3 | -1 / -2 End | step |  | Freed | A cancelled action is dropped without doing anything more. |  | `he_FreeAction` | `he_RunUpgraden.c:116` |
| 4 | 0 Training | step | `trainee_found && below_cap && before_deadline && !building_found` | Freed | The building disappeared during training, so the training is dropped. |  | `he_FreeAction` | `he_RunUpgraden.c:60` |
| 5 | 0 Training | step | `trainee_found && below_cap && before_deadline` | 0 Training | One training period: the skill rises by an amount that depends on time worked and the building's equipment, and less the higher the skill already is. Gain = (work minutes since +0x60 / 30 * 8) * (1 + tech effect 0xc / 100), divided by (1 + skill / 252) and capped so the skill does not pass 252. +0x52 and +0x60 = now, due = now + 30 minutes. | `gains++` | `gm_GetBuildingTechEffect` `gm_CalcElapsedWorkMinutes` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `gm_AddTime` | `he_RunUpgraden.c:73` |
| 6 | 0 Training | step | `!building_found \|\| !trainee_found` | Freed | The character or the building is gone at the end, so the training is dropped without a report. |  | `he_FreeAction` | `he_RunUpgraden.c:83` |
| 7 | 0 Training | step |  | Freed | The training is complete because the skill is at its maximum or the time limit ran out; the house is told and the character is free again. Training finished (cap reached or deadline passed): message to the house unless the owner mutes it or no jump target object is found, the character's action slot is cleared. | `reported = !owner_muted` | `gm_FindBuildingOwner` `gm_QueryEntities` `gm_SetupEntityQuery` `he_MessageBoxQuickjump` `he_AssignActionSlot` `he_FreeAction` | `he_RunUpgraden.c:107` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | he_StartUpgraden() | Start handler call for a new record. |
| `step` | Run handler call | One call of the Run function for this action record, made when the due time at +0x52 is reached. |
| `cancel` | action_state := -1 or -2 | Something outside the handler (a cancel command or a cm_SendSetHE(-1) from another step) ends the action early. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `trainee_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xac) finds the character. |
| `already_training` | input | bool | 0 |  | The character's current action (+0x17c) has kind 0x8f. Tested by he_StartUpgraden only. |
| `building_found` | input | bool | 1 |  | The Gebaeude at +0x10 resolves. |
| `below_cap` | input | bool | 1 |  | The skill byte is below 252. |
| `before_deadline` | input | bool | 1 |  | gm_CompareGameTime(gm_GameTime, +0xb8) < 0. |
| `owner_muted` | input | bool | 0 |  | gm_FindBuildingOwner returns an owner with bit 0 of +0x1b4 set (the master runs the business); the final message is skipped (see character-script-flag). |
| `gains` | output | int | 0 |  | Skill increments sent. |
| `reported` | output | bool | 0 |  | The completion message (text 0x1bc8, code 0x5f2, _NACHRICHTEN_HS_81) was posted. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunUpgraden` | C source | RELOC | GOLDTL `0x0057a3d0` | [`he_RunUpgraden.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunUpgraden.c) |
| `he_StartUpgraden` | C source | RELOC | GOLDTL `0x0057a260` | [`he_StartUpgraden.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartUpgraden.c) |

## Notes

- he_RunUpgraden: GOLD 0x00571f30, GOLDDE 0x00571c30, GOLDTL 0x0057a3d0 and GOLDDETL 0x00560230. he_StartUpgraden: GOLD 0x00571dc0, GOLDDE 0x00571ac0, GOLDTL 0x0057a260 and GOLDDETL 0x005600c0.
- Other state values return without effect.
