# Schutzgeld (protection money) action

Generated from [`data/actions/action-schutzgeld.json`](../../data/actions/action-schutzgeld.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs action kind 98. A collector walks to a target building and demands 6.5 percent of its value. A computer owner decides by a roll, a human owner gets a dialog (action kind 99) and three hours to answer. A paid demand sets the building's protection bit for 0x30 hours. Every state change is sent with cm_SendSetHE and the handler waits for that command before the next step. Kind 0x62 is HE_SCHUTZGELD (protection money) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-schutzgeld)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 7 | 26 | `((HE_ACTION_RECORD*) self)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Schutzgeld (protection money) action](../../svg/actions/action-schutzgeld.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "1 Send collector" as s1
    state "2 Walk to building and demand" as s2
    state "3 Wait for answer" as s3
    state "4 Protection period or leave" as s4
    state "-1 / -2 Cleanup" as s5
    state "Freed" as s6
    [*] --> s0
    s0 --> s1: init [!suspended]
    s5 --> s6: tick
    s1 --> s1: tick [suspended || !cmd_done]
    s1 --> s5: tick [!suspended && cmd_done && !(collector_found && …]
    s2 --> s2: tick [suspended || !cmd_done]
    s2 --> s5: tick [!suspended && cmd_done && !(collector_found && …]
    s3 --> s3: tick [suspended || !cmd_done]
    s3 --> s5: tick [!suspended && cmd_done && !(collector_found && …]
    s4 --> s4: tick [suspended || !cmd_done]
    s4 --> s5: tick [!suspended && cmd_done && !(collector_found && …]
    s1 --> s2: tick
    s2 --> s2: tick [moving]
    s2 --> s3: tick [target_is_player]
    s2 --> s3: tick [already_protected]
    s2 --> s3: tick [npc_gives_in]
    s2 --> s3: tick
    s3 --> s4: tick [answer == 1]
    s3 --> s4: tick [answer == 0]
    s3 --> s4: tick
    s4 --> s5: tick
    s3 --> s3: dialog-pay
    s3 --> s3: dialog-refuse
    s1 --> s5: cancel
    s2 --> s5: cancel
    s3 --> s5: cancel
    s4 --> s5: cancel
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | Record allocated. he_InitSchutzgeld sets pending_command_id to -1 and, unless flag 4 is set, starts the action. |  |
| 1 Send collector | `1` | normal | The demand has been started. On the next call the collector is bound to the target building and sent there. |  |
| 2 Walk to building and demand | `2` | normal | The collector walks to the building. Once he has arrived the demand is made and the owner's answer is requested. |  |
| 3 Wait for answer | `3` | normal | Runs again when +0x52 is due: 2 to 17 minutes for a computer owner, 3 hours or the dialog answer for a human owner. | [Schutzgeld answer field (f_b8)](action-schutzgeld-answer.md) |
| 4 Protection period or leave | `4` | normal | Due after 0x30 hours when paid, after 5 minutes otherwise. |  |
| -1 / -2 Cleanup | `-1` | normal | The demand is over or was aborted. The next call lifts the building's protection bit if this record set it and frees the record. |  |
| Freed |  | final | The demand is settled or was dropped and the collector's job is over. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | init | `!suspended` | 1 Send collector | A house sends out a collector to demand Schutzgeld (protection money). f_b8 is set to -1 (no answer yet) and +0x52 two minutes ahead; state 1 is set and sent with cm_SendSetHE. | `answer = -1` | `gm_AddTime` `cm_SendSetHE` | `he_InitSchutzgeld.c:18` |
| 1 | -1 / -2 Cleanup | tick |  | Freed | If the building still exists and record flag 2 is set, clears building bit 0x100 at +0x5a. Frees the record. | `protected_bit = (protected_bit && building_found && owns_protection) ? 0 : protected_bit` | `cm_RequestChangeBits` `he_FreeAction` | `0x00553c34` |
| 2 | 1 Send collector | tick | `suspended \|\| !cmd_done` | 1 Send collector | Record flag 4 is set, or the last cm_SendSetHE command is not finished yet. |  | `cm_GetCommandStatus` | `0x005534ff` |
| 3 | 1 Send collector | tick | `!suspended && cmd_done && !(collector_found && building_found && building_owned)` | -1 / -2 Cleanup | Collector, building or building owner slot missing: schedules +0x52 two minutes ahead and sends state -1. |  | `gm_AddTime` `cm_SendSetHE` | `0x00553bf2` |
| 4 | 2 Walk to building and demand | tick | `suspended \|\| !cmd_done` | 2 Walk to building and demand | Record flag 4 is set, or the last cm_SendSetHE command is not finished yet. |  | `cm_GetCommandStatus` | `0x005534ff` |
| 5 | 2 Walk to building and demand | tick | `!suspended && cmd_done && !(collector_found && building_found && building_owned)` | -1 / -2 Cleanup | Collector, building or building owner slot missing: schedules +0x52 two minutes ahead and sends state -1. |  | `gm_AddTime` `cm_SendSetHE` | `0x00553bf2` |
| 6 | 3 Wait for answer | tick | `suspended \|\| !cmd_done` | 3 Wait for answer | Record flag 4 is set, or the last cm_SendSetHE command is not finished yet. |  | `cm_GetCommandStatus` | `0x005534ff` |
| 7 | 3 Wait for answer | tick | `!suspended && cmd_done && !(collector_found && building_found && building_owned)` | -1 / -2 Cleanup | Collector, building or building owner slot missing: schedules +0x52 two minutes ahead and sends state -1. |  | `gm_AddTime` `cm_SendSetHE` | `0x00553bf2` |
| 8 | 4 Protection period or leave | tick | `suspended \|\| !cmd_done` | 4 Protection period or leave | Record flag 4 is set, or the last cm_SendSetHE command is not finished yet. |  | `cm_GetCommandStatus` | `0x005534ff` |
| 9 | 4 Protection period or leave | tick | `!suspended && cmd_done && !(collector_found && building_found && building_owned)` | -1 / -2 Cleanup | Collector, building or building owner slot missing: schedules +0x52 two minutes ahead and sends state -1. |  | `gm_AddTime` `cm_SendSetHE` | `0x00553bf2` |
| 10 | 1 Send collector | tick |  | 2 Walk to building and demand | Binds the collector to the building's action slot, cancels his other actions and walks him to the target building. Next run 10 minutes later. |  | `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` `cm_SendSetHE` | `0x005535a8` |
| 11 | 2 Walk to building and demand | tick | `moving` | 2 Walk to building and demand | Collector still walking (character instance +0x128 nonzero): retry in 4 minutes. |  | `gm_AddTime` `cm_SendSetHE` | `0x00553610` |
| 12 | 2 Walk to building and demand | tick | `target_is_player` | 3 Wait for answer | The collector names his price and a human owner has 3 hours to answer. Demand = 6.5 percent of gm_CalculateGebaeudeValue(building, 100). The owner gets an event record of kind 0x63 (the Schutzgeld dialog, code 9) that carries this action's serial. | `answer = 2` | `gm_CalculateGebaeudeValue` `cm_SendCopyEntityData` `gm_AddTime` `cm_SendSetHE` | `0x005537f1` |
| 13 | 2 Walk to building and demand | tick | `already_protected` | 3 Wait for answer | Computer owner, building bit 0x100 already set. Next run after 2 + rand(16) minutes. | `answer = 2` | `gm_CalculateGebaeudeValue` `gm_RandomMod` `gm_AddTime` `cm_SendSetHE` | `0x005536d3` |
| 14 | 2 Walk to building and demand | tick | `npc_gives_in` | 3 Wait for answer | Computer owner pays: slot class byte (+0x12e) is 11, or slot float (+0x112) * 0.001 beats gm_RandomFloat01. | `answer = 1` | `gm_CalculateGebaeudeValue` `gm_RandomMod` `gm_RandomFloat01` `gm_AddTime` `cm_SendSetHE` | `0x00553731` |
| 15 | 2 Walk to building and demand | tick |  | 3 Wait for answer | Otherwise f_b8 = gm_RandomMod(2). | `answer = coin` | `gm_CalculateGebaeudeValue` `gm_RandomMod` `gm_RandomFloat01` `gm_AddTime` `cm_SendSetHE` | `0x00553729` |
| 16 | 3 Wait for answer | tick | `answer == 1` | 4 Protection period or leave | The owner pays and the building is protected for 0x30 hours. Building bit 0x100 is set and the demand goes from the building owner to the collector's house. It is added to the round value of the home building (+0xbc) if set. The collector's house gets text 0x1a8d, voice _NACHRICHTEN_HS_84. When the human owner agreed in the dialog, this is the second transfer of the same demand. | `paid = 1`<br>`protected_bit = 1`<br>`message = 0x1a8d` | `cm_RequestChangeBits` `cm_RequestTransferCurrencyNoKill` `gm_StartFilteredEntitySearch` `gm_AddTime` `cm_SendSetHE` `io_FormatTextBuffer` `he_PostEntityMessage` | `0x00553904` |
| 17 | 3 Wait for answer | tick | `answer == 0` | 4 Protection period or leave | Refused: text 0x1a8e with voice _NACHRICHTEN_HS_85, next run in 5 minutes. | `message = 0x1a8e` | `gm_AddTime` `cm_SendSetHE` `io_FormatTextBuffer` `he_PostEntityMessage` | `0x005539b0` |
| 18 | 3 Wait for answer | tick |  | 4 Protection period or leave | Any other value (2: no answer or already protected): text 0x1a8f, next run in 5 minutes. | `message = 0x1a8f` | `gm_AddTime` `cm_SendSetHE` `io_FormatTextBuffer` `he_PostEntityMessage` | `0x00553a45` |
| 19 | 4 Protection period or leave | tick |  | -1 / -2 Cleanup | After a paid demand, posts text 0x1a90 to both houses. Releases the collector's action slot, walks him back to +0xbc / +0xc0 and sends state -1, run again in 2 minutes. | `message = (answer == 1) ? 0x1a90 : message` | `io_FormatTextBuffer` `he_PostEntityMessage` `he_AssignActionSlot` `cm_SendCancelCharacterActions` `ch_StartMovement` `gm_AddTime` `cm_SendSetHE` | `0x00553b99` |
| 20 | 3 Wait for answer | dialog-pay |  | 3 Wait for answer | The human owner agrees to pay in the dialog. Button 2 of the dialog action (kind 0x63) writes f_b8 = 1 into this record, makes it due now, sets building bit 0x100 and transfers the demand. | `answer = 1`<br>`paid = 1`<br>`protected_bit = 1` | `cm_SendSetHE` `cm_RequestChangeBits` `cm_RequestTransferCurrencyNoKill` | `he_RunSchutzgeldDialog.c:87` |
| 21 | 3 Wait for answer | dialog-refuse |  | 3 Wait for answer | The human owner refuses to pay in the dialog. Button 1 writes f_b8 = 0 and makes this record due now. | `answer = 0` | `cm_SendSetHE` | `he_RunSchutzgeldDialog.c:104` |
| 22 | 1 Send collector | cancel |  | -1 / -2 Cleanup | External write of -1 or -2 to action_state. |  |  | `0x005534d0` |
| 23 | 2 Walk to building and demand | cancel |  | -1 / -2 Cleanup | External write of -1 or -2 to action_state. |  |  | `0x005534d0` |
| 24 | 3 Wait for answer | cancel |  | -1 / -2 Cleanup | External write of -1 or -2 to action_state. |  |  | `0x005534d0` |
| 25 | 4 Protection period or leave | cancel |  | -1 / -2 Cleanup | External write of -1 or -2 to action_state. |  |  | `0x005534d0` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | he_InitSchutzgeld(action) | Start handler registered for action kind 98. |
| `tick` | he_RunSchutzgeld(action) | One call from the action scheduler. |
| `dialog-pay` | Dialog button 2 (pay) | he_RunSchutzgeldDialog on the owner's side, d2_DialogButtonAction == 2. |
| `dialog-refuse` | Dialog button 1 (refuse) | he_RunSchutzgeldDialog, d2_DialogButtonAction == 1. |
| `cancel` | action_state = -1 / -2 | Code outside this function ends the action. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `suspended` | input | bool | 0 |  | Record flag 4 (+0x78): the record is held back. The init and run handlers do nothing while it is set, except for the -1 / -2 cleanup. |
| `cmd_done` | input | bool | 1 |  | pending_command_id (+0x84) is -1 or cm_GetCommandStatus reports it finished. |
| `collector_found` | input | bool | 1 |  | gm_LookupEntityRecordById(+0xac) found the collector. |
| `building_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch(1, 1, +0xb0) found the target building. |
| `building_owned` | input | bool | 1 |  | The building's owner slot (+0x27) is not 0xffff. |
| `moving` | input | bool | 0 |  | The collector's character instance has +0x128 nonzero (still walking). |
| `target_is_player` | input | bool | 0 |  | The owner's slot kind is 6 or 7. |
| `already_protected` | input | bool | 0 |  | Building state flag 0x100 (+0x5a) is set. |
| `npc_gives_in` | input | bool | 0 |  | Slot class is 11 or the chance roll succeeds. |
| `coin` | input | int | 0 | 0..1 | gm_RandomMod(2). |
| `owns_protection` | input | bool | 1 |  | Record flag 2 (+0x78). Set outside this function; gates the bit clear on cleanup. |
| `answer` | internal | int | -1 | 0 = refused, 1 = pays, 2 = no answer or already protected, -1 = unset | f_b8 (+0xb8). |
| `paid` | output | bool | 0 |  | cm_RequestTransferCurrencyNoKill was requested. |
| `protected_bit` | output | bool | 0 |  | Building bit 0x100 as last requested by this action. |
| `message` | output | int | 0 | 0 = none, 6797 = 0x1a8d paid, 6798 = 0x1a8e refused, 6799 = 0x1a8f no deal, 6800 = 0x1a90 protection over | Last text id posted to the collector's house. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunSchutzgeld` | native disassembly | NEAR_MATCHING | GOLDTL `0x00553490` | [`he_RunSchutzgeld.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunSchutzgeld.c) |
| `he_InitSchutzgeld` | C source | RELOC | GOLDTL `0x00553420` | [`he_InitSchutzgeld.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitSchutzgeld.c) |
| `he_RunSchutzgeldDialog` | C source | RELOC | GOLDTL `0x00553110` | [`he_RunSchutzgeldDialog.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunSchutzgeldDialog.c) |

## Sub-machines

- [Schutzgeld answer field (f_b8)](action-schutzgeld-answer.md): The answer to a protection money demand, kept in f_b8 of the Schutzgeld action record. State 2 of the action writes it for computer owners, the owner's dialog action writes it for human owners, and state 3 and 4 read it. Kind 0x62 is HE_SCHUTZGELD (protection money) in he_ActionNames.

## Notes

- he_RunSchutzgeld is NEAR_MATCHING in GOLDTL and GOLDDETL (0x00539840). States, state writes and guards were confirmed in the GOLDTL disassembly (jump table at 0x00553c48 for states 1 to 4) and agree with the C body.
- The run handler never compares +0x52 with the game time. It only sets it, so the waits depend on the scheduler honoring +0x52; that scheduler is outside this slice part.
- With answer 1 from the dialog, both he_RunSchutzgeldDialog (line 90) and state 3 (0x00553875) request the currency transfer and the bit change. The second request has an effect: cm_ExTransferCurrency (RELOC, GOLDTL 0x004c7bb0) has no duplicate check and simply subtracts the amount from the payer (gm_SubObjectNoKill) and adds it to the receiver, so the owner pays the demand twice and the round value of the home building (+0xbc) grows twice (he_RunSchutzgeldDialog.c:97-99 and state 3 at 0x00553888-0x0055389e). The cm_SendSetHE(3) of the dialog carries f_b8 = 1 to the driving peer, which then runs state 3. Setting bit 0x100 twice changes nothing.
- If the dialog expires unanswered, f_b8 stays 2 and state 3 posts text 0x1a8f.
- Record flag 4 (+0x78) means the record is held back, so the handlers skip it. The meaning of flag 2 is not settled.
- he_InitSchutzgeld carries only a GOLDDETL ADDRESS annotation in its file; functions.tsv lists GOLD 0x0054b3c0, GOLDTL 0x00553420 and GOLDDETL 0x005397d0, all RELOC. he_RunSchutzgeld has no GOLD entry.
