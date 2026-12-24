# Action 0x96 alchemist recipe refinement

Generated from [`data/actions/action-0x96-ahm-refine-recipe.json`](../../data/actions/action-0x96-ahm-refine-recipe.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs kind 0x96, registered as erforschen (research) by he_RegisterAhmHandlers. The alchemist at +0xac improves a known recipe (+0xb0) by the step stored at +0xb4. Work time (+0xb8) counts down only during opening hours and while the lab object 0x24b is free; then the recipe slot value is raised and the owner is told.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x96-ahm-refine-recipe)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 12 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x96 alchemist recipe refinement](../../svg/actions/action-0x96-ahm-refine-recipe.svg)

```mermaid
stateDiagram-v2
    state "Being created" as s0
    state "0 Working" as s1
    state "1 Work done" as s2
    state "-2 Invalid" as s3
    state "Freed" as s4
    [*] --> s0
    s0 --> s1: create [start_ok]
    s0 --> s4: create
    s1 --> s3: tick [!valid]
    s2 --> s3: tick [!valid]
    s3 --> s4
    s1 --> s1: tick [!open]
    s2 --> s2: tick [!open]
    s1 --> s1: tick [lab_busy]
    s2 --> s2: tick [lab_busy]
    s2 --> s4: tick
    s1 --> s2: tick [minutes_left ≤ 5]
    s1 --> s1: tick
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Being created |  | initial | The request for this action was accepted and its create handler is about to run once. |  |
| 0 Working | `0` | normal | Dispatched every 5 minutes; the elapsed minutes since the last stamp are subtracted from the remaining time. |  |
| 1 Work done | `1` | normal | Result is applied on the next dispatch inside opening hours. |  |
| -2 Invalid | `-2` | normal | Written by the handler itself when the alchemist or the research subject is gone, or by he_CancelInvalidBuildingAction. |  |
| Freed |  | final | The work on the recipe has ended and the alchemist is free again. he_FreeAction cleared the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Being created | create | `start_ok` | 0 Working | The alchemist goes to the lab and starts to improve a recipe already known. Stores the result and duration, stamps the time and attaches the record to the alchemist with he_AssignActionSlot. |  | `gm_LookupEntityRecordById` `ahm_FindRecipePrototypeByKey` `ahm_CalcResearchStep` `gm_AddTime` `gm_QueryEntities` `he_AssignActionSlot` `d3snd_PlayWorkerOrderVoice` | `he_StartAhmRefineRecipe:16` |
| 1 | Being created | create |  | Freed | The alchemist is missing, the recipe key +0xb0 has no prototype, or the research step is not positive, so the research order is dropped at once. |  | `gm_LookupEntityRecordById` `ahm_FindRecipePrototypeByKey` `ahm_CalcResearchStep` `he_FreeAction` | `he_StartAhmRefineRecipe:28` |
| 2 | 0 Working | tick | `!valid` | -2 Invalid | The alchemist left the profession or the subject of the research disappeared. The order is abandoned. |  |  | `he_RunAhmRefineRecipe:14` |
| 3 | 1 Work done | tick | `!valid` | -2 Invalid | The alchemist left the profession or the subject of the research disappeared before the result was applied. The work is lost. |  |  | `he_RunAhmRefineRecipe:14` |
| 4 | -2 Invalid | automatic |  | Freed | The abandoned order is removed in the same handler call. |  | `he_FreeAction` | `he_RunAhmRefineRecipe:55` |
| 5 | 0 Working | tick | `!open` | 0 Working | Closed: restamp and retry in 1 hour. |  | `gm_AddTime` | `he_RunAhmRefineRecipe:52` |
| 6 | 1 Work done | tick | `!open` | 1 Work done | The work is finished but the lab is closed. The result is handed over when it opens again. |  | `gm_AddTime` | `he_RunAhmRefineRecipe:52` |
| 7 | 0 Working | tick | `lab_busy` | 0 Working | Restamp and retry in 15 minutes. |  | `gm_AddTime` | `he_RunAhmRefineRecipe:21` |
| 8 | 1 Work done | tick | `lab_busy` | 1 Work done | Restamp and retry in 15 minutes. |  | `gm_AddTime` | `he_RunAhmRefineRecipe:21` |
| 9 | 1 Work done | tick |  | Freed | Notify the owner, apply the result, detach the alchemist, free. | `completed = 1` | `gm_QueryEntities` `he_NotifyDomizil03` `ahm_RequestSetMatchingSlotValue` `he_AssignActionSlot` `he_FreeAction` | `he_RunAhmRefineRecipe:36` |
| 10 | 0 Working | tick | `minutes_left <= 5` | 1 Work done | The last minutes of work are done. The result will be applied on the next dispatch. | `minutes_left = 0` | `gm_GetElapsedMinutes` `gm_AddTime` | `he_RunAhmRefineRecipe:47` |
| 11 | 0 Working | tick |  | 0 Working | Five more minutes of lab work are counted off the remaining time. | `minutes_left -= 5` | `gm_GetElapsedMinutes` `gm_AddTime` | `he_RunAhmRefineRecipe:42` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartAhmRefineRecipe | Create handler, run once by he_CreateEventFromRequest. |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `start_ok` | input | bool | 1 |  | The create handler found the alchemist and a positive result to work toward. |
| `valid` | input | bool | 1 |  | Alchemist found, ahm_CheckFlag != 0 and ahm_FindRecipeSlot(alchemist, +0xb0) != 0. |
| `open` | input | bool | 1 |  | Current hour is inside gm_BuildingOpenHours..gm_BuildingCloseHours for the season. |
| `lab_busy` | input | bool | 0 |  | ahm_HasActiveLabFeature(home building, 0x24b) != 0: the lab object is in use, work pauses. |
| `minutes_left` | internal | int | 15 | 0.. | Remaining work minutes. The simulator burns 5 per step. |
| `completed` | output | bool | 0 |  | 1 after the result was applied and the owner notified. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAhmRefineRecipe` | C source | RELOC | GOLDTL `0x00575e10` | [`he_RunAhmRefineRecipe.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAhmRefineRecipe.c) |
| `he_StartAhmRefineRecipe` | C source | RELOC | GOLDTL `0x00575cf0` | [`he_StartAhmRefineRecipe.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAhmRefineRecipe.c) |

## Notes

- These handlers have no replica check and no cm_SendSetHE: every peer steps its own copy from local time. The -2 state is consumed in the same call that writes it (the write and the free are in one handler pass); the model shows it as a state so the cancel path is visible.
- Unlike 0x95 and 0x97 this handler tests only -2 at he_RunAhmRefineRecipe:16, so a record in state -1 is not freed: inside opening hours with the lab object free it falls through he_RunAhmRefineRecipe:24,39 and returns without rescheduling; otherwise it is rescheduled by 15 minutes (lab busy) or 1 hour (closed).
