# Building room upgrade (Gebaeude = building), kind 0x1f

Generated from [`data/actions/he-run-sell-gebaeude-objekt.json`](../../data/actions/he-run-sell-gebaeude-objekt.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

A building gets a new fitting or room upgrade five hours after the player orders it. Runs action kind 0x1f, HE_GEB_RAUM_UPGRADEN (upgrade a building room) in he_ActionNames. The create handler marks the building busy (state flag 0x80), state 0 gives the building one object of the ordered type (+0xb0) through cm_SendSellObjekt and clears the flag, state 1 reports the new object to the owner and frees the record. The C function name says sell because the delivery uses the sell command.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-sell-gebaeude-objekt)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 9 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Building room upgrade (Gebaeude = building), kind 0x1f](../../svg/actions/he-run-sell-gebaeude-objekt.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Upgrade pending" as s1
    state "1 Report" as s2
    state "-1/-2 Cancel requested" as s3
    state "Freed" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s4: create [!building_ok]
    s0 --> s1: create
    any_state --> s3: cancel
    s3 --> s4: step
    s1 --> s2: step [building_ok]
    s1 --> s2: step
    s2 --> s4: step [building_ok && object_present]
    s2 --> s4: step [building_ok]
    s2 --> s4: step
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The player ordered a room upgrade for a building. Before the create handler ran. |  |
| 0 Upgrade pending | `0` | normal | The building is marked busy and waits for its new object. Due 5 hours after creation, or 1 second when gm_AllEntitiesControllable is set. |  |
| 1 Report | `1` | normal | The new object was sent to the building. The next call tells the owner and ends the action. |  |
| -1/-2 Cancel requested | `-1, -2` | normal | A cancel or abort request is stored in action_state and is handled on the next call. Clears the busy bit and frees. |  |
| Freed |  | final | The action is over: he_FreeAction released the record and its slot can be reused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `!building_ok` | Freed | The building to upgrade no longer exists, so the order is dropped right away. |  | `he_FreeAction` | `he_StartSellGebaeudeObjekt.c:27` |
| 1 | Record allocated | create |  | 0 Upgrade pending | The building is marked as busy with a room upgrade. The building id is stored in f_10 and bit 0x80 set unless it is already set. | `busy_bit = 1` | `gm_AddTime` `cm_RequestChangeBits` | `he_StartSellGebaeudeObjekt.c:35` |
| 2 | any state | cancel |  | -1/-2 Cancel requested | Someone outside the handler asks the action to stop: the game cancels it (-1) or the entity's actions are cleared (-2). |  |  | `he_RunSellGebaeudeObjekt.c:104` |
| 3 | -1/-2 Cancel requested | step |  | Freed | Upgrade cancelled: the building's busy mark is removed so it can be used again. No object is added. | `busy_bit = 0` | `cm_RequestChangeBits` `he_FreeAction` | `he_RunSellGebaeudeObjekt.c:106` |
| 4 | 0 Upgrade pending | step | `building_ok` | 1 Report | The building receives one object of type +0xb0. cm_SendSellObjekt runs with destination = building, source = -1 (nobody), count 1, the active town and price 0. Bit 0x80 is cleared. | `delivery_sent = 1`<br>`busy_bit = 0` | `cm_SendSellObjekt` `cm_RequestChangeBits` | `he_RunSellGebaeudeObjekt.c:64` |
| 5 | 0 Upgrade pending | step |  | 1 Report | Building gone: only the state advances. |  |  | `he_RunSellGebaeudeObjekt.c:64` |
| 6 | 1 Report | step | `building_ok && object_present` | Freed | The owner learns that the new object is in place. Message 0x1c2b with the object name goes to the acting house, icon 0x606, or 0x60b when the building is not category 6 and its owner record has type 1 with bit 0x01 at +0x1b4. For a building that passes gm_CheckEntityType a system message 4 is also requested, due 1 second later. |  | `gm_QueryEntities` `io_FormatTextBuffer` `gm_FindBuildingOwner` `he_MessageBoxQuickjump` `gm_CheckEntityType` `gm_AddTime` `cm_RequestSysMessage` `he_FreeAction` | `he_RunSellGebaeudeObjekt.c:102` |
| 7 | 1 Report | step | `building_ok` | Freed | The new object is not in the building: the owner gets no message, but a building that passes gm_CheckEntityType still requests system message 4, due 1 second later. |  | `gm_QueryEntities` `gm_CheckEntityType` `gm_AddTime` `cm_RequestSysMessage` `he_FreeAction` | `he_RunSellGebaeudeObjekt.c:91` |
| 8 | 1 Report | step |  | Freed | The building cannot be found: the action ends without a message to the owner. |  | `he_FreeAction` | `he_RunSellGebaeudeObjekt.c:102` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartSellGebaeudeObjekt() | Create handler, called once for a new record. |
| `step` | he_RunSellGebaeudeObjekt() | One call of the run handler for this action record. |
| `cancel` | action_state = -1 or -2 | A cancel (-1) or abort (-2) request is written to action_state from outside, for example by cm_SendSetHE(-1) or by the code that clears an entity's actions. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `building_ok` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, f_ac) finds the building. |
| `object_present` | input | bool | 1 |  | In state 1 gm_QueryEntities finds an object of the ordered type (+0xb0) in the building. |
| `busy_bit` | output | bool | 0 |  | Bit 0x80 of the building word at +0x5a, set while the room upgrade is pending. |
| `delivery_sent` | output | bool | 0 |  | cm_SendSellObjekt(building, -1, type, 1, town, 0) was issued: the building receives one object, nobody is the source and the price is 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunSellGebaeudeObjekt` | C source | RELOC | GOLDTL `0x00563f60` | [`he_RunSellGebaeudeObjekt.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunSellGebaeudeObjekt.c) |
| `he_StartSellGebaeudeObjekt` | C source | RELOC | GOLDTL `0x00563e90` | [`he_StartSellGebaeudeObjekt.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartSellGebaeudeObjekt.c) |

## Notes

- GOLD 0x0055bd20 has status SIZE_MISMATCH (688 bytes against 592 in GoldTL). The GOLD body was not examined; the machine describes GoldTL and GoldDETL (RELOC).
- In state 1 the gm_CheckEntityType branch runs whenever the building exists, also when no object of the type is left.
