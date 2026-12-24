# Friedhof (graveyard) theft action

Generated from [`data/actions/action-friedhof-steal.json`](../../data/actions/action-friedhof-steal.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

One-shot action. If the target entity (+0xac) has a home building and its relation to the building's dynasty is -26 or lower, one random item is taken from the building's storage object (type 0x2a, else 0x116) through cm_SendSellObjekt and the acting dynasty gets text 0x414b. The record is freed in the same call in every case.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-friedhof-steal)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 5 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Friedhof (graveyard) theft action](../../svg/actions/action-friedhof-steal.svg)

```mermaid
stateDiagram-v2
    state "0 Pending" as s0
    state "-1 / -2 Cancelled" as s1
    state "Freed" as s2
    [*] --> s0
    s0 --> s2: tick [!target_ok]
    s0 --> s2: tick [target_ok && item_found]
    s0 --> s2: tick [target_ok && !item_found]
    s1 --> s2: tick
    s0 --> s1: cancel
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Pending | `0` | initial | Positive states make the handler return without doing anything. |  |
| -1 / -2 Cancelled | `-1` | normal | The next call frees the record. |  |
| Freed |  | final | The theft has been tried, with or without loot. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Pending | tick | `!target_ok` | Freed | The target is gone, homeless, or not disliked enough by the building's dynasty, so nothing is taken and the record is released. |  | `gm_LookupEntityRecordById` `gm_GetEntityRelation` `he_FreeAction` | `he_RunFriedhofStealAction:26` |
| 1 | 0 Pending | tick | `target_ok && item_found` | Freed | One random item disappears from the storage of the target's home building, and the acting dynasty is told. cm_SendSellObjekt(-1, storage id, item, 1, town, 0), text 0x414b (argument order depends on main_GetLanguage), quickjump message kind 0x5f2 with tag "_NACHRICHTEN_FRIEDHOF_06", then he_FreeAction (he_RunFriedhofStealAction:90). | `stolen = 1` | `gm_QueryEntities` `gm_NextEntityQueryMatch` `gm_RandomMod` `gm_GetSeasonPrice` `cm_SendSellObjekt` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `he_FreeAction` | `he_RunFriedhofStealAction:47` |
| 2 | 0 Pending | tick | `target_ok && !item_found` | Freed | The building has no storage object or it is empty, so nothing is taken and the record is released. |  | `gm_QueryEntities` `he_FreeAction` | `he_RunFriedhofStealAction:90` |
| 3 | -1 / -2 Cancelled | tick |  | Freed | The cancelled action is released on its next call; nothing else happens. |  | `he_FreeAction` | `he_RunFriedhofStealAction:16` |
| 4 | 0 Pending | cancel |  | -1 / -2 Cancelled | Code outside this handler cancels the action by writing -1 or -2 to action_state. |  |  | `he_RunFriedhofStealAction:14` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunFriedhofStealAction(action) | One call from he_RunQueuedActions through the handler table. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `target_ok` | input | bool | 1 |  | Target entity and its home building exist and gm_GetEntityRelation(building slot, target index) <= -26. |
| `item_found` | input | bool | 1 |  | A storage object exists and holds at least one item. |
| `stolen` | output | bool | 0 |  | cm_SendSellObjekt was called for one item. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunFriedhofStealAction` | C source | RELOC | GOLDTL `0x0057b7a0` | [`he_RunFriedhofStealAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunFriedhofStealAction.c) |
| `he_StartFriedhofStealAction` | C source | EXACT | GOLDTL `0x0057b770` | [`he_StartFriedhofStealAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartFriedhofStealAction.c) |

## Notes

- GOLD 0x00573290, GOLDTL 0x0057b7a0 and GOLDDETL 0x00561600 are RELOC with the same size.
- he_StartFriedhofStealAction copies the 14-byte time at +0x44 to +0x52 (he_StartFriedhofStealAction:3). The handler pair is registered in he_RegisterFriedhofHandlers:26.
- The writer of -1 / -2 is outside this function.
