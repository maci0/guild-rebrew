# Event 0x85: automatic building tour

Generated from [`data/actions/action-event-0x85.json`](../../data/actions/action-event-0x85.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

A town tour for a demo. Runs while the global he_Event0x85Enabled (0x007747f0) is nonzero; nothing in the shipped game writes that flag, so the action ends at once. When enabled it waits for the world HUD, sets the entity_type byte of its dynasty slot to 5, then on each call before hour 0x16 enters a random building of that dynasty or the market (d2_EnterBuildingObjekt). At hour 0x16 it sets the slot type to 6 and frees itself. Clearing the global forces state -1 on the next call.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-event-0x85)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 6 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Event 0x85: automatic building tour](../../svg/actions/action-event-0x85.svg)

```mermaid
stateDiagram-v2
    state "0 Wait for world view" as s0
    state "1 Touring" as s1
    state "2 End of day" as s2
    state "Freed" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s3: tick [!enabled]
    s0 --> s0: tick [enabled && !in_world]
    s0 --> s1: tick [enabled && in_world]
    s1 --> s2: tick [enabled && hour ≥ 0x16]
    s1 --> s1: tick [enabled && hour ＜ 0x16]
    s2 --> s3: tick [enabled]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Wait for world view | `0` | initial | The tour has not begun; the handler waits until the world view (HUD) is shown. |  |
| 1 Touring | `1` | normal | Each call enters one random building, then adds gm_RandomMod(2) to the short at +0x56 and sets +0x58 to gm_RandomMod(0x3c). |  |
| 2 End of day | `2` | normal | Hour 0x16 was reached; the next call ends the tour. |  |
| Freed |  | final | The tour is over. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | tick | `!enabled` | Freed | The automatic tour was switched off and stops at once. Writes action_state = -1 (line 32) and falls into the -1 case, which frees the record (line 71). The slot type is not restored on this path. |  | `he_FreeAction` | `he_RunEvent0x85.c:33` |
| 1 | 0 Wait for world view | tick | `enabled && !in_world` | 0 Wait for world view | The world view is not shown yet, so the tour keeps waiting. |  |  | `he_RunEvent0x85.c:37` |
| 2 | 0 Wait for world view | tick | `enabled && in_world` | 1 Touring | The world view is up: the dynasty slot is switched to kind 5 (computer dynasty) and the tour of buildings begins. | `slot_type = 5` |  | `he_RunEvent0x85.c:39` |
| 3 | 1 Touring | tick | `enabled && hour >= 0x16` | 2 End of day | It is hour 0x16 or later, so no more buildings are visited today. |  |  | `he_RunEvent0x85.c:44` |
| 4 | 1 Touring | tick | `enabled && hour < 0x16` | 1 Touring | The tour enters one random building of the dynasty, or the market. Collects up to 0x40 buildings of the dynasty plus gm_MarketEntity and picks one at random. With gm_RandomMod(4) != 0 and a non-market pick it enters at the building's primary slot or entry object, otherwise with -1. | `visits++` | `gm_StartFilteredEntitySearch` `gm_FindNextFilteredEntity` `gm_RandomMod` `gm_FindBuildingPrimarySlot` `gm_SetupEntityQuery` `d2_EnterBuildingObjekt` | `he_RunEvent0x85.c:64` |
| 5 | 2 End of day | tick | `enabled` | Freed | The tour ends: the dynasty slot is switched back to kind 6 (local human player) and the record is released. | `slot_type = 6` | `he_FreeAction` | `he_RunEvent0x85.c:69` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunEvent0x85(action) | One call from he_RunQueuedActions through the handler table. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `enabled` | input | bool | 1 |  | he_Event0x85Enabled (0x007747f0) != 0. Tested at the top of every call. GoldTL has only three reads of it (0x004e2ac1, 0x005403a5, 0x005703b0) and no write, so it is always 0 in the shipped game. |
| `in_world` | input | bool | 0 |  | gm_InWorldHud != 0. |
| `hour` | input | int | 8 | 0..23 | gm_GameTimeHour. |
| `slot_type` | output | int | 0 | 0 = unchanged, 5 = 5, 6 = 6 | entity_type written to the dynasty slot of the action. |
| `visits` | output | int | 0 |  | Number of d2_EnterBuildingObjekt calls. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunEvent0x85` | C source | RELOC | GOLDTL `0x005703b0` | [`he_RunEvent0x85.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunEvent0x85.c) |
| `he_StartEvent0x85` | C source | RELOC | GOLDTL `0x00570370` | [`he_StartEvent0x85.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartEvent0x85.c) |

## Notes

- GOLD 0x00568000, GOLDTL 0x005703b0 and GOLDDETL 0x00556370 are RELOC with the same size.
- The action is a town tour for a demo: the code gives no name, and its flag has no writer (byte scan of GoldTL: reads in cut_PlayBirthCutscene, gm_BeginPlayerTurn and he_RunEvent0x85 only), so in the shipped game it ends at once. he_Event0x85Enabled is also read in gm_BeginPlayerTurn.c:325 and cut_birth_death_events.c:149.
- Externally written -1 or -2 also free the record (he_RunEvent0x85.c:70); no writer was found in this slice.
- he_StartEvent0x85 sets +0x52 to gm_GameTime with the short at +0x56 = 7 and +0x58 = 0 (he_StartEvent0x85.c:11).
