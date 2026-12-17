# Werbung (courtship) action 0x41

Generated from [`data/actions/action-courtship.json`](../../data/actions/action-courtship.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Courtship (Werbung) of one character for another. Once per day at 08:00 the handler checks eligibility and advances a step counter. When the counter reaches the required steps the couple is engaged (mutual partner ids, bit 0x40000), then the wedding cutscene is scheduled and the record cancels itself after the cutscene time. Kind 0x41 is HE_WERBUNG (courtship) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-courtship)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 9 | 24 | `((HE_ACTION_RECORD*) action_record)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Werbung (courtship) action 0x41](../../svg/actions/action-courtship.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Courting, daily check" as s1
    state "1 Engage" as s2
    state "2 Unused" as s3
    state "4 Wait for wedding cutscene" as s4
    state "5 Confirm engagement and schedule wedding" as s5
    state "-1 Cancelled" as s6
    state "-2 Cancelled by framework" as s7
    state "Record freed" as s8
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create [!creator]
    s0 --> s6: create [creator && !actors_ok]
    s0 --> s6: create [creator && rival_action]
    s0 --> s1: create [creator]
    any_state --> s7: cancel
    s6 --> s8: tick
    s7 --> s8: tick
    s1 --> s6: tick [!replica && !actors_ok]
    s2 --> s6: tick [!replica && !actors_ok]
    s4 --> s6: tick [!replica && !actors_ok]
    s5 --> s6: tick [!replica && !actors_ok]
    s1 --> s6: tick [!replica && actors_ok && cmd_done && elig == -1…]
    s1 --> s6: tick [!replica && actors_ok && cmd_done && elig == -1…]
    s1 --> s6: tick [!replica && actors_ok && cmd_done && (elig == -…]
    s1 --> s6: tick [!replica && actors_ok && cmd_done && elig == -1…]
    s1 --> s6: tick [!replica && actors_ok && cmd_done && elig == 0]
    s1 --> s2: tick [!replica && actors_ok && cmd_done && (elig == 1…]
    s1 --> s1: tick [!replica && actors_ok && cmd_done && 1]
    s2 --> s5: tick [!replica && actors_ok && cmd_done && 1]
    s5 --> s6: tick [!replica && actors_ok && cmd_done && !mutual]
    s5 --> s4: tick [!replica && actors_ok && cmd_done && mutual]
    s4 --> s6: tick [!replica && actors_ok && cmd_done && 1]
    s3 --> s3: tick [!replica && actors_ok && cmd_done && 1]
    s1 --> s3: set-he
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The record was just allocated by he_CreateEventFromRequest and the create handler is about to run. |  |
| 0 Courting, daily check | `0` | normal | Due every day at 08:00. | [Courtship step counter](action-courtship-steps.md) |
| 1 Engage | `1` | normal | The courtship succeeded. The two characters are about to be registered as partners. |  |
| 2 Unused | `2` | normal | Handler returns without action. |  |
| 4 Wait for wedding cutscene | `4` | normal | Due at the cutscene time. |  |
| 5 Confirm engagement and schedule wedding | `5` | normal | The handler checks that both characters now name each other as partner and, if so, prepares the wedding. |  |
| -1 Cancelled | `-1` | normal | The action is over or was cancelled. The next dispatch only cleans up and frees the record. |  |
| -2 Cancelled by framework | `-2` | normal | The framework cancelled the action because its owner entity is gone or dead. The next dispatch cleans up and frees the record. |  |
| Record freed |  | final | The action record slot is empty again and can be reused by a new action. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `!creator` | 0 Courting, daily check | This peer did not create the courtship, so it does not set it up. action_state = 0, nothing else. |  |  | `he_StartCourtship.c:25` |
| 1 | Record allocated | create | `creator && !actors_ok` | -1 Cancelled | Due in 2 minutes, cm_SendSetHE(-1). |  | `cm_SendSetHE` | `he_StartCourtship.c:33` |
| 2 | Record allocated | create | `creator && rival_action` | -1 Cancelled | Existing spouse entries of both entities are cleared first (lines 36-49). |  | `he_StartHandlungSearch` `cm_SendSetHE` | `he_StartCourtship.c:55` |
| 3 | Record allocated | create | `creator` | 0 Courting, daily check | The courtship begins, and from tomorrow at 08:00 it is judged daily. Existing spouse entries (+0x5c) of both entities were set to -1 before the rival check (he_StartCourtship.c:36-49). +0xba = 0, +0xbb = 0. he_RollTripletEventScores fills three gift options at +0xbc and their prices at +0xc0. | `steps_done = 0`<br>`steps_required = calc_steps` | `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `he_StartHandlungSearch` `gm_CalcWerbungSteps` `he_RollTripletEventScores` `cm_SendSetHE` | `he_StartCourtship.c:70` |
| 4 | any state | cancel |  | -2 Cancelled by framework | Kind 0x41 is in the list of kinds cancelled when the owner is dead. |  |  | `he_CancelInvalidBuildingAction.c:74` |
| 5 | -1 Cancelled | tick |  | Record freed | With flags & 2: if exactly one of the two entities still exists and has bit 0x40000 set, the bit is cleared (0x0054d723..0x0054d775). |  | `cm_RequestChangeBits` `he_FreeAction` | `0x0054d77e` |
| 6 | -2 Cancelled by framework | tick |  | Record freed | The framework cancelled the courtship. A leftover engagement mark on the remaining partner is removed and the record is released. |  | `cm_RequestChangeBits` `he_FreeAction` | `0x0054d77e` |
| 7 | 0 Courting, daily check | tick | `!replica && !actors_ok` | -1 Cancelled | An entity is gone or both have the same gender. Due in 2 minutes. |  | `gm_AddTime` `cm_SendSetHE` | `0x0054d70e` |
| 8 | 1 Engage | tick | `!replica && !actors_ok` | -1 Cancelled | One partner vanished or both have the same gender, so the engagement step is abandoned. |  | `gm_AddTime` `cm_SendSetHE` | `0x0054d70e` |
| 9 | 4 Wait for wedding cutscene | tick | `!replica && !actors_ok` | -1 Cancelled | One partner vanished while waiting for the wedding cutscene, so the action ends. |  | `gm_AddTime` `cm_SendSetHE` | `0x0054d70e` |
| 10 | 5 Confirm engagement and schedule wedding | tick | `!replica && !actors_ok` | -1 Cancelled | One partner vanished before the engagement was confirmed, so the action ends. |  | `gm_AddTime` `cm_SendSetHE` | `0x0054d70e` |
| 11 | 0 Courting, daily check | tick | `!replica && actors_ok && cmd_done && elig == -1029` | -1 Cancelled | The suitor is currently blocked from courting: his block counter +0x1b1 is above 0 (set through cm_SendBlockCharacter, for example while he is held in the Kerker). The suitor is told with text 0x42f6 and the courtship ends. | `message = 0x42f6` | `gm_CanCourtEntity` `cm_SendSetHE` `he_PostEntityMessage` | `0x0054cb10` |
| 12 | 0 Courting, daily check | tick | `!replica && actors_ok && cmd_done && elig == -1030` | -1 Cancelled | The target is currently blocked from being courted: her block counter +0x1b1 is above 0 (set through cm_SendBlockCharacter, for example while held in the Kerker). The suitor is told with text 0x42f7 and the courtship ends. | `message = 0x42f7` | `gm_CanCourtEntity` `cm_SendSetHE` `he_PostEntityMessage` | `0x0054cb96` |
| 13 | 0 Courting, daily check | tick | `!replica && actors_ok && cmd_done && (elig == -1024 \|\| elig == -1025 \|\| elig == -1026)` | -1 Cancelled | The suitor or the target is dead or missing, so the courtship ends and nobody gets a message. Covers the results -0x400, -0x401 and -0x402 of gm_CanCourtEntity; cm_SendSetHE(-1). |  | `gm_CanCourtEntity` `cm_SendSetHE` | `0x0054d463` |
| 14 | 0 Courting, daily check | tick | `!replica && actors_ok && cmd_done && elig == -1027` | -1 Cancelled | Target is promised to someone else. A suitor with entity_state 6 gets a rejection text built from 0x1ceb, 0x1cee, 0x1cf1 or 0x1cf2, 0x1cef, 0x1cf0 (spoken by the target's parent at +0x60 when alive). | `message = suitor_state == 6 ? 0x1ceb : message` | `gm_CanCourtEntity` `he_PostEntityMessage` `cm_SendSetHE` | `0x0054d463` |
| 15 | 0 Courting, daily check | tick | `!replica && actors_ok && cmd_done && elig == 0` | -1 Cancelled | Role levels differ by 6 or more. Rejection text 0x1ceb, 0x1cec, 0x1cf1 or 0x1cf2, 0x1ced, 0x1cf0 for entity_state 6. | `message = suitor_state == 6 ? 0x1ceb : message` | `gm_CanCourtEntity` `he_PostEntityMessage` `cm_SendSetHE` | `0x0054d463` |
| 16 | 0 Courting, daily check | tick | `!replica && actors_ok && cmd_done && (elig == 1 ? steps_done + 1 >= calc_steps : steps_done >= steps_required)` | 1 Engage | Enough steps. Due in 2 minutes. | `steps_required = elig == 1 ? calc_steps : steps_required`<br>`steps_done += elig == 1` | `gm_CalcWerbungSteps` `gm_AddTime` `cm_SendSetHE` | `0x0054d01e` |
| 17 | 0 Courting, daily check | tick | `!replica && actors_ok && cmd_done && 1` | 0 Courting, daily check | The target is not won over yet and the suitor has to keep trying; a player is told how many steps remain. Due in 24 hours with the hour set to 8. +0xba = 1, new gift options are rolled. cm_SendSetHE(0) without storing a pending command. | `steps_required = elig == 1 ? calc_steps : steps_required`<br>`steps_done += elig == 1`<br>`message = suitor_state == 6 ? 0x1cf3 : message`<br>`steps_done += suitor_state == 6 ? 0 : bonus_steps` | `he_PostEntityMessage` `gm_RandomMod` `gm_AddTime` `he_RollTripletEventScores` `cm_SendSetHE` | `0x0054d13a` |
| 18 | 1 Engage | tick | `!replica && actors_ok && cmd_done && 1` | 5 Confirm engagement and schedule wedding | The two become engaged and each is entered as the other's partner. Writes the suitor id and the word at suitor +0x50 into the target (+0x5c, +0x50), the target id into the suitor (+0x5c), sets bit 0x40000 at +0x1c8 on both. Due in 1 minute. | `engaged = 1` | `cm_SendLogAction` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `cm_RequestChangeBits` `cm_SendTraceEnd` `gm_AddTime` `cm_SendSetHE` | `0x0054d215` |
| 19 | 5 Confirm engagement and schedule wedding | tick | `!replica && actors_ok && cmd_done && !mutual` | -1 Cancelled | The partner ids did not stick. entity_state 6 gets the same rejection text as for -0x403. | `message = suitor_state == 6 ? 0x1ceb : message` | `he_PostEntityMessage` `cm_SendSetHE` | `0x0054d463` |
| 20 | 5 Confirm engagement and schedule wedding | tick | `!replica && actors_ok && cmd_done && mutual` | 4 Wait for wedding cutscene | The engagement holds and the wedding is set for a suitable hour. Raises the favor of each toward the other to 0x7f (cm_RequestCopyEntityData with 0x7f minus the current gm_EntityRelationMatrix value), tells a suitor of entity state 5 or 6 with text 0x1d31, hands over the target's grave slot if one exists, builds the cutscene packet for now + 2 hours (moved to 11:00, next day when the hour is above 22, same day when below 7). The record's due time becomes the cutscene time. +0xbb = 1. | `wedding_scheduled = 1`<br>`message = (suitor_state == 6 \|\| suitor_state == 5) ? 0x1d31 : message` | `cm_RequestCopyEntityData` `he_PostEntityMessage` `cm_RequestChangeFloat` `gv_FindEntityGraveSlot` `gv_SendSetGraveOwner` `cm_SendSetHE` `cm_EnqueueStagedPacket` | `0x0054d6ab` |
| 21 | 4 Wait for wedding cutscene | tick | `!replica && actors_ok && cmd_done && 1` | -1 Cancelled | Cutscene time reached. Due + 2 minutes, cm_SendSetHE(-1). Entry at 0x0054d6c6. |  | `gm_AddTime` `cm_SendSetHE` | `0x0054d463` |
| 22 | 2 Unused | tick | `!replica && actors_ok && cmd_done && 1` | 2 Unused | Cases 2 and 3 return. Shown for completeness; s2 stands for both values. |  |  | `0x0054d786` |
| 23 | 0 Courting, daily check | set-he |  | 2 Unused | Only reachable if another function sends mode 2 or 3 through cm_ExSetHE. No such sender was found. |  |  | `command.c:5566` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartCourtship() | Create handler called from he_CreateEventFromRequest. |
| `tick` | dispatch from he_RunDueActions | One call of the dispatch handler, made when gm_GameTime has passed the record's due time (+0x52). |
| `cancel` | he_CancelInvalidBuildingAction writes -2 | The framework sets action_state = -2 and due_time = now when the owner entity slot is no longer valid. |
| `set-he` | cm_ExSetHE with mode 2 or 3 | External state write. No sender found in the reviewed code. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `replica` | input | bool | 0 |  | flags & 4 (+0x78): the record is a replica on a peer that does not drive the action. |
| `cmd_done` | input | bool | 1 |  | pending_command_id (+0x84) is -1 or cm_GetCommandStatus(pending_command_id) != 0. |
| `creator` | input | bool | 1 |  | flags & 2 (+0x78): this peer created the action. Set only on the peer that issued the create request. Requesters put bit 2 in the request (for example amt_SendAction0x45.c:50); cm_ExCreateEvent.c:37-40 replaces it by bit 4 (replica) on a networked client that runs the create command without a status cell, and cm_ExecCommand passes a status cell only for commands this client queued itself (cm_IsQueuedCommandComplete.c:146-151). Without a network socket (cm_ExCreateEvent.c:28) the bit stays as requested. he_StartCourtship only sets the action up when it is set. |
| `actors_ok` | input | bool | 1 |  | Both entities (+0xac suitor, +0xb0 target) exist and have different gender. |
| `rival_action` | input | bool | 0 |  | Create only: another action of kind 0x41 already targets the suitor (its +0xb0 equals the suitor id). |
| `elig` | input | int | 1 | 0 = role levels too far apart, 1 = eligible, -1024 = -0x400 entity missing, -1025 = -0x401 suitor dead, -1026 = -0x402 target dead, -1027 = -0x403 target promised to another, -1028 = -0x404 suitor promised to another, -1029 = -0x405 suitor blocked (+0x1b1), -1030 = -0x406 target blocked (+0x1b1) | Result of gm_CanCourtEntity(suitor, target). |
| `calc_steps` | input | int | 5 | 0..127 | gm_CalcWerbungSteps(suitor, target): required courtship steps. |
| `suitor_state` | input | int | 6 | 0 = any other kind: 1 in 4 chance of one bonus step, 5 = computer dynasty: random bonus of 1 or 2 steps, 6 = local human player: gets text messages | Person kind byte +0x02 of the suitor: 5 computer dynasty, 6 the local human player, 7 another human player (see entity-kind-lifecycle). |
| `bonus_steps` | input | int | 0 | 0..2 | Random extra steps on a day that did not complete the courtship: gm_RandomMod(2) + 1 for suitor_state 5, 0 or 1 (gm_RandomMod(4) == 0) otherwise. Ignored for suitor_state 6. |
| `mutual` | input | bool | 1 |  | State 5: suitor.spouse_entity_id == target id and target.spouse_entity_id == suitor id (entity field +0x5c). |
| `steps_done` | internal | int | 0 | 0..127 | +0xb8: completed courtship steps. |
| `steps_required` | internal | int | 0 | 0..127 | +0xb9: required courtship steps. |
| `message` | output | int | 0 | 0 = none, 7403 = 0x1ceb rejection text, 7411 = 0x1cf3 steps remaining, 7473 = 0x1d31 accepted, 17142 = 0x42f6 suitor blocked, 17143 = 0x42f7 target blocked | Text id of the last message posted to the suitor. |
| `engaged` | output | bool | 0 |  | State 1 wrote the mutual partner ids and set bit 0x40000 at entity +0x1c8 on both. |
| `wedding_scheduled` | output | bool | 0 |  | State 5 queued the cutscene packet (type 6, sub 0xb2) and set +0xbb = 1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunCourtship` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0054ca10` | [`he_RunCourtship.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunCourtship.c) |
| `he_StartCourtship` | C source | RELOC | GOLDTL `0x0054c800` | [`he_StartCourtship.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartCourtship.c) |
| `gm_CanCourtEntity` | C source | RELOC | GOLDTL `0x005d2950` | [`gm_CanCourtEntity.c`](../../../../src/Develop/DieGildeAddOn/game/gm_CanCourtEntity.c) |

## Sub-machines

- [Courtship step counter](action-courtship-steps.md): Counter pair at +0xb8 (completed) and +0xb9 (required) of the courtship record. Each daily check may add steps; the courtship leaves state 0 once completed >= required. Kind 0x41 is HE_WERBUNG (courtship) in he_ActionNames.
- [Courtship: create decision (kind 0x41)](he-start-courtship.md): Create handler of the courtship (Werbung) action. It checks the pair, clears existing spouse links, rejects a suitor who is already being courted and seeds the step counters. Kind 0x41 is HE_WERBUNG (courtship) in he_ActionNames. Create step of the parent machine action-courtship.

## Notes

- he_RunCourtship is SIZE_MISMATCH in GOLDTL and GOLDDETL. The entry checks, the jump table at 0x0054d790, every cm_SendSetHE mode and the writes to +0xb8..+0xbb were checked against the GOLDTL disassembly at 0x0054ca10. They agree with the C body in he_RunCourtship.c.
- States 2 and 3 are jump table entries that return (after pending_command_id was reset to -1). No writer of 2 or 3 was found in he_RunCourtship or he_StartCourtship.
- GOLD has its own copy, he_StepCourtshipAction (0x00544a90, 3488 bytes, status STUB, file he_StepCourtshipAction.c). Its native code was compared with GOLDTL 0x0054ca10 instruction by instruction, ignoring absolute addresses: the instructions and the jump table targets (relative to the function start) are the same; the extra 8 bytes are trailing padding, and four callees carry other names in GOLD for functions of the same size (gm_ComputeWerbungSteps, gv_FindGraveyardWorkerSlot, gv_GetEntryIndexByKind, cm_SendAllocCutscene). The machine therefore holds for GOLD as well.
- gm_CanCourtEntity returns -0x400 (an entity is missing), -0x401 (suitor dead), -0x402 (target dead), -0x403 (target has another spouse entry), -0x404 (suitor has another spouse entry), -0x405 or -0x406 (suitor or target field +0x1b1 above 0), else 1 when the effective role levels differ by less than 6 and 0 otherwise. -0x404 is not tested by the handler and takes the same path as any other unlisted value: the step counter is compared without being advanced.
- entity_state is the person kind byte +0x02: 5 is a computer dynasty, so only computer suitors get the random step bonus, and 6 is the local human player, who alone receives the text messages. Kind 7 (another human player) falls under the 1 in 4 rule.
