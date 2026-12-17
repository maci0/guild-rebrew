# Hausbrand (house fire) action

Generated from [`data/actions/action-hausbrand.json`](../../data/actions/action-hausbrand.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x4f, Hausbrand (a building burns). State 0 lights one fire stage per call (three effect scripts, sounds, and on stage 1 the residents run for water) and then moves to state 1. State 1 burns: on the instance with flags bit 2 each call lowers the building condition and the fire budget at +0xb0 and steers the helpers. The fire ends through cm_SendSetHE(-1); the ending state sends helpers back, stops scripts and sound and frees the record. Kind 0x4f is HE_EVT_BRAND (event: fire) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-hausbrand)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 16 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Hausbrand (house fire) action](../../svg/actions/action-hausbrand.svg)

```mermaid
stateDiagram-v2
    state "0 Igniting" as s0
    state "1 Burning" as s1
    state "-1 / -2 Ending" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s0: tick [blocked]
    s1 --> s1: tick [blocked]
    s2 --> s2: tick [blocked]
    s0 --> s1: tick [!building_found]
    s0 --> s2: tick [building_found && building_flag]
    s0 --> s1: tick [building_found && stage ≥ 3]
    s0 --> s2: tick [building_found && stage ＜ 3 && !has_scene && ma…]
    s0 --> s0: tick [building_found && stage ＜ 3 && (has_scene || !m…]
    s1 --> s1: tick [!master]
    s1 --> s2: tick [master && (fuel ≤ 0 || !building_found)]
    s1 --> s0: tick [master && fuel ＞ 0 && building_found && stage ＜…]
    s1 --> s1: tick [master && fuel ＞ 0 && building_found && stage ＞…]
    s1 --> s2: tick [master && fuel ＞ 0 && building_found && (!has_h…]
    s2 --> s3: tick [!blocked]
    s0 --> s2: cancel
    s1 --> s2: cancel
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Igniting | `0` | initial | One fire stage per call, 4 minutes apart. | [Hausbrand fire stage counter](action-hausbrand-stage.md) |
| 1 Burning | `1` | normal | The building is on fire and loses condition on every call while helpers fetch water. |  |
| -1 / -2 Ending | `-1` | normal | Written directly (line 106), through cm_SendSetHE(-1), or from outside. |  |
| Freed |  | final | The fire is out and the helpers have gone back. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Igniting | tick | `blocked` | 0 Igniting | A state change sent earlier has not been confirmed yet, so this call does nothing. |  | `cm_GetCommandStatus` | `he_RunHausbrand.c:96` |
| 1 | 1 Burning | tick | `blocked` | 1 Burning | A state change sent earlier has not been confirmed yet, so this call does nothing. |  | `cm_GetCommandStatus` | `he_RunHausbrand.c:96` |
| 2 | -1 / -2 Ending | tick | `blocked` | -1 / -2 Ending | The end of the fire has not been confirmed yet; wait before cleaning up. |  | `cm_GetCommandStatus` | `he_RunHausbrand.c:96` |
| 3 | 0 Igniting | tick | `!building_found` | 1 Burning | Building not found: action_state++, +0x52 = now. The stage byte is still incremented when below 3. | `stage = min(stage + 1, 3)` |  | `he_RunHausbrand.c:194` |
| 4 | 0 Igniting | tick | `building_found && building_flag` | -1 / -2 Ending | The fire goes out before it takes hold because bit 0 of the building's state_flags is set. The meaning of that bit is unknown here. action_state = -1 is written directly. |  |  | `he_RunHausbrand.c:106` |
| 5 | 0 Igniting | tick | `building_found && stage >= 3` | 1 Burning | All three stages lit: action_state++. |  |  | `he_RunHausbrand.c:194` |
| 6 | 0 Igniting | tick | `building_found && stage < 3 && !has_scene && master` | -1 / -2 Ending | No scene object on the master instance: cm_SendSetHE(-1). |  | `cm_SendSetHE` | `he_RunHausbrand.c:181` |
| 7 | 0 Igniting | tick | `building_found && stage < 3 && (has_scene \|\| !master)` | 0 Igniting | Light stage: sounds and effect script (see child machine), +0x52 = now + 4 minutes, +0x60 = now. On the master instance at stage 1 up to 16 residents of the building are stored at +0xb8 and sent to the nearest kind 3 building (tag str_Brand, animation str_arbeit_schoepfen). Then stage++. | `effects += has_scene`<br>`stage++` | `sb_PrepareVoice` `d3snd_AttachSoundSource` `d3snd_PlayObjectSound` `d3snd_QueueSound` `he_MessageBoxQuickjump` `d3_FindSceneObject` `evt_LoadGfxScript` `evt_CallScriptFunction` `gm_AddTime` `gm_FindNearestBuildingByKind` `cm_RequestChangePlayerHe` `cm_SendCancelCharacterActions` `ch_StartMovement` `cm_RequestPlayAnimation` | `he_RunHausbrand.c:224` |
| 8 | 1 Burning | tick | `!master` | 1 Burning | Other instances wait for the state change from the master. |  |  | `he_RunHausbrand.c:228` |
| 9 | 1 Burning | tick | `master && (fuel <= 0 \|\| !building_found)` | -1 / -2 Ending | Budget used up or building gone: cm_SendSetHE(-1). |  | `cm_SendSetHE` | `he_RunHausbrand.c:307` |
| 10 | 1 Burning | tick | `master && fuel > 0 && building_found && stage < 3 && has_helpers && fuel - burn > 0` | 0 Igniting | The same burn step as with three stages lit (condition loss, warning sounds, helpers steered, next call in 4 minutes), but because fewer than 3 stages are lit action_state goes back to 0 and the next call lights another stage. | `fuel -= burn`<br>`damage += burn` | `gm_CalcWorkMinutesBetween` `gm_AdjustGebaeudeCondition` `d3snd_QueueSound` `gm_AddTime` `gm_StartFilteredEntitySearch` `gm_FindNearestBuildingByKind` `gm_LookupEntityRecordById` `d3_FindSceneObject` `CompareVector3WithinTolerance` `ch_StartMovement` | `he_RunHausbrand.c:270` |
| 11 | 1 Burning | tick | `master && fuel > 0 && building_found && stage >= 3 && has_helpers && fuel - burn > 0` | 1 Burning | Burn step: condition -= burn, warning sound str_Brand_Zerstoert for the local owner at 25, 10 and 0 percent (at most once per 0x20d timer ticks), next call in 4 minutes. Each idle helper is sent to the building door or, when already within 80 units of it, to the nearest kind 3 building. | `fuel -= burn`<br>`damage += burn` | `gm_CalcWorkMinutesBetween` `gm_AdjustGebaeudeCondition` `d3snd_QueueSound` `gm_AddTime` `gm_LookupEntityRecordById` `d3_FindSceneObject` `CompareVector3WithinTolerance` `ch_StartMovement` | `he_RunHausbrand.c:304` |
| 12 | 1 Burning | tick | `master && fuel > 0 && building_found && (!has_helpers \|\| fuel - burn <= 0)` | -1 / -2 Ending | Burn step (helpers are still steered when any id is set), then cm_SendSetHE(-1): the budget is used up, or no helper id is set so the building pointer is not reloaded for the final test (see notes). | `fuel -= burn`<br>`damage += burn` | `gm_CalcWorkMinutesBetween` `gm_AdjustGebaeudeCondition` `d3snd_QueueSound` `gm_AddTime` `gm_LookupEntityRecordById` `d3_FindSceneObject` `CompareVector3WithinTolerance` `ch_StartMovement` `cm_SendSetHE` | `he_RunHausbrand.c:307` |
| 13 | -1 / -2 Ending | tick | `!blocked` | Freed | On the master instance send every helper back to the building. Request exit of the three brand_he_<serial>_<n> scripts, stop the looped fire voice, free. |  | `gm_StartFilteredEntitySearch` `cm_SendCancelCharacterActions` `ch_StartMovement` `evt_FindScriptByName` `evt_RequestScriptExit` `d3snd_StopSourceVoiceSafe` `he_FreeAction` | `he_RunHausbrand.c:335` |
| 14 | 0 Igniting | cancel |  | -1 / -2 Ending | The fire is stopped while it is still taking hold. Other code writes -1 or -2. |  |  | `he_RunHausbrand.c:309` |
| 15 | 1 Burning | cancel |  | -1 / -2 Ending | The burning house is put out from outside. Other code writes -1 or -2; the next call sends the helpers back. |  |  | `he_RunHausbrand.c:309` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunHausbrand(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled or aborted. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `blocked` | input | bool | 0 |  | flags bit 2 is set and pending_command_id names a command that has not completed. |
| `master` | input | bool | 1 |  | Bit 2 (value 2) of action->flags (+0x78). Only this instance damages the building and sends state changes. |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0xac) finds the burning building. |
| `building_flag` | input | bool | 0 |  | Bit 0 of the building state_flags. Ends the fire at once in state 0. |
| `has_scene` | input | bool | 1 |  | The building has a scene object, so effects can be attached. |
| `has_helpers` | input | bool | 1 |  | At least one of the 16 helper ids at +0xb8 is not -1. |
| `burn` | input | int | 4 | 0..100 | Damage for this call: 2 * gm_CalcWorkMinutesBetween(+0x60, now) / 6. The budget loses burn * (1 + rain * 0.002 * 0.7). |
| `stage` | internal | int | 0 | 0..3 | Byte +0xb4: number of fire stages lit, 0 to 3. he_StartHausbrand sets 0. |
| `fuel` | internal | int | 40 |  | +0xb0: fire budget. he_StartHausbrand scales the creator's value by the capped distance to the nearest kind 3 building. 40 is a simulator default. |
| `damage` | output | int | 0 |  | Condition points removed through gm_AdjustGebaeudeCondition. |
| `effects` | output | int | 0 |  | Fire effect scripts started (specialEvents hausbrand script, named brand_he_<serial>_<stage>). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunHausbrand` | C source | RELOC | GOLDTL `0x0056cfc0` | [`he_RunHausbrand.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunHausbrand.c) |
| `he_StartHausbrand` | C source | RELOC | GOLDTL `0x0056ce70` | [`he_StartHausbrand.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartHausbrand.c) |

## Sub-machines

- [Hausbrand fire stage counter](action-hausbrand-stage.md): Byte +0xb4 of a Hausbrand action counts the fire stages lit so far. Each call of he_RunHausbrand in action_state 0 lights the next stage on the building and increments the byte; at 3 the action moves on to burning. Kind 0x4f is HE_EVT_BRAND (event: fire) in he_ActionNames.

## Notes

- he_RunHausbrand.c:267 zeroes the local building pointer after the burn step and reloads it only inside the helper loop when a helper id is not -1. The test at line 303 (fuel > 0 and building pointer set) therefore fails when no helper is registered, and the fire ends after one burn step. The C body is status RELOC in GOLDTL, so this is the native behavior.
- cm_SendSetHE(-1, action) is a network command; the machine applies the state at once and folds the wait into blocked.
- When the building is not found in state 0 on the master instance with stage 1, the helper search still runs with a null building pointer (he_RunHausbrand.c:197-201). gm_FindNearestBuildingByKind (RELOC, GOLDTL 0x00504c90) returns 0 at once for a null building, so the loop is skipped and no helper is stored.
- he_StartHausbrand resets the 16 helper ids to -1, sets stage 0 and frees the record when the building is not found.
- GOLD 0x00564c50 (2304 bytes, STUB) was compared with GOLDTL 0x0056cfc0 (2300 bytes): the instructions agree apart from addresses, d3_FindSceneObjectGold in place of d3_FindSceneObject, the CRT helpers, 4 bytes of trailing nop padding, and the looped fire voice read from scene object +0x20c (0x00565515) instead of +0x210 (0x0056d885), which the C source already selects with HAUSBRAND_VOICE_FIELD. GOLDDETL 0x00552fc0 is RELOC.
