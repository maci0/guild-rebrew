# Action 0x93 cemetery worker script cycle

Generated from [`data/actions/action-0x93-friedhof-worker-cycle.json`](../../data/actions/action-0x93-friedhof-worker-cycle.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs kind 0x93, registered by he_RegisterFriedhofHandlers and kept alive by gm_BeginPlayerTurn (which searches for it). It cycles through four phases forever. Phase 0 walks every building of type 0x1d and randomly sets the script flag on idle workers or spawns a kind 0x94 action for them, phase 1 randomly clears the flag again, phases 2 and 3 are 30 minute pauses.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-0x93-friedhof-worker-cycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 6 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Action 0x93 cemetery worker script cycle](../../svg/actions/action-0x93-friedhof-worker-cycle.svg)

```mermaid
stateDiagram-v2
    state "0 Assign" as s0
    state "1 Release" as s1
    state "2 Pause A" as s2
    state "3 Pause B" as s3
    state "-2 Owner invalid" as s4
    state "Freed" as s5
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: tick
    s1 --> s2: tick
    s2 --> s3: tick
    s3 --> s0: tick
    any_state --> s4: cancel
    s4 --> s5: tick
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Assign | `0` | initial | First due at 6:00 (sim_SetSyncParams(due_time, 6, 0, 0) in he_StartAction0x93). |  |
| 1 Release | `1` | normal | Workers flagged in the previous phase are at their scripted task. This phase sends some of them back to normal work. |  |
| 2 Pause A | `2` | normal | First half hour of rest before the cycle starts again. Nothing happens to the workers. |  |
| 3 Pause B | `3` | normal | Second half hour of rest. The next dispatch starts a new round of assignments. |  |
| -2 Owner invalid | `-2` | normal | The record's owner slot is no longer valid, so the cemetery workers get no more tasks from this cycle. Set by he_CancelInvalidBuildingAction. |  |
| Freed |  | final | The cemetery worker cycle has stopped. he_FreeAction cleared the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Assign | tick |  | 1 Release | Per worker of each type 0x1d building: roll r. r > 0.75 + tech effect 0x15 * 0.0025 sets the script flag if it is clear and the assigned action kind (+0x180) is 4, 0x8c or 0x8d. Else r > 0.5 with no assigned action and relation > -gm_RandomMod(0x4a) requests a kind 0x94 action. Next due in 20 + gm_RandomMod(0x14) minutes. | `set_passes++` | `gm_StartFilteredEntitySearch` `gm_GetBuildingTechEffect` `gm_RandomFloat01` `he_SetEntityScriptFlag` `gm_GetEntityRelation` `cm_SendCopyEntityData` `gm_AddTime` | `0x0057b69e` |
| 1 | 1 Release | tick |  | 2 Pause A | Per flagged worker (not the owner) with assigned kind 4, 0x8c, 0x8d or 0: clear the flag when a roll exceeds 0.75, or when the owner is flagged and the worker has +0x184 set. Next due in 20 + gm_RandomMod(0x14) minutes. | `clear_passes++` | `gm_StartFilteredEntitySearch` `gm_FindBuildingOwner` `gm_RandomFloat01` `he_SetEntityScriptFlag` `gm_AddTime` | `0x0057b69e` |
| 2 | 2 Pause A | tick |  | 3 Pause B | The first half hour of rest is over and a second one follows. The cemetery workers are left alone. due_time = now + 30 minutes. |  | `gm_AddTime` | `0x0057b6e9` |
| 3 | 3 Pause B | tick |  | 0 Assign | The cycle is complete. In half an hour the cemetery workers are picked for tasks again. due_time = now + 30 minutes. | `cycles++` | `gm_AddTime` | `0x0057b730` |
| 4 | any state | cancel |  | -2 Owner invalid | The owner of this action no longer exists or its entity slot was reused. The framework marks the action as cancelled so the handler can clean up. Kind 0x93 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 5 | -2 Owner invalid | tick |  | Freed | The action is over. Its record is released and the slot can be reused. |  | `he_FreeAction` | `0x0057b743` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunDueActions dispatch | One call of the dispatch handler, made when gm_GameTime has passed due_time (+0x52). |
| `cancel` | he_CancelInvalidBuildingAction | The owner entity slot no longer matches the record or is empty: the framework writes action_state = -2 and due_time = now before the next dispatch. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cycles` | output | int | 0 |  | Completed 0 to 3 cycles. |
| `set_passes` | output | int | 0 |  | Phase 0 passes (he_SetEntityScriptFlag(worker, 1) or kind 0x94 spawn per worker by random roll) (see character-script-flag). |
| `clear_passes` | output | int | 0 |  | Phase 1 passes (he_SetEntityScriptFlag(worker, 0) by random roll) (see character-script-flag). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunAction0x93` | native disassembly | RELOC | GOLDTL `0x0057b390` | [`he_RunAction0x93.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunAction0x93.c) |
| `he_StartAction0x93` | C source | RELOC | GOLDTL `0x0057b330` | [`he_StartAction0x93.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartAction0x93.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- The jump table at 0x0057b758 (state + 2, six entries: -2 and -1 to 0x57b742, 0 to 0x57b3b7, 1 to 0x57b573, 2 to 0x57b6ac, 3 to 0x57b6f7), every write to +0x70 (0x57b69e inc, 0x57b6e9 inc, 0x57b730 zero), the gm_AddTime arguments and the call order of both loops were checked against the disassembly and agree with the C body.
- The floating point comparisons were checked in the GOLDTL disassembly and agree with the C body: phase 0 computes tech effect * [0x662a70] (float 0.0025) + [0x662a6c] (float 0.75) once per building (0x57b3fb, 0x57b432), sets the script flag when gm_RandomFloat01() is above that sum (fcom at 0x57b441) and otherwise tries the kind 0x94 request when the roll is above [0x662908] (double 0.5, 0x57b48a); phase 1 clears the flag when the roll is above 0.75 (0x57b606) or the owner condition holds.
- In phase 0 a type 0x1d building whose owner slot (+0x27) is 0xffff jumps to 0x57b566, which tests the same building pointer again and goes back to 0x57b3cf without calling gm_FindNextFilteredEntity, so the loop never ends and the game hangs in this dispatch. The C body (he_RunAction0x93:17-55, the advance only inside the if) has the same endless loop. Whether a type 0x1d building can have no owner in play was not checked.
- The record is created with owner -1 in normal use, so the cancel event is not expected in play; state -1 takes the same free path as -2 (jump table entry 1) but has no writer in this function and is left out of the state list.
