# Gebaeude verkaufen (building for sale) offer action (kind 0x1b)

Generated from [`data/actions/action-building-offer.json`](../../data/actions/action-building-offer.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 0x1b, a building offered for sale (he_StartGebVerkaufen). The building (+0xac) is marked with bit 2 at +0x5a and the other players are told. Every 4 to 6 hours the handler retries; from the third try on a random roll scaled by asking price over building value decides whether a kind 0x6e event request is sent for the record's owner entity, after which the offer cancels itself and clears the mark. Kind 0x1b is HE_GEB_VERKAUFEN (sell a building) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-building-offer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 13 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Gebaeude verkaufen (building for sale) offer action (kind 0x1b)](../../svg/actions/action-building-offer.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Offer open" as s1
    state "-1 Cancelled or sold" as s2
    state "-2 Owner invalid" as s3
    state "Record freed" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s4: create [!building_found || !sellable]
    s0 --> s1: create
    any_state --> s3: cancel
    any_state --> s2: abort
    s1 --> s1: tick [host && !cmd_done]
    s2 --> s2: tick [host && !cmd_done]
    s3 --> s3: tick [host && !cmd_done]
    s2 --> s4: tick
    s3 --> s4: tick
    s1 --> s4: tick [tries ≥ 2 && !building_found]
    s1 --> s4: tick [tries ≥ 2 && !sellable]
    s1 --> s2: tick [tries ≥ 2 && host && owner_ok && roll_hit]
    s1 --> s1: tick
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The request was accepted and a record slot filled; the create handler of this action kind is about to run once. |  |
| 0 Offer open | `0` | normal | The building is on the market. Every few hours the game checks whether a buyer turns up. |  |
| -1 Cancelled or sold | `-1` | normal | The action was cancelled or has finished and asked for its own removal. The next dispatch cleans up. |  |
| -2 Owner invalid | `-2` | normal | The framework found the owner entity gone or replaced and marked the action for removal. |  |
| Record freed |  | final | The record slot is zeroed and free for a new action. Nothing of this action remains. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `!building_found \|\| !sellable` | Record freed | The building is missing or of a kind that cannot be sold (prototype categories 0xb to 0xd), so no offer is opened. |  | `he_FreeAction` | `he_StartGebVerkaufen:52` |
| 1 | Record allocated | create |  | 0 Offer open | Due time = now + gm_RandomMod(3) + 4 hours. Sets bit 2 at building+0x5a. With flags & 2 and a building type other than 0x27 it sends text 0x17f4 (owner, building, price +0xb0) to every other entity of state 6 or 7. For prototype category 5 with a non-player owner it moves the container credits to the owner. | `tries = 0`<br>`for_sale_bit = 1` | `gm_AddTime` `gm_RandomMod` `cm_RequestChangeBits` `he_MessageBoxQuickjump` `gm_SumContainerCredits` `cm_RequestMoveCredits` | `he_StartGebVerkaufen:48` |
| 2 | any state | cancel |  | -2 Owner invalid | The owner entity of the action no longer exists or was replaced. The framework marks the record so the handler removes it on this dispatch. Kind 0x1b is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 3 | any state | abort |  | -1 Cancelled or sold | Another part of the game cancels this action. The handler sees the cancel value on its next dispatch. |  |  | `cm_ExSetHE:19` |
| 4 | 0 Offer open | tick | `host && !cmd_done` | 0 Offer open | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunBuildingOfferAction:12` |
| 5 | -1 Cancelled or sold | tick | `host && !cmd_done` | -1 Cancelled or sold | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunBuildingOfferAction:12` |
| 6 | -2 Owner invalid | tick | `host && !cmd_done` | -2 Owner invalid | The last network command sent by this action is not confirmed yet, so the handler waits for it. |  |  | `he_RunBuildingOfferAction:12` |
| 7 | -1 Cancelled or sold | tick |  | Record freed | The building is no longer for sale. Clears bit 2 at building+0x5a when the building still exists, then frees the record. | `for_sale_bit = building_found ? 0 : for_sale_bit` | `gm_StartFilteredEntitySearch` `cm_RequestChangeBits` `he_FreeAction` | `he_RunBuildingOfferAction:70` |
| 8 | -2 Owner invalid | tick |  | Record freed | The cancelled action is removed and its record slot released. | `for_sale_bit = building_found ? 0 : for_sale_bit` | `gm_StartFilteredEntitySearch` `cm_RequestChangeBits` `he_FreeAction` | `he_RunBuildingOfferAction:70` |
| 9 | 0 Offer open | tick | `tries >= 2 && !building_found` | Record freed | The building no longer exists, so the offer is withdrawn. |  | `he_FreeAction` | `he_RunBuildingOfferAction:21` |
| 10 | 0 Offer open | tick | `tries >= 2 && !sellable` | Record freed | The building is of a kind that cannot be sold, so the offer is withdrawn. |  | `he_FreeAction` | `he_RunBuildingOfferAction:26` |
| 11 | 0 Offer open | tick | `tries >= 2 && host && owner_ok && roll_hit` | -1 Cancelled or sold | Builds a 0xf8 byte request: kind 0x6e, owner = entity id of the record's house slot, flags 1, params building id and price. +0x84 = cm_SendSetHE(-1). Clears bit 2 at building+0x5a. The retry counter and due time are still updated. | `tries++`<br>`deal_sent = 1`<br>`for_sale_bit = 0` | `gm_CalculateGebaeudeValue` `gm_RandomMod` `cm_SendCopyEntityData` `cm_SendSetHE` `cm_RequestChangeBits` `gm_AddTime` | `he_RunBuildingOfferAction:52` |
| 12 | 0 Offer open | tick |  | 0 Offer open | Due time = now + gm_RandomMod(3) + 4 hours. | `tries++` | `gm_RandomMod` `gm_AddTime` | `he_RunBuildingOfferAction:58` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_CreateEventFromRequest | The create handler runs once when the record is allocated, with action_state = 0. |
| `tick` | dispatch from he_RunDueActions | One call of the dispatch handler. he_RunDueActions calls it when the record's due time (+0x52) has passed. |
| `cancel` | he_CancelInvalidBuildingAction writes -2 | Before a dispatch the framework sets action_state = -2 and due time = now when the owner entity slot no longer matches, is type 0xf, or (for listed kinds) has health <= 0. |
| `abort` | cm_SendSetHE(-1) from another function | Another function sets action_state = -1 through cm_SendSetHE(-1, rec) or a direct write (he_AssignActionSlot). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `host` | input | bool | 1 |  | flags & 2 (action+0x78) is set on this peer. |
| `cmd_done` | input | bool | 1 |  | +0x84 is -1 or cm_GetCommandStatus(+0x84) != 0. Only checked when flags & 2 is set. |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0xac) found the building. |
| `sellable` | input | bool | 1 |  | Building prototype category is not 0xb, 0xc or 0xd. |
| `owner_ok` | input | bool | 1 |  | Building type is not 0x27, or its owner slot exists and has entity type 6 or 7. |
| `roll_hit` | input | bool | 0 |  | gm_RandomMod(100) > (+0xb0 / (gm_CalculateGebaeudeValue(building, condition) + 256)) * 50. |
| `tries` | internal | int | 0 | 0..1000 | Counter at +0xb8. |
| `for_sale_bit` | output | bool | 0 |  | Bit 2 at building+0x5a as requested by this action. |
| `deal_sent` | output | bool | 0 |  | A kind 0x6e event request with the building id and the price was sent with cm_SendCopyEntityData. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunBuildingOfferAction` | C source | RELOC | GOLDTL `0x005635b0` | [`he_RunBuildingOfferAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunBuildingOfferAction.c) |
| `he_StartGebVerkaufen` | C source | RELOC | GOLDTL `0x005633e0` | [`he_StartGebVerkaufen.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartGebVerkaufen.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |
| `cm_ExSetHE` | C source | RELOC | GOLDTL `0x004c9340` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- The first two dispatches (tries 0 and 1) never roll.
- The request of kind 0x6e is handled by he_StartInitBetrieb and he_RunInitBetrieb (another part of this slice). What that action does with the building is not covered here.
- The create handler lives in he_StartGebVerkaufen under the name he_StartGebVerkaufen.
