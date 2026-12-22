# Gebaeude renovieren (renovate a building) action

Generated from [`data/actions/action-gebaeude-reparieren.json`](../../data/actions/action-gebaeude-reparieren.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x1c, Gebaeude reparieren (repair a building). While action_state is 0 each call converts the minutes since the last call into condition points, adds them to the building and subtracts them from the remaining work at +0xb0. When the work is used up it posts a message and sets action_state to -1; the next call clears the building's repair bit and frees the record. Kind 0x1c is HE_GEB_RENOVIEREN (renovate a building) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-gebaeude-reparieren)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 5 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Gebaeude renovieren (renovate a building) action](../../svg/actions/action-gebaeude-reparieren.svg)

```mermaid
stateDiagram-v2
    state "0 Repairing" as s0
    state "-1 / -2 Ending" as s1
    state "Freed" as s2
    [*] --> s0
    s0 --> s2: tick [!building_found]
    s0 --> s0: tick [building_found && work_left - step ＞ 0]
    s0 --> s1: tick [building_found && work_left - step ≤ 0]
    s1 --> s2: tick
    s0 --> s1: cancel
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Repairing | `0` | initial | The building is under repair and gains condition bit by bit. he_StartGebaeudeReparieren set the repair bit, set the times +0x44, +0x52 and +0x60 to now and planned the next call 10 minutes later. |  |
| -1 / -2 Ending | `-1` | normal | Written by this function on completion (-1) or from outside (-1 or -2). |  |
| Freed |  | final | The repair work has ended. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Repairing | tick | `!building_found` | Freed | Building is gone: free at once. The repair bit is not cleared on this path. |  | `gm_StartFilteredEntitySearch` `he_FreeAction` | `he_RunGebaeudeReparieren.c:40` |
| 1 | 0 Repairing | tick | `building_found && work_left - step > 0` | 0 Repairing | Apply the points, store now in +0x60 and schedule the next call 10 minutes later. | `work_left -= step`<br>`repaired += step` | `gm_GetElapsedMinutes` `gm_AdjustGebaeudeCondition` `gm_AddTime` | `he_RunGebaeudeReparieren.c:48` |
| 2 | 0 Repairing | tick | `building_found && work_left - step <= 0` | -1 / -2 Ending | The repair is finished and a player owner is told. The work at +0xb0 is used up: format text 0x17cb, show the quickjump box (sound _NACHRICHTEN_HS_68) to a player house, set action_state = -1. | `work_left -= step`<br>`repaired += step`<br>`message_id = house_is_player ? (owner_flag ? 0x60b : 0x5f6) : 0` | `gm_AdjustGebaeudeCondition` `gm_FindBuildingOwner` `io_FormatTextBuffer` `he_MessageBoxQuickjump` | `he_RunGebaeudeReparieren.c:75` |
| 3 | -1 / -2 Ending | tick |  | Freed | The building no longer counts as under repair. Clear the repair bit (cm_RequestChangeBits(id, 0x5a, 2, 0, 4)) if the building still exists, then free. | `repair_bit = building_found ? 0 : repair_bit` | `gm_StartFilteredEntitySearch` `cm_RequestChangeBits` `he_FreeAction` | `he_RunGebaeudeReparieren.c:82` |
| 4 | 0 Repairing | cancel |  | -1 / -2 Ending | The repair is broken off; the condition gained so far stays. Other code writes -1 or -2. |  |  | `he_RunGebaeudeReparieren.c:34` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunGebaeudeReparieren(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled or aborted. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0xac) finds the building. |
| `step` | input | int | 10 | 0..100 | Condition points for this call: (int)(elapsed minutes since +0x60 * 0.1 + 0.5). |
| `house_is_player` | input | bool | 1 |  | action->house is not 0xffff and the house entity slot has state 6 or 7. Gates the completion message. |
| `owner_flag` | input | bool | 0 |  | Building owner exists, its byte +2 is 1 and bit 0 of +0x1b4 is set. Selects message 0x60b instead of 0x5f6 (see character-script-flag). |
| `work_left` | internal | int | 30 |  | f_b0 (+0xb0): remaining repair points. The start value is set by the code that creates the action; 30 is a simulator default. |
| `repaired` | output | int | 0 |  | Total points passed to gm_AdjustGebaeudeCondition. |
| `repair_bit` | output | bool | 1 |  | Mask 4 of building attribute 0x5a. Set by he_StartGebaeudeReparieren, cleared when the action ends. |
| `message_id` | output | int | 0 | 0 = none, 1526 = 0x5f6, 1547 = 0x60b | Message id of the completion box. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunGebaeudeReparieren` | C source | RELOC | GOLDTL `0x005639a0` | [`he_RunGebaeudeReparieren.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunGebaeudeReparieren.c) |
| `he_StartGebaeudeReparieren` | C source | RELOC | GOLDTL `0x00563850` | [`he_StartGebaeudeReparieren.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartGebaeudeReparieren.c) |

## Notes

- action_state values below -2 or above 0 make the function return without doing anything (he_RunGebaeudeReparieren.c:31, :35).
- he_StartGebaeudeReparieren frees the record immediately when the building is not found; in that case the machine never starts.
- he_StartGebaeudeReparieren also stores an estimated end time at +0xb8, scaled by the house entity mode (0.4 for mode 9 and above, 0.6 for 8, 0.8 for 7, else 1.0). he_RunGebaeudeReparieren does not read it.
- GOLD 0x0055b780 and GOLDDETL 0x00549b70 are the same function, status RELOC.
