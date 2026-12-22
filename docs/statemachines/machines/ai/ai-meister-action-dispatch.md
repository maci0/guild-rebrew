# Meister action dispatch (ai_DispatchMeisterAction)

Generated from [`data/ai/ai-meister-action-dispatch.json`](../../data/ai/ai-meister-action-dispatch.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Meister production planning pass](ai-master-production.md)

A workshop master (Meister) hands out one planned job to its idle workers. The action context names the job kind, the goods and how many workers the job should get. Four kinds build a group message themselves; mining, production and search jobs (3 Abbau, 4 Produktion, 8 Suchen) first look for an already running action of that kind for the same goods and either start a new one or attach free workers to the running one. Every call counts in ctx[7]; assigned workers count in ctx[8].

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-meister-action-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 7 | 10 | `actionCtx[7], actionCtx[8]` |

Reviewed: a second reader compared every transition with the code.

![Meister action dispatch (ai_DispatchMeisterAction)](../../svg/ai/ai-meister-action-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Job planned" as s0
    state "Harvest jobs sent (0x28)" as s1
    state "Group job sent" as s2
    state "Nothing sent" as s3
    state "New action started" as s4
    state "Workers attached" as s5
    state "Workers withdrawn" as s6
    state "any state" as any_state
    [*] --> s0
    any_state --> s3: dispatch [kind == 0x28 && free_workers ＞ 0 && quota ＞ 0 &…]
    any_state --> s1: dispatch [kind == 0x28]
    any_state --> s3: dispatch [(kind == 0x14 || kind == 0x15 || kind == 0x8c) …]
    any_state --> s3: dispatch [(kind == 0x14 || kind == 0x15 || kind == 0x8c) …]
    any_state --> s2: dispatch [kind == 0x14]
    any_state --> s2: dispatch [kind == 0x15]
    any_state --> s2: dispatch [kind == 0x8c]
    any_state --> s4: dispatch [!running]
    any_state --> s5: dispatch
    any_state --> s6: cancel
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Job planned |  | initial | The context describes a job that has not been handed out in this call. |  |
| Harvest jobs sent (0x28) |  | normal | One message per free worker, each bound to a free workshop record. |  |
| Group job sent |  | normal | One message listing the chosen workers was sent (kinds 0x14, 0x15, 0x8c). |  |
| Nothing sent |  | normal | No worker was free, the goods id was 0, or no free record existed. |  |
| New action started |  | normal | Kinds 3, 4, 8: no running action existed, a new one was requested without workers; they are attached on a later call. |  |
| Workers attached |  | normal | Kinds 3, 4, 8: free workers were put on the running action with he_AssignActionSlot. |  |
| Workers withdrawn |  | normal | Workers were taken off actions whose goods are no longer wanted. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | dispatch | `kind == 0x28 && free_workers > 0 && quota > 0 && !free_slot` | Nothing sent | Harvest job but the workshop has no free plant record: the dispatch ends early and the call counter is not increased. | `sent = 0` |  | `0x00488030` |
| 1 | any state | dispatch | `kind == 0x28` | Harvest jobs sent (0x28) | Each idle worker gets its own message of kind 0x28 until the quota is reached. Running 0x28 actions for the same goods reduce the quota. | `sent = min(free_workers, quota)`<br>`assigned += sent`<br>`calls++` | `he_StartHandlungSearch` `plt_FindRecordById` `cm_SendCopyEntityData` | `0x00488165` |
| 2 | any state | dispatch | `(kind == 0x14 \|\| kind == 0x15 \|\| kind == 0x8c) && (free_workers == 0 \|\| quota == 0)` | Nothing sent | A group job with nobody free is not sent. | `sent = 0`<br>`calls++` |  | `0x004882de` |
| 3 | any state | dispatch | `(kind == 0x14 \|\| kind == 0x15 \|\| kind == 0x8c) && !goods` | Nothing sent | A group job without goods is not sent, but the workers collected for it were already counted in ctx[8], so they count as assigned although no message went out. | `sent = 0`<br>`assigned += min(free_workers, quota)`<br>`calls++` |  | `0x004882e6` |
| 4 | any state | dispatch | `kind == 0x14` | Group job sent | Herb gathering (Kraeuter, 0x14): the workers are sent out together, the message names the goods and the workshop's main room. | `sent = 1`<br>`assigned += min(free_workers, quota)`<br>`calls++` | `gm_FindBuildingPrimarySlot` `cm_SendCopyEntityData` | `0x0048819b` |
| 5 | any state | dispatch | `kind == 0x15` | Group job sent | Catching vermin (Getier, 0x15): like 0x14 but the message also names the workshop's object 0xdd, or the main room when it has none. | `sent = 1`<br>`assigned += min(free_workers, quota)`<br>`calls++` | `gm_QueryEntities` `gm_FindBuildingPrimarySlot` `cm_SendCopyEntityData` | `0x004882f0` |
| 6 | any state | dispatch | `kind == 0x8c` | Group job sent | Raw material search (Rohstoffsuchen, 0x8c): a group message with the goods id only. | `sent = 1`<br>`assigned += min(free_workers, quota)`<br>`calls++` | `gm_QueryEntities` `cm_SendCopyEntityData` | `0x004884a7` |
| 7 | any state | dispatch | `!running` | New action started | No action for these goods is running, so a new one is requested. Kind 4 names the workshop and a source, kind 8 the workshop and a store, kind 3 both stores. | `sent = 1`<br>`calls++` | `he_StartHandlungSearch` `he_fn_Handlung` `cm_SendCopyEntityData` | `0x004886a8` |
| 8 | any state | dispatch |  | Workers attached | The action is running; idle workers are assigned to it up to the quota. | `sent = 0`<br>`assigned += min(free_workers, quota)`<br>`calls++` | `gm_QueryEntities` `gm_FindBuildingPrimarySlot` `he_AssignActionSlot` | `0x0048886b` |
| 9 | any state | cancel |  | Workers withdrawn | For each running action of the kind whose goods plan lacks the keep bit (bit 8 for kinds 3 and 4, bit 0x10 for kind 8) the workers assigned to it are released. |  | `he_StartHandlungSearch` `he_fn_Handlung` `he_AssignActionSlot` | `ai_CancelBlockedActions.c:32` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `dispatch` | ai_DispatchMeisterAction(ctx) | The production planner dispatches one planned job. |
| `cancel` | ai_CancelBlockedActions(meister, kind) | The planner withdraws workers from running jobs whose goods plan no longer wants them. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 4 | 3 = 3 Abbau (mining), 4 = 4 Produktion, 8 = 8 Vorkommen suchen (search a deposit), 20 = 0x14 gather herbs, 21 = 0x15 catch vermin, 40 = 0x28 harvest a plant, 140 = 0x8c search raw materials | ctx[0], the action kind. |
| `running` | input | bool | 0 |  | Kinds 3, 4, 8: an action of this kind for the same goods is already running at the workshop. |
| `free_workers` | input | int | 2 | 0..12 | Idle workers of the workshop that are at home. |
| `free_slot` | input | bool | 1 |  | Kind 0x28: a free record exists in the workshop's 64 entry table. |
| `goods` | input | bool | 1 |  | The goods id in the context is nonzero. |
| `quota` | input | int | 2 | 0..12 | Workers this call may assign: total / divisor, plus the remainder on the first call. |
| `calls` | internal | int | 0 |  | ctx[7], number of dispatch calls for this plan. |
| `assigned` | internal | int | 0 |  | ctx[8], workers assigned so far. |
| `sent` | output | int | 0 |  | Messages sent in this call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_DispatchMeisterAction` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00487f90` | [`ai_DispatchMeisterAction.c`](../../../../src/Develop/DieGildeAddOn/game/ai_DispatchMeisterAction.c) |
| `ai_CancelBlockedActions` | C source | RELOC | GOLDTL `0x00487e60` | [`ai_CancelBlockedActions.c`](../../../../src/Develop/DieGildeAddOn/game/ai_CancelBlockedActions.c) |

## Notes

- ai_DispatchMeisterAction is SIZE_MISMATCH in all editions (GOLD 0x004889e0, GOLDTL 0x00487f90, GOLDDETL 0x00476e60). Confirmed in the GOLDTL disassembly: the kind tests (0x28, 0x14, 0x15, 0x8c, then 4, 8, 3), the callee order in each branch, the writes to ctx[7] (+0x1c) and ctx[8] (+0x20), and the he_AssignActionSlot loop at the end.
- Read from the C body only: the message field offsets. The quota formula (ctx[6] / ctx[5], plus ctx[6] % ctx[5] when ctx[5] > 1 and ctx[7] == 0) and the worker filter (same home building, alive byte +0x165, no current job +0x17c, located in the home building) were checked natively in the 0x14 and attach paths (0x00488272-0x004882c3, 0x004887ae-0x00488885). The attach path for kinds 3, 4 and 8 omits the location test (+0x184), so workers away from the building are attached too.
- In ai_CancelBlockedActions the C sets 'found' when the plan flag is NOT set (ai_CancelBlockedActions.c:39). The function is RELOC in GOLDTL and GOLDDETL. The in game meaning of plan bits 8 and 0x10 is described in the ai-master-production machines.
- The job names come from the handlers of the action kinds, documented in the actions slice.
- Callers by source search: ai_PlanMasterProduction, ai_RunResourceMaster, ai_RunWorkshopMaster, ai_StartMeisterProduction, ai_UpdateMeisterBuilding.
