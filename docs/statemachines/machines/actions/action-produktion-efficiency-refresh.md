# Produktion hourly efficiency refresh counter

Generated from [`data/actions/action-produktion-efficiency-refresh.json`](../../data/actions/action-produktion-efficiency-refresh.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Produktion (workshop production) action](action-produktion.md)

A byte counter at +0xd0 of the Produktion record adds up worked minutes. When it has reached 60 at the start of a state 1 pass, the action recomputes the average worker efficiency (+0xd4) and the favor bonus (+0xcc), recounts the workers and resets the counter. Kind 0x04 is HE_PRODUKTION (production) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-produktion-efficiency-refresh)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `e[0xd0] (unsigned byte)` |

Reviewed: a second reader compared every transition with the code.

![Produktion hourly efficiency refresh counter](../../svg/actions/action-produktion-efficiency-refresh.svg)

```mermaid
stateDiagram-v2
    state "Counting worked minutes" as s0
    state "Refresh due" as s1
    [*] --> s0
    s0 --> s1: tick [((minutes + elapsed) & 0xff) ≥ 60]
    s0 --> s0: tick [((minutes + elapsed) & 0xff) ＜ 60]
    s1 --> s1: tick [elapsed ≥ 60]
    s1 --> s0: tick [elapsed ＜ 60]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Counting worked minutes |  | initial | minutes < 60 at the last test. |  |
| Refresh due |  | normal | minutes >= 60: the next pass recomputes. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Counting worked minutes | tick | `((minutes + elapsed) & 0xff) >= 60` | Refresh due | An hour of work has accumulated, so the workers' efficiency is recalculated on the next pass. The elapsed work minutes are added if positive. | `minutes = (minutes + elapsed) & 0xff` | `gm_CalcElapsedWorkMinutes` | `0x0057201e` |
| 1 | Counting worked minutes | tick | `((minutes + elapsed) & 0xff) < 60` | Counting worked minutes | Less than an hour of work has accumulated, so the efficiency values stay as they are. | `minutes = (minutes + elapsed) & 0xff` | `gm_CalcElapsedWorkMinutes` | `0x0057201e` |
| 2 | Refresh due | tick | `elapsed >= 60` | Refresh due | Recompute, reset to 0, then add this pass's minutes. | `minutes = elapsed & 0xff`<br>`refreshes++` | `cm_RequestCopyEntityData` `gm_LookupEntityRecordById` `gm_GetEntityHealthRatio` `gm_GetEntitySkill` `ahm_CalcRecipeProductivityBonus` `gm_HasActiveSpecialObject` `he_HasZigeunerAction0x9f` `gm_CountBuildingWorkers` `gm_CalcAvgEntityFavor` `gm_CalcElapsedWorkMinutes` | `0x00571ff0` |
| 3 | Refresh due | tick | `elapsed < 60` | Counting worked minutes | For each of the 8 worker ids at +0x8c: health ratio, times (skill 1 + 0.5) for worker types 27 and 28 (0.01 if their +0x1b4 bit 0 is set), times the recipe bonus if +0x1cc bit 2 is set, times 1.25 if the house holds object 0x2ba. The average goes to +0xd4, times 0.9 if he_HasZigeunerAction0x9f. Favor bonus +0xcc = (average favor - 0.5) * 0.25. When the building's work intensity level is not 2, cm_RequestCopyEntityData(owner, worker, 2 - level, 0) is sent per worker. | `minutes = elapsed`<br>`refreshes++` | `cm_RequestCopyEntityData` `gm_LookupEntityRecordById` `gm_GetEntityHealthRatio` `gm_GetEntitySkill` `ahm_CalcRecipeProductivityBonus` `gm_HasActiveSpecialObject` `he_HasZigeunerAction0x9f` `gm_CountBuildingWorkers` `gm_CalcAvgEntityFavor` | `0x00571ff0` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | state 1 pass | One pass through the main part of state 1 (building found, no pending command). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `elapsed` | input | int | 10 | 0..255 | gm_CalcElapsedWorkMinutes(+0x60, gm_GameTime, 0) for this pass. |
| `minutes` | internal | int | 0 | 0..255 | Counter byte +0xd0. Wraps at 256 in the game. |
| `refreshes` | output | int | 0 |  | Number of efficiency recomputations. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunProduktion` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00571870` | [`he_RunProduktion.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunProduktion.c) |

## Notes

- Native evidence: test `cmp byte ptr [ebp + 0xd0], 0x3c; jb` at 0x571e44, reset at 0x571ff0, add at 0x57201e. The per-worker factors were read instruction by instruction between 0x571e51 and 0x571ffd and agree with the C body: skill + 0.5 (double 0x662908), 0.01 stored directly (0x3c23d70a at 0x571efc), 1.25 (float 0x664144), 0.9 (float 0x664090), (favor - 0.5) * 0.25 (doubles 0x662908, 0x662ad8). The divisor counts every worker id that is not -1, also those that no longer resolve (0x571eb8 jumps to the increment).
- This counter runs inside state 1 of action-produktion. That state's `machine` link points to action-produktion-work-cycle, so this machine is linked through its parent only.
