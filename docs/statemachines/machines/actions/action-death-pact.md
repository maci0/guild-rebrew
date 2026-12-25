# Pakt mit dem Tod (death pact) collector walk, action 0x8a

Generated from [`data/actions/action-death-pact.json`](../../data/actions/action-death-pact.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs the Pakt mit dem Tod (pact with death) action of a graveyard character. The create handler collects up to five target buildings. The actor then walks to each building in turn, then picks one person (a random entity slot that matches filter 0x700408 relative to the owner, not someone at that building) and demands a payment: a human player gets a prompt action 0x8b, an AI character accepts or declines by a coin flip. After the last building the actor walks home and the record is freed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-death-pact)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 10 | 35 | `((HE_ACTION_RECORD*) event)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Pakt mit dem Tod (death pact) collector walk, action 0x8a](../../svg/actions/action-death-pact.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Claim actor" as s1
    state "1 Walk to next building" as s2
    state "2 Arrive and demand payment" as s3
    state "More buildings?" as s4
    state "3 Start walk home" as s5
    state "4 Walking home" as s6
    state "-1 Ended" as s7
    state "-2 Cancelled" as s8
    state "Record freed" as s9
    [*] --> s0
    s0 --> s1: create [replica]
    s0 --> s9: create [buildings_found == 0]
    s0 --> s1: create
    s7 --> s9: tick
    s8 --> s9: tick
    s1 --> s8: cancel
    s2 --> s8: cancel
    s3 --> s8: cancel
    s5 --> s8: cancel
    s6 --> s8: cancel
    s1 --> s9: tick [!actor_found]
    s1 --> s9: tick [!actor_alive]
    s1 --> s2: tick
    s2 --> s9: tick [!actor_found]
    s2 --> s9: tick [!actor_alive]
    s2 --> s7: tick [!target_found]
    s2 --> s3: tick
    s3 --> s9: tick [!actor_found]
    s3 --> s9: tick [!actor_alive]
    s3 --> s3: tick [moving]
    s3 --> s7: tick [!victim_found]
    s3 --> s4: tick [!victim_can_pay]
    s3 --> s4: tick [victim_is_player]
    s3 --> s4: tick [ai_accepts]
    s3 --> s4: tick
    s4 --> s2: [idx ＜ 5 && idx ＜ buildings_found]
    s4 --> s5
    s5 --> s9: tick [!actor_found]
    s5 --> s9: tick [!actor_alive]
    s5 --> s7: tick [!has_home]
    s5 --> s6: tick
    s6 --> s9: tick [!actor_found]
    s6 --> s9: tick [!actor_alive]
    s6 --> s7: tick [!has_home || !moving]
    s6 --> s6: tick
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The round for the pact with death has been ordered, but no buildings have been chosen yet. he_CreateEventFromRequest has filled the record, action_state is 0, the create handler has not run yet. |  |
| 0 Claim actor | `0` | normal | The graveyard character is about to be bound to this action so that no other job takes it. |  |
| 1 Walk to next building | `1` | normal | The actor sets out for the next building on its list of targets. |  |
| 2 Arrive and demand payment | `2` | normal | The actor walks to the building. On arrival one person matching the pact filter is chosen from anywhere in the game (gm_FindFilteredEntity does not look at positions) and the pact payment is demanded. |  |
| More buildings? |  | choice | One building is done and the actor either visits another or goes home. +0xb0 was incremented. Tests idx < 5 and list[idx] != 0. |  |
| 3 Start walk home | `3` | normal | All buildings are done. The actor is about to be sent back to its home building. |  |
| 4 Walking home | `4` | normal | The actor is walking home. The action ends when it arrives. |  |
| -1 Ended | `-1` | normal | Written by the handler itself on every failure and when the walk home has finished. |  |
| -2 Cancelled | `-2` | normal | The action was cancelled, normally because its owner no longer exists. The next step only cleans up. |  |
| Record freed |  | final | The action is over. Its record slot is empty and can be reused by a new action. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `replica` | 0 Claim actor | On a peer that only mirrors the action nothing is prepared; the driving peer does the work. Replica: the handler returns at once. |  |  | `0x00578e1d` |
| 1 | Record allocated | create | `buildings_found == 0` | Record freed | No suitable building was found for the pact, so the action is dropped at once. |  | `ai_CollectMatchingBuildings` `he_FreeAction` | `0x00578e58` |
| 2 | Record allocated | create |  | 0 Claim actor | The pact round is prepared: up to five buildings to visit are chosen and the first step is scheduled shortly after. List at +0xb4 filled, due time = now + 1 minute, cm_SendSetHE(0). | `idx = 0` | `ai_CollectMatchingBuildings` `gm_AddTime` `cm_SendSetHE` | `0x00578eb5` |
| 3 | -1 Ended | tick |  | Record freed | If the actor still exists its assigned action is cleared with he_AssignActionSlot(0, 0, index, 0). |  | `he_AssignActionSlot` `he_FreeAction` | `0x005792e2` |
| 4 | -2 Cancelled | tick |  | Record freed | Cleanup of a cancelled action: the record is released without further effect. |  | `he_AssignActionSlot` `he_FreeAction` | `0x005792e2` |
| 5 | 0 Claim actor | cancel |  | -2 Cancelled | The owner of the action no longer exists, so the framework marks the action as cancelled. Kind 0x8a is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 6 | 1 Walk to next building | cancel |  | -2 Cancelled | The owner of the action no longer exists, so the framework marks the action as cancelled. Kind 0x8a is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 7 | 2 Arrive and demand payment | cancel |  | -2 Cancelled | The owner of the action no longer exists, so the framework marks the action as cancelled. Kind 0x8a is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 8 | 3 Start walk home | cancel |  | -2 Cancelled | The owner of the action no longer exists, so the framework marks the action as cancelled. Kind 0x8a is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 9 | 4 Walking home | cancel |  | -2 Cancelled | The owner of the action no longer exists, so the framework marks the action as cancelled. Kind 0x8a is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 10 | 0 Claim actor | tick | `!actor_found` | Record freed | The actor no longer exists; the action is dropped. |  | `he_FreeAction` | `0x00578f07` |
| 11 | 0 Claim actor | tick | `!actor_alive` | Record freed | The actor died; it is released and the action is dropped. |  | `he_AssignActionSlot` `he_FreeAction` | `0x00578f12` |
| 12 | 0 Claim actor | tick |  | 1 Walk to next building | The graveyard character is reserved for the pact round so no other job can claim it. Makes this record the actor's assigned action, pending_command_id = -1, action_state++. |  | `he_AssignActionSlot` | `0x00578f45` |
| 13 | 1 Walk to next building | tick | `!actor_found` | Record freed | The actor no longer exists; the action is dropped. |  | `he_FreeAction` | `0x00578f07` |
| 14 | 1 Walk to next building | tick | `!actor_alive` | Record freed | The actor died; it is released and the action is dropped. |  | `he_AssignActionSlot` `he_FreeAction` | `0x00578f12` |
| 15 | 1 Walk to next building | tick | `!target_found` | -1 Ended | The target building no longer exists, so the whole round is ended early. |  |  | `0x00578f6f` |
| 16 | 1 Walk to next building | tick |  | 2 Arrive and demand payment | The actor starts walking to the current target building. ch_StartMovement(actor, building, -1, 0, 1, "PAKT MIT DEM TOD"). |  | `gm_StartFilteredEntitySearch` `ch_StartMovement` | `0x00578f9c` |
| 17 | 2 Arrive and demand payment | tick | `!actor_found` | Record freed | The actor no longer exists; the action is dropped. |  | `he_FreeAction` | `0x00578f07` |
| 18 | 2 Arrive and demand payment | tick | `!actor_alive` | Record freed | The actor died; it is released and the action is dropped. |  | `he_AssignActionSlot` `he_FreeAction` | `0x00578f12` |
| 19 | 2 Arrive and demand payment | tick | `moving` | 2 Arrive and demand payment | The actor has not arrived yet; the action checks again a little later. Still walking: due time = now + 10 minutes. |  | `gm_AddTime` | `0x00579008` |
| 20 | 2 Arrive and demand payment | tick | `!victim_found` | -1 Ended | No further person matching the pact filter was found, so the round is ended early. |  | `gm_FindFilteredEntity` | `0x00579054` |
| 21 | 2 Arrive and demand payment | tick | `!victim_can_pay` | More buildings? | The person found cannot afford the demand or has already paid a pact, so the actor moves on without asking. Victim stored at +0xc8[idx], no demand made. | `idx++` |  | `0x005790b0` |
| 22 | 2 Arrive and demand payment | tick | `victim_is_player` | More buildings? | The person found is a human player, who gets a popup asking whether to pay (see action-death-pact-prompt). Creates action 0x8b for the player with owner, actor and amount. | `prompts_sent++`<br>`idx++` | `cm_SendCopyEntityData` | `0x005791de` |
| 23 | 2 Arrive and demand payment | tick | `ai_accepts` | More buildings? | A computer controlled victim decides by coin flip to pay: the money goes to the actor's owner, who gets a message. | `ai_paid++`<br>`idx++` | `gm_RandomMod` `he_AcceptDeathPactPayment` | `0x00579139` |
| 24 | 2 Arrive and demand payment | tick |  | More buildings? | A computer controlled victim decides by coin flip to refuse; the actor's owner gets a message and nothing is paid. | `ai_declined++`<br>`idx++` | `gm_RandomMod` `he_DeclineDeathPactPayment` | `0x00579161` |
| 25 | More buildings? | automatic | `idx < 5 && idx < buildings_found` | 1 Walk to next building | Another building is left on the list, so the actor walks there next. action_state--. |  |  | `0x0057920a` |
| 26 | More buildings? | automatic |  | 3 Start walk home | The list is finished; the actor can go home. action_state++. |  |  | `0x0057925c` |
| 27 | 3 Start walk home | tick | `!actor_found` | Record freed | The actor no longer exists; the action is dropped. |  | `he_FreeAction` | `0x00578f07` |
| 28 | 3 Start walk home | tick | `!actor_alive` | Record freed | The actor died; it is released and the action is dropped. |  | `he_AssignActionSlot` `he_FreeAction` | `0x00578f12` |
| 29 | 3 Start walk home | tick | `!has_home` | -1 Ended | The actor has no home building to return to, so the action ends here. |  |  | `0x00579234` |
| 30 | 3 Start walk home | tick |  | 4 Walking home | The actor starts walking back to its home building. ch_StartMovement(actor, home, -1, 0, 0, "PAKT MIT DEM TOD"). |  | `ch_StartMovement` | `0x0057925c` |
| 31 | 4 Walking home | tick | `!actor_found` | Record freed | The actor no longer exists; the action is dropped. |  | `he_FreeAction` | `0x00578f07` |
| 32 | 4 Walking home | tick | `!actor_alive` | Record freed | The actor died; it is released and the action is dropped. |  | `he_AssignActionSlot` `he_FreeAction` | `0x00578f12` |
| 33 | 4 Walking home | tick | `!has_home \|\| !moving` | -1 Ended | The walk home has finished (or the home is gone). The next tick frees the record. |  |  | `0x0057929a` |
| 34 | 4 Walking home | tick |  | 4 Walking home | The actor is still on its way home; the action checks again a little later. Still walking: due time = now + 4 minutes. |  | `gm_AddTime` | `0x005792d1` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartDeathPact() | Create handler called once from he_CreateEventFromRequest. |
| `tick` | he_RunDeathPact() | One dispatch from he_RunDueActions. |
| `cancel` | he_CancelInvalidBuildingAction() | The framework writes action_state = -2 when the owner slot is no longer valid. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `replica` | input | bool | 0 |  | flags & 4: this peer does not drive the action. The create handler does nothing on a replica. |
| `buildings_found` | input | int | 3 | 0..5 | Count returned by ai_CollectMatchingBuildings into the id list at +0xb4. With fewer than 5 the list is zero terminated. |
| `actor_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xac) found the acting character. |
| `actor_alive` | input | bool | 1 |  | Byte +8 of the actor record is nonzero. |
| `target_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, list[idx]) found the current target building. |
| `moving` | input | bool | 0 |  | Field +0x128 of the actor's character object (+0x184) is nonzero: a movement is still running. |
| `victim_found` | input | bool | 1 |  | gm_FindFilteredEntity(owner slot +8, 0x700408, 4, +0xc8, 0, 100.0) found a person: a random walk over all 0x300 entity slots for one that matches filter 0x700408 relative to the owner (or the current ai_FeudTargetEntity if it matches), skipping the first four ids already in the list at +0xc8. Position plays no part; the favor range 0 to 100 sets no limit. |
| `victim_can_pay` | input | bool | 1 |  | gm_AmountToUnits(gm_CalcPersonWealth(victim)) > gm_CalcScaledWealthValue(victim) and bit 0x1 of the victim's field +0x1cc is clear (no pact paid yet). |
| `victim_is_player` | input | bool | 0 |  | The victim's slot kind byte (+2) is 6 or 7 (human player). |
| `ai_accepts` | input | bool | 1 |  | gm_RandomMod(2) != 0 for an AI victim. |
| `has_home` | input | bool | 1 |  | Field +0x16c of the actor record (home building) is nonzero. |
| `idx` | internal | int | 0 | 0..5 | +0xb0: index of the current target building. |
| `prompts_sent` | output | int | 0 |  | Number of 0x8b prompt actions created for human players through cm_SendCopyEntityData. |
| `ai_paid` | output | int | 0 |  | AI victims that paid (he_AcceptDeathPactPayment). |
| `ai_declined` | output | int | 0 |  | AI victims that declined (he_DeclineDeathPactPayment). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunDeathPact` | native disassembly | RELOC | GOLDTL `0x00578ed0` | [`he_RunDeathPact.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunDeathPact.c) |
| `he_StartDeathPact` | native disassembly | RELOC | GOLDTL `0x00578e10` | [`he_StartDeathPact.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartDeathPact.c) |
| `he_AcceptDeathPactPayment` | C source | RELOC | GOLDTL `0x00579390` | [`he_AcceptDeathPactPayment.c`](../../../../src/Develop/DieGildeAddOn/game/he_AcceptDeathPactPayment.c) |
| `he_DeclineDeathPactPayment` | C source | RELOC | GOLDTL `0x00579410` | [`he_DeclineDeathPactPayment.c`](../../../../src/Develop/DieGildeAddOn/game/he_DeclineDeathPactPayment.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Sub-machines

- [Death pact: create decision (kind 0x8a)](he-start-death-pact.md): Create handler of the death pact action. It collects up to five buildings of the acting house into the record and frees the record when none is found. Create step of the parent machine action-death-pact.

## Notes

- he_RunDeathPact and he_StartDeathPact were read from the GoldTL disassembly; the control flow, every write to +0x70 and every call agree with the C bodies.
- States 1 and 2 loop once per collected building: state 2 decrements action_state back to 1 while +0xb4[idx] is nonzero and idx < 5.
- State 2 repeats the actor lookup and writes -1 if it fails. The function entry already frees the record in that case, so this path is not modelled.
- The prompt for a human victim is a separate record of kind 0x8b, see action-death-pact-prompt. Accepting sets bit 0x1 of the victim's field +0x1cc through cm_RequestChangeBits, which is the bit tested in victim_can_pay.
- he_RunDeathPact: GOLD 0x00570a30, GOLDDE 0x005707a0, GOLDTL 0x00578ed0 and GOLDDETL 0x0055eda0. GOLDDETL uses the same code with different data addresses.
- Another slice part documents the create handler separately as he-start-death-pact.
