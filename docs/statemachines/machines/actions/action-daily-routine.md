# Daily staff routine (HE_SIM_PERSONAL), action 0x3a

Generated from [`data/actions/action-daily-routine.json`](../../data/actions/action-daily-routine.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Moves employed characters between home and workplace once per day. The record is created with a due time of 06:15. In state 0 (morning) it sends workers to their workplace, one walking character per dispatch before opening time, workers of workplaces without a 3D object (or of the kind gm_CheckEntityType accepts) by direct placement at any hour, and everyone else by direct placement once the buildings open. In state 1 (evening, first due at closing time) it sends them home or to a Wirtshaus (tavern), and frees itself in the first dispatch more than two hours after closing. Each character is marked in its flag word +0x1c8 so it is handled once, see action-daily-routine-worker-flags.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-daily-routine)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 13 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Daily staff routine (HE_SIM_PERSONAL), action 0x3a](../../svg/actions/action-daily-routine.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Morning∶ send workers to work" as s1
    state "1 Evening∶ send workers home" as s2
    state "-2 Cancelled" as s3
    state "Record freed" as s4
    [*] --> s0
    s0 --> s1: create
    s1 --> s3: cancel
    s2 --> s3: cancel
    s3 --> s4: tick
    s1 --> s2: tick [hour ≥ open_hour]
    s1 --> s1: tick [walk_started]
    s1 --> s1: tick [early_place]
    s1 --> s1: tick
    s2 --> s4: tick [mode_bit7]
    s2 --> s4: tick [!same_day]
    s2 --> s4: tick [hour ＞ close_hour + 2]
    s2 --> s2: tick [walk_started]
    s2 --> s2: tick
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The request was accepted and a record slot filled, but the create handler of this action has not run yet. |  |
| 0 Morning: send workers to work | `0` | normal | Morning phase. Employees are brought from their homes to their workplaces before and at opening time. | [Daily routine per-worker flags (entity +0x1c8 bits 0x1000 and 0x800)](action-daily-routine-worker-flags.md) |
| 1 Evening: send workers home | `1` | normal | Evening phase. After closing time employees leave work for home or for a Wirtshaus (tavern). | [Daily routine per-worker flags (entity +0x1c8 bits 0x1000 and 0x800)](action-daily-routine-worker-flags.md) |
| -2 Cancelled | `-2` | normal | -1 shares the jump table target. |  |
| Record freed |  | final | The action is over. Its record slot is empty and can be reused by a new action. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create |  | 0 Morning: send workers to work | A new working day is prepared; the first workers leave home from 06:15. +0xb0 = 3, +0xac = 0, start time +0x44 = now, due = today at sim_SetSyncParams(6, 0xf, 0). |  | `gm_GetSeason` `sim_SetSyncParams` | `he_GetEntityReturnTarget.c:19` |
| 1 | 0 Morning: send workers to work | cancel |  | -2 Cancelled | The owner of the action no longer exists, so the framework marks the action as cancelled. Kind 0x3a is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction.c:74` |
| 2 | 1 Evening: send workers home | cancel |  | -2 Cancelled | The owner of the action no longer exists, so the framework marks the action as cancelled. Kind 0x3a is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction.c:74` |
| 3 | -2 Cancelled | tick |  | Record freed | Cleanup of a cancelled action: the record is released without further effect. |  | `he_FreeAction` | `0x00567fc4` |
| 4 | 0 Morning: send workers to work | tick | `hour >= open_hour` | 1 Evening: send workers home | The shops open, and every worker not yet there is put straight at the workplace entrance. Applies to every worker without flag 0x1000 whose return target differs from the current place; each is placed at dummy_EINGANG of the workplace and flagged. due = today at the closing hour, action_state = 1, +0xac = 0. | `rechecks += walk_started`<br>`all_at_work = 1` | `he_GetEntityReturnTarget` `cm_RequestCancelEntityEvent` `cm_RequestChrMoveToUniverse` `cm_RequestChrWalkToDummy` `sim_SetSyncParams` | `0x0056795d` |
| 5 | 0 Morning: send workers to work | tick | `walk_started` | 0 Morning: send workers to work | Before opening: the scan stops after the first worker it sends walking ("Go to work"). That needs hour < open_hour - 1, a workplace not owned by a human player (slot kind not 6 or 7), fewer than 0x20 characters from ch_CountCharacters(0, 0) and workplace and the building the worker is in closer than the float at 0x665ec4. due = now + 5 minutes. | `rechecks++` | `he_GetEntityReturnTarget` `ch_StartMovement` `gm_AddTime` | `0x00567834` |
| 6 | 0 Morning: send workers to work | tick | `early_place` | 0 Morning: send workers to work | Before opening, a worker whose workplace is accepted by gm_CheckEntityType or has no 3D object is put straight at dummy_EINGANG of the workplace and flagged 0x1000. Nobody walks, so the due time stays and the handler runs again on the next pass. |  | `he_GetEntityReturnTarget` `gm_CheckEntityType` `cm_RequestCancelEntityEvent` `cm_RequestChrMoveToUniverse` `cm_RequestChrWalkToDummy` | `0x005677b0` |
| 7 | 0 Morning: send workers to work | tick |  | 0 Morning: send workers to work | Nothing to move and not yet opening time. The due time is left unchanged, so the handler runs again on the next he_RunDueActions pass. |  |  | `0x00567860` |
| 8 | 1 Evening: send workers home | tick | `mode_bit7` | Record freed | The client mode flag with bit 7 is set; in that mode the evening phase is skipped and the routine ends. What the mode stands for is unknown. |  | `he_FreeAction` | `0x00567980` |
| 9 | 1 Evening: send workers home | tick | `!same_day` | Record freed | The calendar day changed since the routine was created, so this day's routine is stale and is dropped. |  | `he_FreeAction` | `0x00567991` |
| 10 | 1 Evening: send workers home | tick | `hour > close_hour + 2` | Record freed | Final sweep, in the first dispatch whose whole hour is above closing + 2 (native strict compare at 0x00567dc2): every remaining worker without flag 0x800 is placed at home (dummy_EINGANG, or dummy_TUER when no inner target exists) or at a tavern, flagged, then the record is freed. In the season whose closing hour is 21 this never happens, because the hour never exceeds 23; the record is then freed by the day check. | `rechecks += walk_started`<br>`all_sent_home = 1` | `he_GetEntityHomeTarget` `he_PickNearestWirtshaus` `cm_RequestChrMoveToUniverse` `cm_RequestChrWalkToDummy` `cm_RequestChangeBits` `he_FreeAction` | `0x00567fb1` |
| 11 | 1 Evening: send workers home | tick | `walk_started` | 1 Evening: send workers home | The shops have closed and workers leave for home or the Wirtshaus (tavern). Workers of buildings owned by human players are all sent in one pass ("Go home", or "Go to wirtshaus" when taverns exist, gm_AccumulateTyped2 > 0xc80 and gm_RandomMod(2) != 0). Other workers follow one per pass, and only in a pass where no player-owned workplace worker was handled. Each gets flag 0x800 and loses 0x1000. due = now + 5 minutes. | `rechecks++` | `gm_StartFilteredEntitySearch` `he_GetEntityHomeTarget` `gm_AccumulateTyped2` `gm_RandomMod` `he_PickNearestWirtshaus` `ch_StartMovement` `cm_RequestChangeBits` `gm_AddTime` | `0x00567d97` |
| 12 | 1 Evening: send workers home | tick |  | 1 Evening: send workers home | No one left to send and the final sweep time is not reached. |  |  | `0x00567dc9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartSimPersonal() | Create handler. |
| `tick` | he_RunDailyRoutine() | One dispatch from he_RunDueActions. |
| `cancel` | he_CancelInvalidBuildingAction() | The framework writes action_state = -2. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hour` | input | int | 6 | 0..23 | Low word of gm_GameTime+4 (current hour). |
| `open_hour` | input | int | 7 | 0..23 | gm_BuildingOpenHours[season] (float table at 0x696540, index from gm_GetSeason). |
| `close_hour` | input | int | 19 | 0..23 | gm_BuildingCloseHours[season] (float table at 0x696550). |
| `walk_started` | input | bool | 0 |  | This pass started at least one counted movement (a walk to work in state 0, any trip home in state 1). |
| `early_place` | input | bool | 0 |  | The morning scan met a worker away from work whose workplace (+0x16c) is accepted by gm_CheckEntityType or has no 3D object (+0x61 == 0). Such a worker is placed at the workplace at once, whatever the hour; this does not stop the scan and does not move the due time. |
| `same_day` | input | bool | 1 |  | First dword of gm_GameTime equals the dword at +0x44 stored by the create handler. |
| `mode_bit7` | input | bool | 0 |  | Bit 7 of gm_ClientModeFlags (byte 0x7747b0) is set. |
| `rechecks` | output | int | 0 |  | Number of times the due time was moved to now + 5 minutes for another pass. |
| `all_at_work` | output | bool | 0 |  | The opening time sweep placed every remaining worker at the workplace. |
| `all_sent_home` | output | bool | 0 |  | The final sweep placed every remaining worker at home or in a tavern. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunDailyRoutine` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00567590` | [`he_RunDailyRoutine.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunDailyRoutine.c) |
| `he_StartSimPersonal` | C source | RELOC | GOLDTL `0x00566fa0` | [`he_GetEntityReturnTarget.c`](../../../../src/Develop/DieGildeAddOn/game/he_GetEntityReturnTarget.c) |

## Sub-machines

- [Daily routine per-worker flags (entity +0x1c8 bits 0x1000 and 0x800)](action-daily-routine-worker-flags.md): Two bits in the flag word +0x1c8 of each character record that keep the daily routine from moving a worker twice. 0x1000 is set when the morning pass has sent the worker to work, 0x800 when the evening pass has sent it home. Both are cleared at the start of the next turn. gm_SimulatePoliticians sets and clears bit 0x1000 for office holders through the same word. Kind 0x3a is HE_SIM_PERSONAL (simulation of the staff) in he_ActionNames.

## Findings

Native code differs from the recovered C source here.

- he_RunDailyRoutine.c:98 stores the workplace pointer (+0x16c) in the walk counter, so the C loop would stop at the first worker away from work and reschedule; native (0x00567631 to 0x005677db) never writes that pointer to the counter and increments it only after a walk (0x00567788).
- he_RunDailyRoutine.c:273 runs the final sweep when hour >= close + 2; native at 0x00567dc2 (fcompp, test ah,5, jp) runs it only when close + 2 < hour.

## Notes

- he_RunDailyRoutine is SIZE_MISMATCH in GoldTL, GOLD and GoldDETL. Verified from the GoldTL disassembly: the jump table on action_state + 2 (0x00567fd8: -2 and -1 free, 0 and 1 as modelled), the single state write (0x0056795d), the three he_FreeAction sites, the hour comparisons against the open and close tables (the final sweep test differs, see findings), the day and mode tests at 0x00567979, the flag tests and writes (0x1000 and 0x800) and the order of all calls. Apart from the findings these agree with the C body.
- The per-entity filters of the five scan loops were checked in the GoldTL disassembly. Each loop walks the entity slots with esi at a fixed field (0x7f4e0c = slot +0x16c, 0x7f4e04 = +0x164, 0x7f4e24 = +0x184) and tests the employment bytes +0x164/+0x165, the workplace building +0x16c, +0x170 (final sweep only), the current place +0x184 and the flag word +0x1c8; the evening passes skip workplaces whose building prototype type is 4, 0x10 or 0x13. All five loops agree with the C body. The float constants are [0x665ec4] 7000.0 (distance limit, 0x00567711), [0x6628a0] 1.0 (one hour before opening, 0x0056773f) and [0x662918] 2.0 (two hours after closing, 0x00567dbc), as in the C body.
- Buildings whose prototype type is 4, 0x10 or 0x13 are skipped by the evening passes.
- In the evening pass for player owned workplaces the walk home with an inner target is skipped once 0x40 characters were handled in the pass; the character is still flagged.
- GOLD (0x0055f2b0) is 8 bytes longer (2656 against 2648). The difference was not examined.
- +0xac is written with the index of the last handled entity slot; no reader was found in this function.
- The tables hold whole hours: open 8, 7, 8, 9 and close 20, 21, 20, 19 for season 0 to 3 (floats at 0x696540 and 0x696550).
