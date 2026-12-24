# Action 0x95 alchemist recipe research

Generated from [`data/actions/action-0x95-ahm-unlock-recipe.json`](../../data/actions/action-0x95-ahm-unlock-recipe.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs kind 0x95, registered as erforschen (research) by he_RegisterAhmHandlers. The alchemist at +0xac researches a random unknown recipe (+0xb0). Work time (+0xb4) counts down only during opening hours and while the lab object 0x24b is free; when it reaches zero the recipe is unlocked and the owner is told.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x95-ahm-unlock-recipe)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 11 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x95 alchemist recipe research](../../svg/actions/action-0x95-ahm-unlock-recipe.svg)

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
    s2 --> s4: tick
    s1 --> s1: tick [lab_busy]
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
| -2 Invalid | `-2` | normal | Written by the handler itself when the alchemist is gone or ahm_CheckFlag fails (this kind has no research subject check), or by he_CancelInvalidBuildingAction. |  |
| Freed |  | final | The research has ended and the alchemist is free for other work. he_FreeAction cleared the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Being created | create | `start_ok` | 0 Working | The alchemist goes to the lab and starts to research a recipe nobody in the house knows yet. Stores the result and duration, stamps the time and attaches the record to the alchemist with he_AssignActionSlot. |  | `gm_LookupEntityRecordById` `ahm_PickRandomUnknownRecipe` `ahm_CalcUnlockDuration` `gm_AddTime` `gm_QueryEntities` `he_AssignActionSlot` `d3snd_PlayWorkerOrderVoice` | `he_StartAhmUnlockRecipe:18` |
| 1 | Being created | create |  | Freed | The alchemist is missing, or the lab has no free recipe slot or no unknown recipe left, so the research order is dropped at once. |  | `gm_LookupEntityRecordById` `ahm_PickRandomUnknownRecipe` `he_FreeAction` | `he_StartAhmUnlockRecipe:29` |
| 2 | 0 Working | tick | `!valid` | -2 Invalid | The alchemist is gone or left the profession. The order is abandoned. |  |  | `he_RunAhmUnlockRecipe:12` |
| 3 | 1 Work done | tick | `!valid` | -2 Invalid | The alchemist is gone or left the profession before the result was applied. The work is lost. |  |  | `he_RunAhmUnlockRecipe:12` |
| 4 | -2 Invalid | automatic |  | Freed | The abandoned order is removed in the same handler call. |  | `he_FreeAction` | `he_RunAhmUnlockRecipe:49` |
| 5 | 0 Working | tick | `!open` | 0 Working | Closed: restamp and retry in 1 hour. |  | `gm_AddTime` | `he_RunAhmUnlockRecipe:46` |
| 6 | 1 Work done | tick | `!open` | 1 Work done | The work is finished but the lab is closed. The result is handed over when it opens again. |  | `gm_AddTime` | `he_RunAhmUnlockRecipe:46` |
| 7 | 1 Work done | tick |  | Freed | Notify the owner, apply the result, detach the alchemist, free. | `completed = 1` | `gm_QueryEntities` `he_NotifyDomizil01` `ahm_UnlockSlotRecipe` `he_AssignActionSlot` `he_FreeAction` | `he_RunAhmUnlockRecipe:23` |
| 8 | 0 Working | tick | `lab_busy` | 0 Working | Restamp and retry in 15 minutes. |  | `gm_AddTime` | `he_RunAhmUnlockRecipe:30` |
| 9 | 0 Working | tick | `minutes_left <= 5` | 1 Work done | The last minutes of work are done. The result will be applied on the next dispatch. | `minutes_left = 0` | `gm_GetElapsedMinutes` `gm_AddTime` | `he_RunAhmUnlockRecipe:41` |
| 10 | 0 Working | tick |  | 0 Working | Five more minutes of lab work are counted off the remaining time. | `minutes_left -= 5` | `gm_GetElapsedMinutes` `gm_AddTime` | `he_RunAhmUnlockRecipe:36` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartAhmUnlockRecipe | Create handler, run once by he_CreateEventFromRequest. |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `start_ok` | input | bool | 1 |  | The create handler found the alchemist and ahm_PickRandomUnknownRecipe returned a recipe (the lab has a free recipe slot and some recipe is not yet in it). There is no check on the duration. |
| `valid` | input | bool | 1 |  | Alchemist record found and ahm_CheckFlag != 0. |
| `open` | input | bool | 1 |  | Current hour is inside gm_BuildingOpenHours..gm_BuildingCloseHours for the season. |
| `lab_busy` | input | bool | 0 |  | ahm_HasActiveLabFeature(home building, 0x24b) != 0: the lab object is in use, work pauses. |
| `minutes_left` | internal | int | 15 | 0.. | Remaining work minutes. The simulator burns 5 per step. |
| `completed` | output | bool | 0 |  | 1 after the result was applied and the owner notified. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAhmUnlockRecipe` | C source | RELOC | GOLDTL `0x00575ab0` | [`he_RunAhmUnlockRecipe.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAhmUnlockRecipe.c) |
| `he_StartAhmUnlockRecipe` | C source | RELOC | GOLDTL `0x005759b0` | [`he_StartAhmUnlockRecipe.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAhmUnlockRecipe.c) |

## Notes

- These handlers have no replica check and no cm_SendSetHE: every peer steps its own copy from local time. The -2 state is consumed in the same call that writes it (the write and the free are in one handler pass); the model shows it as a state so the cancel path is visible.
- State 1 is checked before the lab busy test (he_RunAhmUnlockRecipe:17,28), so a finished research completes even while the lab is in use. Refine (0x96) orders the two tests the other way.
- State -1 also frees the record (he_RunAhmUnlockRecipe:14).
