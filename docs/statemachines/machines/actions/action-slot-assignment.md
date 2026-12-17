# Character to action assignment (he_AssignActionSlot)

Generated from [`data/actions/action-slot-assignment.json`](../../data/actions/action-slot-assignment.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Tracks which action record a character (entity slot) is currently working on. he_AssignActionSlot detaches the character from the old action, lets the old action react (recount workers, cancel, or free), attaches the character to the new action and syncs the new action kind to all peers.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-slot-assignment)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 14 | `gm_EntitySlotTable[index].assigned_action` |

Reviewed: a second reader compared every transition with the code.

![Character to action assignment (he_AssignActionSlot)](../../svg/actions/action-slot-assignment.svg)

```mermaid
stateDiagram-v2
    state "No action" as s0
    state "Working on an action" as s1
    state "Old action reacts" as s2
    state "Attach and sync" as s3
    [*] --> s0
    s0 --> s0: assign [new_kind == 0]
    s0 --> s1: assign
    s1 --> s2: assign
    s1 --> s2: clear
    s2 --> s3: [old_class == 1]
    s2 --> s3: [old_class == 2 && !actors_left]
    s2 --> s3: [old_class == 2]
    s2 --> s3: [old_class == 3]
    s2 --> s3: [old_class == 4 && old_state_lt3]
    s2 --> s3: [old_class == 4]
    s2 --> s3: [old_class == 5 && !actors_left]
    s2 --> s3
    s3 --> s1: [keep]
    s3 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No action |  | initial | The character is not listed as participant of any action record. |  |
| Working on an action |  | normal | The entity slot points at an action record and the character is in that record's actor list. |  |
| Old action reacts |  | choice | The character has been removed from the old action's actor list. What the old action does next depends on its kind. |  |
| Attach and sync |  | choice | The character is added to the new action, if any, and the new kind is sent to all peers. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No action | assign | `new_kind == 0` | No action | The record handed in has kind 0 (already freed). A running pause script is still asked to exit and the character is added to the record's actor list, but the slot is not changed and nothing is synced. |  | `evt_FindScriptById` `evt_RequestScriptExit` `he_AddActionActor` | `0x005294e7` |
| 1 | No action | assign |  | Working on an action | An idle character starts an action. If the character is running an idle scene script (its script matches the string "pause" at 0x006a2e70 or "Pause" at 0x006a2e68), that script is asked to exit first. Worker kinds get their building's worker count refreshed. | `synced_kind = new_kind`<br>`old_result = 0` | `evt_FindScriptById` `evt_RequestScriptExit` `he_AddActionActor` `gm_CountBuildingWorkers` `cm_BeginPacketFieldDelta` `cm_AppendCommandSyncField` `cm_SendSetAttribute` | `0x0052949f` |
| 2 | Working on an action | assign |  | Old action reacts | The character switches to another action. It is first removed from the old one. | `keep = 1`<br>`old_result = 0` | `he_RemoveActionActor` | `0x00529348` |
| 3 | Working on an action | clear |  | Old action reacts | The character stops working. It is removed from the old action's actor list. | `keep = 0`<br>`old_result = 0` | `he_RemoveActionActor` | `0x00529348` |
| 4 | Old action reacts | automatic | `old_class == 1` | Attach and sync | Production style jobs (mining, production, searching) only lose a worker: the building's worker count is recomputed and the job goes on. |  | `gm_CountBuildingWorkers` | `0x00529372` |
| 5 | Old action reacts | automatic | `old_class == 2 && !actors_left` | Attach and sync | Herb or animal gathering (kinds 20, 21, 140) lost its last gatherer: the building's worker count is refreshed and the action is cancelled for all peers, due now. | `old_result = 2` | `gm_CountBuildingWorkers` `he_CountActionActors` `cm_SendSetHE` | `0x0052941a` |
| 6 | Old action reacts | automatic | `old_class == 2` | Attach and sync | Gathering still has other gatherers. Only the building's worker count is refreshed. |  | `gm_CountBuildingWorkers` `he_CountActionActors` | `0x005293db` |
| 7 | Old action reacts | automatic | `old_class == 3` | Attach and sync | A shared building action (kinds 22 training, 136, 137, 141, 143) is freed at once as soon as one character leaves it. | `old_result = 3` | `he_FreeAction` | `0x0052943f` |
| 8 | Old action reacts | automatic | `old_class == 4 && old_state_lt3` | Attach and sync | Harvesting (kind 40) in an early phase cannot go on without its worker: the character's scene script is stopped and the action is cancelled with a direct write of -1, due now. | `old_result = 1` | `evt_FindScriptById` `evt_RequestScriptExit` | `0x005293ca` |
| 9 | Old action reacts | automatic | `old_class == 4` | Attach and sync | Harvesting already in a late phase (state 3 or more): only the scene script is stopped, the action finishes by itself. |  | `evt_FindScriptById` `evt_RequestScriptExit` | `0x0052939d` |
| 10 | Old action reacts | automatic | `old_class == 5 && !actors_left` | Attach and sync | A raid style action (kinds 72 Ueberfall, 73 Angriff, 117 Raubzug, 161) lost its last participant and is cancelled for all peers; its own handler then runs its cleanup. The due time is not reset. While other participants remain it goes on. | `old_result = 2` | `he_CountActionActors` `cm_SendSetHE` | `0x00529434` |
| 11 | Old action reacts | automatic |  | Attach and sync | Other kinds do not react when a participant leaves. |  |  | `0x00529494` |
| 12 | Attach and sync | automatic | `keep` | Working on an action | The character joins the new action and its kind is broadcast as the character's current activity. If the new record has kind 0 the slot keeps pointing at the old record and nothing is sent (0x005294e3). | `synced_kind = new_kind != 0 ? new_kind : synced_kind` | `he_AddActionActor` `gm_CountBuildingWorkers` `cm_SendSetAttribute` | `0x0052949f` |
| 13 | Attach and sync | automatic |  | No action | The character is idle again. Kind 0 is broadcast and the slot pointer is cleared. | `synced_kind = 0` | `cm_BeginPacketFieldDelta` `cm_AppendCommandSyncField` `cm_SendSetAttribute` | `0x00529509` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `assign` | he_AssignActionSlot(.., action) | A start or run handler puts the character on a different action record. Passing the record the slot already holds is a no-op (0x00529193). |
| `clear` | he_AssignActionSlot(.., 0) | The character is released: by a finished action, by cm_ExChangePlayerHe when the player sends the character elsewhere, or by the worker training dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `old_class` | input | int | 0 | 0 = any other kind, 1 = kinds 3, 4, 8, 9 (Abbau, Produktion, Suchen, ResourceSuchen), 2 = kinds 20, 21, 140 (Kraeuter, Getier, 140), 3 = kinds 22, 136, 137, 141, 143, 4 = kind 40 (Ernten), 5 = kinds 72, 73, 117, 161 | Group of the old action's kind, as routed by the native jump table at 0x0052951c. |
| `actors_left` | input | bool | 0 |  | he_CountActionActors(old) is above 0 after this character was removed. |
| `old_state_lt3` | input | bool | 1 |  | The old action's action_state is below 3. |
| `new_kind` | input | int | 3 | 0..166 | Kind byte of the new action record. 0 means the record passed in is already freed. |
| `keep` | internal | bool | 0 |  | The slot will point at an action after this call. |
| `old_result` | output | int | 0 | 0 = left alone or only recounted, 1 = action_state set to -1, 2 = cm_SendSetHE(-1) sent, 3 = freed | What happened to the old action. |
| `synced_kind` | output | int | 0 | 0..166 | Kind byte sent to all peers as entity attribute 0x180. 0 means idle. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_AssignActionSlot` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00529160` | [`he_AssignActionSlot.c`](../../../../src/Develop/DieGildeAddOn/game/he_AssignActionSlot.c) |
| `cm_ExChangePlayerHe` | C source | RELOC | GOLDTL `0x004cc4c0` | [`cm_ExChangePlayerHe.c`](../../../../src/Develop/DieGildeAddOn/command/cm_ExChangePlayerHe.c) |

## Notes

- he_AssignActionSlot is SIZE_MISMATCH in all three client editions. The machine was read from GOLDTL 0x00529160 (1296 bytes). The jump table at 0x0052951c with index bytes at 0x00529534 routes the kind groups to the blocks modelled here, as the C body does; call order, the second jump table at 0x005295d4 and the direct write of -1 to +0x70 agree with the C. GOLDDETL 0x00512370 has the same instructions and the same index bytes (only two library call targets differ). GOLD 0x005242a0 has the same index bytes and case blocks; it differs only in register choice and in the stride of one table in the scene object part (992 bytes against 988 in GOLDTL, 0x005243a8 to 0x00524409).
- Not modelled: when a scene object is passed (walking into a building), 0x005291c0 to 0x00529330 resolve the scene context, test the building's opening hours for the season (types 4, 0x13 and 0x1d are always open) and queue two character actions (0x33 and 0x39, tagged sv_ChangePlayerHE) that move the character into that scene, then stop the character's current script.
- Index 0x300 or above returns at once (0x00529167).
- Kind names for groups 3 and for kinds 140 and 161 were not all traced; they are listed by number.
