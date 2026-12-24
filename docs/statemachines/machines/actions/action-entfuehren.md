# Entfuehren (kidnapping) action, kind 0x3c

Generated from [`data/actions/action-entfuehren.json`](../../data/actions/action-entfuehren.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs a kidnapping by up to 8 henchmen (entity ids at +0x8c). State 0 sends them to the staging building (+0xb0), state 1 waits until all of them are there, state 2 rolls the attempt against the victim (+0xac) and either locks the victim into the hideout building (+0xb4) and spawns the hostage action 0x3d, or hurts the henchmen. Any failed lookup writes -1, and the -1 / -2 handler sends the henchmen home and frees the record. Kind 0x3c is HE_ENTFUEHREN (kidnap) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-entfuehren)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 17 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Entfuehren (kidnapping) action, kind 0x3c](../../svg/actions/action-entfuehren.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "0 Send henchmen" as s1
    state "1 Wait for arrival" as s2
    state "2 Attempt" as s3
    state "-1 / -2 Cancelled" as s4
    state "Freed" as s5
    [*] --> s0
    s0 --> s4: start [start_blocked]
    s0 --> s1: start [!start_blocked]
    s1 --> s4: tick [!staging_found]
    s1 --> s2: tick [staging_found]
    s2 --> s4: tick [!staging_found]
    s2 --> s2: tick [staging_found && !all_arrived]
    s2 --> s3: tick [staging_found && all_arrived]
    s3 --> s4: tick [!lookups_ok]
    s3 --> s4: tick [lookups_ok && victim_held]
    s3 --> s4: tick [lookups_ok && !victim_held && victim_protected]
    s3 --> s4: tick [lookups_ok && !victim_held && !victim_protected…]
    s3 --> s5: tick [lookups_ok && !victim_held && !victim_protected…]
    s3 --> s5: tick [lookups_ok && !victim_held && !victim_protected…]
    s4 --> s5: tick
    s1 --> s4: cancel
    s2 --> s4: cancel
    s3 --> s4: cancel
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | Record allocated, start handler not yet run. action_state is 0. |  |
| 0 Send henchmen | `0` | normal | Assigns each henchman to this action and starts movement to the staging building. |  |
| 1 Wait for arrival | `1` | normal | Polls every 10 minutes until all henchmen are at the staging building. |  |
| 2 Attempt | `2` | normal | One call resolves the kidnapping. |  |
| -1 / -2 Cancelled | `-1` | normal | Abort path. The next call cancels the henchmen's character actions. Only while the staging building still exists does it walk them to its entrance and release their action slots; if the building is gone the henchmen stay linked to the freed record. Then the record is freed. |  |
| Freed |  | final | The kidnapping is over. A kidnapped victim is now handled by the hostage action 0x3d. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start | `start_blocked` | -1 / -2 Cancelled | The kidnapping cannot go ahead: the hideout is in use, or the victim is already targeted or held. Writes -1 to +0x70 (he_StartEntfuehren:15,19), then sets +0x52 to now + 1 second. | `result = 3` | `he_StartHandlungSearch` `he_fn_Handlung` `gm_StartFilteredEntitySearch` `gm_LookupEntityRecordById` `gm_AddTime` | `he_StartEntfuehren:15` |
| 1 | Created | start | `!start_blocked` | 0 Send henchmen | The kidnapping is on and the henchmen leave in a moment. Sets +0x52 to now + 1 second (gm_AddTime(t, 0, 0, 1)). |  | `gm_AddTime` | `he_StartEntfuehren:21` |
| 2 | 0 Send henchmen | tick | `!staging_found` | -1 / -2 Cancelled | Staging building (he_RunEntfuehren:23) or its entry query (he_RunEntfuehren:28) missing. | `result = 3` | `gm_StartFilteredEntitySearch` `gm_SetupEntityQuery` | `he_RunEntfuehren:23` |
| 3 | 0 Send henchmen | tick | `staging_found` | 1 Wait for arrival | For each id at +0x8c that is not -1: he_AssignActionSlot(0, 0, entity index, action), cancel its actions, ch_StartMovement to the staging building with tag "Entfuehren". Next call at now + 30 minutes. |  | `gm_LookupEntityRecordById` `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` | `he_RunEntfuehren:52` |
| 4 | 1 Wait for arrival | tick | `!staging_found` | -1 / -2 Cancelled | The staging building disappeared while the henchmen were walking, so the kidnapping is aborted. | `result = 3` | `gm_SearchTable67` | `he_RunEntfuehren:57` |
| 5 | 1 Wait for arrival | tick | `staging_found && !all_arrived` | 1 Wait for arrival | A henchman is not there yet: next call at now + 10 minutes. |  | `gm_IsEntityAtBuilding` `gm_AddTime` | `he_RunEntfuehren:78` |
| 6 | 1 Wait for arrival | tick | `staging_found && all_arrived` | 2 Attempt | Next call at now + 1 second. |  | `gm_IsEntityAtBuilding` `gm_AddTime` | `he_RunEntfuehren:74` |
| 7 | 2 Attempt | tick | `!lookups_ok` | -1 / -2 Cancelled | The victim, the acting dynasty or the hideout building no longer exists, so the kidnapping is aborted. | `result = 3` |  | `he_RunEntfuehren:240` |
| 8 | 2 Attempt | tick | `lookups_ok && victim_held` | -1 / -2 Cancelled | The victim is already held as a hostage, so the kidnapping is aborted before the henchmen move. | `result = 3` |  | `he_RunEntfuehren:88` |
| 9 | 2 Attempt | tick | `lookups_ok && !victim_held && victim_protected` | -1 / -2 Cancelled | Henchmen were already sent to the hideout. If the acting dynasty is a player (entity_state 6 or 7) it gets text 0xff4 with message kind 0x5fa. | `result = 3` | `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_GetBuildingTechEffect` `gm_RandomFloat01` `gm_HasActiveSpecialObject` `he_PostEntityMessage` | `he_RunEntfuehren:123` |
| 10 | 2 Attempt | tick | `lookups_ok && !victim_held && !victim_protected && roll_success && cell_occupied` | -1 / -2 Cancelled | The roll succeeded but the hideout already holds a hostage, so the kidnapping is aborted without a message. | `result = 3` |  | `he_RunEntfuehren:128` |
| 11 | 2 Attempt | tick | `lookups_ok && !victim_held && !victim_protected && roll_success && !cell_occupied` | Freed | Moves the victim (if it has a character object) into the hideout cell object 0x65 with tag "dummy_EINGANG_ZELLE", posts text 0x19bc to the kidnapper and 0x19be to the victim when each is a human player (entity_state 6 or 7), and 0x19c0 to every other human player only when the victim's entity_state is 6 or 5 (he_RunEntfuehren:166), writes the victim id into building +0x65, blocks the victim (cm_SendBlockCharacter(id, 5, 0)), queues action kind 0x3d through cm_SendCopyEntityData, releases the henchmen's slots and frees the record (he_RunEntfuehren:237). | `result = 1` | `cm_RequestChrMoveToUniverse` `he_MessageBoxQuickjump` `he_PostEntityMessage` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `cm_SendBlockCharacter` `cm_SendCopyEntityData` `he_AssignActionSlot` `he_FreeAction` | `he_RunEntfuehren:178` |
| 12 | 2 Attempt | tick | `lookups_ok && !victim_held && !victim_protected && !roll_success` | Freed | Posts texts 0x19bd (kidnapper) and 0x19bf (victim), applies a health loss of gm_RandomMod(max) * 0.7 + max * 0.5 to each henchman (max is the float at entity +0x1c), releases their slots and frees the record (he_RunEntfuehren:237). | `result = 2` | `he_PostEntityMessage` `gm_RandomMod` `gm_ApplyEntityHealthDelta` `he_AssignActionSlot` `he_FreeAction` | `he_RunEntfuehren:196` |
| 13 | -1 / -2 Cancelled | tick |  | Freed | Abort cleanup: every henchman still found drops what it does. If the staging building (+0xb0) still exists they walk back to it and lose their link to this action (he_AssignActionSlot); if it is gone neither happens (he_RunEntfuehren:255-268). The record is released. |  | `cm_SendCancelCharacterActions` `ch_StartMovement` `he_AssignActionSlot` `he_FreeAction` | `he_RunEntfuehren:273` |
| 14 | 0 Send henchmen | cancel |  | -1 / -2 Cancelled | The kidnapping is called off before the henchmen leave. Other code writes -1 or -2. | `result = 3` |  | `he_RunEntfuehren:242` |
| 15 | 1 Wait for arrival | cancel |  | -1 / -2 Cancelled | The kidnapping is called off while the henchmen gather. Other code writes -1 or -2; the next call sends them back and releases them. | `result = 3` |  | `he_RunEntfuehren:242` |
| 16 | 2 Attempt | cancel |  | -1 / -2 Cancelled | The kidnapping is called off just before the attempt, so the victim stays free. Other code writes -1 or -2. | `result = 3` |  | `he_RunEntfuehren:242` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | he_StartEntfuehren(action) | Start handler, runs once when the action is registered. |
| `tick` | he_RunEntfuehren(action) | One call from he_RunQueuedActions through the handler table. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `start_blocked` | input | bool | 0 |  | he_StartEntfuehren: another kind 0x3c action has the same hideout (+0xb4) or victim (+0xac), or the hideout already holds a hostage (building +0x65 != -1), or the victim is already a hostage (entity +0x1b1 != 0). |
| `staging_found` | input | bool | 1 |  | State 0: gm_StartFilteredEntitySearch(1, 1, +0xb0) and gm_SetupEntityQuery both succeed. State 1: gm_SearchTable67(+0xb0) succeeds. |
| `all_arrived` | input | bool | 0 |  | State 1: every listed henchman that has a character instance passes gm_IsEntityAtBuilding for the staging building. |
| `lookups_ok` | input | bool | 1 |  | State 2: victim (+0xac), the house entity of the acting dynasty and the hideout building (+0xb4) were all found. |
| `victim_held` | input | bool | 0 |  | State 2: victim byte +0x1b1 is nonzero (already a hostage). |
| `victim_protected` | input | bool | 0 |  | State 2: gm_HasActiveSpecialObject(victim, 0x17c) is nonzero. |
| `roll_success` | input | bool | 1 |  | State 2: (tech effect 0xf * 0.01 + 1.0) * ((count * 0.1 + 1.0) * average henchman byte +0x83) / victim byte +0x83 > gm_RandomFloat01() + 0.5. |
| `cell_occupied` | input | bool | 0 |  | State 2: hideout building field +0x65 is not -1. |
| `result` | output | int | 0 | 0 = running, 1 = victim kidnapped, action 0x3d queued, 2 = attempt failed, henchmen hurt, 3 = aborted | Outcome of the action. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunEntfuehren` | C source | RELOC | GOLDTL `0x00568ed0` | [`he_RunEntfuehren.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunEntfuehren.c) |
| `he_StartEntfuehren` | C source | RELOC | GOLDTL `0x00568df0` | [`he_StartEntfuehren.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartEntfuehren.c) |

## Sub-machines

- [Entfuehren: create decision (kind 0x3c)](he-start-entfuehren.md): Create handler of the Entfuehren (kidnapping) action. The record is marked cancelled when the victim or the holding building is already used by another kidnapping, when the hideout already holds a captive (building field +0x65 not -1), or when the victim is already held or jailed (hours-blocked byte +0x1b1 nonzero). Kind 0x3c is HE_ENTFUEHREN (kidnap) in he_ActionNames. Create step of the parent machine action-entfuehren.

## Notes

- GOLDTL 0x00568ed0 and GOLD 0x00560bf0 are RELOC. GOLDDETL 0x0054ef10 has the same size (2088 bytes); its disassembly has the same instructions and jump table targets as GOLDTL, ignoring absolute addresses (the two calls to the float-to-integer helper go to that edition's copy, 0x00605618 instead of 0x0064d228). The machine holds for all three editions.
- The header comment in he_RunEntfuehren that speaks of a trade window does not describe this code.
- The queued kind 0x3d action is action-entfuehrung-hostage.
- -2 is never written by this function or its start handler; the cancel event covers external writers of -1 and -2.
