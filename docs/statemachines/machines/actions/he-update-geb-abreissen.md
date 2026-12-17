# GebAbreissen (demolish building) action

Generated from [`data/actions/he-update-geb-abreissen.json`](../../data/actions/he-update-geb-abreissen.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 0x20. The start handler marks the building, state 0 sends everyone who has it as home to a fallback public building, state 1 informs the other players and requests the demolition. Kind 0x20 is HE_GEB_ABREISSEN (demolish a building) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-update-geb-abreissen)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 6 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![GebAbreissen (demolish building) action](../../svg/actions/he-update-geb-abreissen.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "0 Evict occupants" as s1
    state "1 Demolish" as s2
    state "-1 / -2 End requested" as s3
    state "Freed" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: start
    s1 --> s1: step [!bld_found]
    s1 --> s2: step
    s2 --> s4: step
    s3 --> s4: step
    any_state --> s3: cancel
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | The action record exists but its start handler has not run yet. |  |
| 0 Evict occupants | `0` | normal | The Gebaeude (building) is marked for demolition. Everyone who lives or works there must leave first. |  |
| 1 Demolish | `1` | normal | The occupants have been given time to leave. The building is now torn down and the other players are told. |  |
| -1 / -2 End requested | `-1, -2` | normal | End or cancel was requested. The next handler call cleans up and frees the record. |  |
| Freed |  | final | The demolition is done or was called off. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start |  | 0 Evict occupants | The owner has ordered the demolition and the building is marked for it. Bit 0x400 is set in the building word at +0x5a when the building exists; due time is now. action_state keeps its allocation value 0. |  | `gm_StartFilteredEntitySearch` `cm_RequestChangeBits` | `he_StartGebAbreissen.c:17` |
| 1 | 0 Evict occupants | step | `!bld_found` | 0 Evict occupants | The building cannot be found right now, so the eviction waits. |  |  | `he_UpdateGebAbreissen.c:53` |
| 2 | 0 Evict occupants | step |  | 1 Demolish | For each of the 768 entity slots whose +0x16c points at the building: cancels its running event when it has one, and when gm_FindFallbackPublicBuilding returns a place starts a movement named GebAbreissen to it (an occupant without a fallback stays where it is). Next call after 5 minutes. |  | `gm_StartFilteredEntitySearch` `cm_RequestCancelEntityEvent` `gm_FindFallbackPublicBuilding` `ch_StartMovement` `gm_AddTime` | `he_UpdateGebAbreissen.c:72` |
| 3 | 1 Demolish | step |  | Freed | Message 0x1c52 to every player slot (type 6 or 7) other than the owner, then the destroy request. Skipped when the building is gone or of category 0xf. | `demolished = bld_found && !is_cat_0f` | `gm_StartFilteredEntitySearch` `io_FormatTextBuffer` `he_PostEntityMessage` `cm_RequestDestroyBuilding` `he_FreeAction` | `he_UpdateGebAbreissen.c:94` |
| 4 | -1 / -2 End requested | step |  | Freed | The demolition was called off; the record is removed and the building stays. |  | `he_FreeAction` | `he_UpdateGebAbreissen.c:98` |
| 5 | any state | cancel |  | -1 / -2 End requested | Another part of the game cancels the action (the record owner no longer exists, the building is gone or the player aborted). The handler sees -1 or -2 on its next call. |  |  | `he_UpdateGebAbreissen.c:96` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | start handler | The start handler runs once when the record is created. |
| `step` | handler call | One call of the run handler, made when the due time at +0x52 is reached. |
| `cancel` | cancel (-1 / -2) | action_state is set to -1 or -2 from outside (cm_ExSetHE or a cancel request). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `bld_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch finds the building (+0xac). |
| `is_cat_0f` | input | bool | 0 |  | The building prototype category is 0xf. |
| `demolished` | output | bool | 0 |  | cm_RequestDestroyBuilding was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_UpdateGebAbreissen` | C source | RELOC | GOLDTL `0x00564210` | [`he_UpdateGebAbreissen.c`](../../../../src/Develop/DieGildeAddOn/game/he_UpdateGebAbreissen.c) |
| `he_StartGebAbreissen` | C source | RELOC | GOLDTL `0x005641b0` | [`he_StartGebAbreissen.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartGebAbreissen.c) |

## Notes

- The cancel path does not clear bit 0x400 that the start handler set.
- The source file carries an ADDRESS annotation for GOLDDETL only; functions.tsv lists GOLDTL 0x00564210 as RELOC.
- Registered in he_RegisterActionHandlers.c:164.
