# Beleidigung (insult) and duel, kind 0x47 (HE_BELEIDIGUNG)

Generated from [`data/actions/action-duell-cutscene.json`](../../data/actions/action-duell-cutscene.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

A character insults another, and the two may fight a Duell (duel). Kind 0x47, HE_BELEIDIGUNG (insult) in he_ActionNames. The create handler records crime 4 and decides the answer: a player target gets a prompt action (kind 0x46, HE_BELEIDIGUNG_MSG) and the record waits in state 1, an AI target accepts (state 2) or declines (state -1) on a skill roll. In state 2 the record waits for its due time, then the driving peer queues the duel cutscene packet and ends the action. Bit 0x400 in entity field +0x1c8 marks both duelists while the duel is pending.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-duell-cutscene)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 7 | 22 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Beleidigung (insult) and duel, kind 0x47 (HE_BELEIDIGUNG)](../../svg/actions/action-duell-cutscene.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Waiting for state packet" as s1
    state "1 Waiting for player answer" as s2
    state "2 Duel agreed, waiting for due time" as s3
    state "-1 Ended" as s4
    state "-2 Cancelled by framework" as s5
    state "Record freed" as s6
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create [!authority]
    s0 --> s4: create [lookup_failed && already_duelling]
    s0 --> s2: create [target_is_player]
    s0 --> s3: create [ai_accepts]
    s0 --> s4: create [!ai_accepts]
    s1 --> s2: set-he [synced_state == 1]
    s1 --> s3: set-he [synced_state == 2]
    s1 --> s4: set-he [synced_state == -1]
    s1 --> s1: tick
    s2 --> s3: accept
    s2 --> s4: decline
    s2 --> s4: prompt-aborted
    s2 --> s2: tick [!cmd_done || !authority]
    s2 --> s4: tick [cmd_done && authority]
    s3 --> s3: tick [!cmd_done || !authority]
    s3 --> s4: tick [cmd_done && authority && both_found]
    s3 --> s4: tick [cmd_done && authority && !both_found]
    s4 --> s4: tick [!cmd_done]
    s4 --> s6: tick [cmd_done]
    s5 --> s5: tick [!cmd_done]
    s5 --> s6: tick [cmd_done]
    any_state --> s5: cancel
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The challenger has demanded a duel and the target has not been asked yet. action_state is 0 and the create handler has not run. |  |
| 0 Waiting for state packet | `0` | normal | The create handler left action_state at 0: either this peer lacks flags & 2, or the cm_SendSetHE packet has not been applied yet. Dispatch does nothing in state 0. |  |
| 1 Waiting for player answer | `1` | normal | A kind 0x46 prompt action runs on the target player's side. due_time = creation + 24 hours acts as a timeout. | [Duell prompt popup, kind 0x46 (HE_BELEIDIGUNG_MSG)](action-duell-intro.md) |
| 2 Duel agreed, waiting for due time | `2` | normal | Both sides have agreed and the duel takes place one day after the challenge. due_time = creation + 24 hours (never rewritten by he_AcceptDuell). |  |
| -1 Ended | `-1` | normal | The duel request is finished: declined, timed out, rejected, or the cutscene has been handed off. The record only waits for its cleanup call. |  |
| -2 Cancelled by framework | `-2` | normal | The challenger stopped being valid while the duel was pending. The handler cleans up exactly as for a normal end. |  |
| Record freed |  | final | The action is over. The record slot is zeroed and can be reused by a new action. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create | `!authority` | 0 Waiting for state packet | This peer does not decide about the duel and waits to hear the answer. pending_command_id = -1, due_time = now + 24 hours, +0x56 = 6, +0x58 = 0x1e. Nothing else without flags & 2. |  |  | `he_StartDuellCutscene:20` |
| 1 | Record allocated | create | `lookup_failed && already_duelling` | -1 Ended | The request is turned down because a duelist is missing and the pair is already marked for a duel. due_time = now + 2 minutes, cm_SendSetHE(-1). |  | `gm_AddTime` `cm_SendSetHE` | `he_StartDuellCutscene:30` |
| 2 | Record allocated | create | `target_is_player` | 1 Waiting for player answer | Crime 4 recorded. Sends a create request for action kind 0x46 (flags 9, owner = target, payload = this record's serial), then due_time = now + 24 hours, cm_SendSetHE(1) and bit 0x400 on both duelists. | `marked = 1` | `gm_LookupEntityRecordById` `gm_TryRecordCrime` `gm_AdvanceGameTime` `cm_SendCopyEntityData` `gm_AddTime` `cm_SendSetHE` `cm_RequestChangeBits` | `he_StartDuellCutscene:119` |
| 3 | Record allocated | create | `ai_accepts` | 2 Duel agreed, waiting for due time | AI target accepts: bit 0x400 on both, due_time = now + 24 hours, text 0x1d83 to a player challenger, cm_SendSetHE(2). | `marked = 1` | `gm_LookupEntityRecordById` `gm_TryRecordCrime` `gm_CalcSkillDuelScore` `gm_RandomFloat01` `cm_RequestChangeBits` `gm_AddTime` `io_FormatTextBuffer` `he_PostEntityMessage` `cm_SendSetHE` | `he_StartDuellCutscene:67` |
| 4 | Record allocated | create | `!ai_accepts` | -1 Ended | AI target declines: text 0x1d81 to a player challenger, office holders' favor for the target drops by 9 + skill(challenger, 4) * 8 + random(0..7), cm_RequestCopyEntityData(target, challenger, -0x14, 1), due_time = now + 2 minutes, cm_SendSetHE(-1). | `favor_penalty = 1` | `gm_LookupEntityRecordById` `gm_TryRecordCrime` `gm_CalcSkillDuelScore` `gm_RandomFloat01` `io_FormatTextBuffer` `he_PostEntityMessage` `srv_GetEntityOfficeSlot` `gm_RandomMod` `gm_GetEntitySkill` `amt_AdjustOfficeHoldersFavor` `cm_RequestCopyEntityData` `gm_AddTime` `cm_SendSetHE` | `he_StartDuellCutscene:99` |
| 5 | 0 Waiting for state packet | set-he | `synced_state == 1` | 1 Waiting for player answer | A peer that does not drive the action learns that the target player is being asked for an answer. |  |  | `cm_ExSetHE:19` |
| 6 | 0 Waiting for state packet | set-he | `synced_state == 2` | 2 Duel agreed, waiting for due time | A peer that does not drive the action learns that the duel was accepted. |  |  | `cm_ExSetHE:19` |
| 7 | 0 Waiting for state packet | set-he | `synced_state == -1` | -1 Ended | A peer that does not drive the action learns that the duel request ended without a duel. |  |  | `cm_ExSetHE:19` |
| 8 | 0 Waiting for state packet | tick |  | 0 Waiting for state packet | Jump table entry for state 0 returns. |  |  | `0x00550088` |
| 9 | 1 Waiting for player answer | accept |  | 2 Duel agreed, waiting for due time | The challenged player accepts, and both duelists are bound to the duel. Bit 0x400 is set on both, texts 0x1d83 and 0x1d82 go to player duelists, cm_SendSetHE(2). | `marked = 1` | `cm_RequestChangeBits` `io_FormatTextBuffer` `he_PostEntityMessage` `cm_SendSetHE` | `he_AcceptDuell:15` |
| 10 | 1 Waiting for player answer | decline |  | -1 Ended | Text 0x1d81 to a player challenger, bit 0x400 cleared (only inside the player challenger branch), favor penalty for the target, cm_RequestCopyEntityData(challenger, target, -0x14, 1), due_time = now, cm_SendSetHE(-1). | `favor_penalty = 1`<br>`marked = 0` | `io_FormatTextBuffer` `he_PostEntityMessage` `cm_RequestChangeBits` `srv_GetEntityOfficeSlot` `gm_RandomMod` `gm_GetEntitySkill` `amt_AdjustOfficeHoldersFavor` `cm_RequestCopyEntityData` `cm_SendSetHE` | `he_DeclineDuell:37` |
| 11 | 1 Waiting for player answer | prompt-aborted |  | -1 Ended | The question to the challenged player was withdrawn, so there is no duel. The prompt action sets due_time = now and sends cm_SendSetHE(-1). |  | `cm_SendSetHE` | `he_RunDuellIntro:82` |
| 12 | 1 Waiting for player answer | tick | `!cmd_done \|\| !authority` | 1 Waiting for player answer | Still waiting: the state packet is not confirmed yet, or this peer does not drive the action. The player's prompt stays open. |  |  | `0x0054ff0d` |
| 13 | 1 Waiting for player answer | tick | `cmd_done && authority` | -1 Ended | No answer within 24 hours: bit 0x400 cleared on each duelist found, due_time = now + 2 minutes, cm_SendSetHE(-1). | `marked = 0` | `gm_LookupEntityRecordById` `cm_RequestChangeBits` `gm_AddTime` `cm_SendSetHE` | `0x0054ffa7` |
| 14 | 2 Duel agreed, waiting for due time | tick | `!cmd_done \|\| !authority` | 2 Duel agreed, waiting for due time | The duel is agreed but this call does nothing: the state packet is not confirmed yet, or this peer does not drive the action. |  |  | `0x0054fdb0` |
| 15 | 2 Duel agreed, waiting for due time | tick | `cmd_done && authority && both_found` | -1 Ended | The day of the duel has come; it is fought in a cutscene 30 minutes later. Builds a 0x114 byte cutscene packet (byte +8 = 4, byte +0x26 = 0xa2, byte +0x30 = 2, actor = challenger, target = target, sender = local player's entity, start time = now + 30 minutes) and enqueues it. Then clears bit 0x400 on both, due_time = now + 2 minutes, cm_SendSetHE(-1). | `cutscene_queued = 1`<br>`marked = 0` | `gm_LookupEntityRecordById` `gm_AddTime` `cm_EnqueueStagedPacket` `cm_RequestChangeBits` `cm_SendSetHE` | `0x0054fe77` |
| 16 | 2 Duel agreed, waiting for due time | tick | `cmd_done && authority && !both_found` | -1 Ended | A duelist is gone: no cutscene. Bit 0x400 cleared on the one still found, cm_SendSetHE(-1). | `marked = 0` | `gm_LookupEntityRecordById` `cm_RequestChangeBits` `gm_AddTime` `cm_SendSetHE` | `0x0054fef1` |
| 17 | -1 Ended | tick | `!cmd_done` | -1 Ended | Cleanup waits until the network command that ended the action has been confirmed. |  |  | `0x0054fd86` |
| 18 | -1 Ended | tick | `cmd_done` | Record freed | With flags & 2: bit 0x400 is cleared on each duelist found, whoever set it, due_time = now + 2 minutes and one more cm_SendSetHE(-1). Then he_FreeAction. After an AI decline this record never set the bit, so a mark from another pending duel of either character is removed too. | `marked = 0` | `gm_LookupEntityRecordById` `cm_RequestChangeBits` `gm_AddTime` `cm_SendSetHE` `he_FreeAction` | `0x0055006c` |
| 19 | -2 Cancelled by framework | tick | `!cmd_done` | -2 Cancelled by framework | Cleanup waits until the last network command sent for this record has been confirmed. |  |  | `0x0054fd86` |
| 20 | -2 Cancelled by framework | tick | `cmd_done` | Record freed | Cleanup after a framework cancel: the driving peer removes the duel marker from both duelists and tells the other peers, then the record is freed. | `marked = 0` | `gm_LookupEntityRecordById` `cm_RequestChangeBits` `gm_AddTime` `cm_SendSetHE` `he_FreeAction` | `0x0055006c` |
| 21 | any state | cancel |  | -2 Cancelled by framework | The framework found the action's owner gone or dead and marked the record cancelled so the handler cleans up on its next call. |  |  | `he_CancelInvalidBuildingAction:41` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_StartDuellCutscene() | Create handler, called once from he_CreateEventFromRequest. |
| `tick` | he_RunDuellCutscene() | Dispatch call from he_RunDueActions once due_time has passed. |
| `accept` | he_AcceptDuell() | The target player pressed the accept button in the kind 0x46 prompt. |
| `decline` | he_DeclineDuell() | The target player declined, or the 2 hour prompt deadline passed. |
| `prompt-aborted` | he_RunDuellIntro() abort | The prompt action found itself cancelled or lost a duelist and sent cm_SendSetHE(-1) for this record. |
| `set-he` | cm_ExSetHE() | State packet from the driving peer arrives on a peer without flags & 2. |
| `cancel` | he_CancelInvalidBuildingAction() | The framework writes action_state = -2 when the owner entity is gone or dead (kind 0x47 is in its list). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `authority` | input | bool | 1 |  | flags & 2 (+0x78): this peer created and drives the action. Set only on the peer that issued the create request. Requesters put bit 2 in the request (for example amt_SendAction0x45:13); cm_ExCreateEvent:19-22 replaces it by bit 4 (replica) on a networked client that runs the create command without a status cell, and cm_ExecCommand passes a status cell only for commands this client queued itself (cm_ExecCommand:77-82). Without a network socket (cm_ExCreateEvent:10) the bit stays as requested. |
| `cmd_done` | input | bool | 1 |  | pending_command_id is -1 or cm_GetCommandStatus(pending_command_id) != 0. he_RunDuellCutscene returns at once while this is 0. |
| `lookup_failed` | input | bool | 0 |  | At creation, challenger or target was not found. Only then does the create handler test bit 0x400 (see notes). |
| `already_duelling` | input | bool | 0 |  | Bit 0x400 is set on challenger or target at creation. |
| `target_is_player` | input | bool | 0 |  | Target entity_state is 6 or 7. |
| `ai_accepts` | input | bool | 0 |  | gm_CalcSkillDuelScore(target, challenger, 3) + gm_RandomFloat01() >= 1.0. |
| `synced_state` | input | int | 1 | 1 = prompt pending, 2 = accepted, -1 = ended | Mode byte of the cm_ExSetHE packet that a peer without flags & 2 receives. |
| `both_found` | input | bool | 1 |  | Both duelists still exist when state 2 becomes due. |
| `marked` | output | bool | 0 |  | Bit 0x400 is set on both duelists. |
| `cutscene_queued` | output | bool | 0 |  | The duel cutscene packet (type 4, id 0xa2, start now + 30 minutes) was enqueued. |
| `favor_penalty` | output | bool | 0 |  | amt_AdjustOfficeHoldersFavor was applied to the target for declining. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartDuellCutscene` | C source | RELOC | GOLDTL `0x0054f910` | [`he_StartDuellCutscene.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartDuellCutscene.c) |
| `he_RunDuellCutscene` | native disassembly | RELOC | GOLDTL `0x0054fd60` | [`he_RunDuellCutscene.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunDuellCutscene.c) |
| `he_AcceptDuell` | C source | RELOC | GOLDTL `0x0054f3b0` | [`he_AcceptDuell.c`](../../../../src/Develop/DieGildeAddOn/game/he_AcceptDuell.c) |
| `he_DeclineDuell` | C source | RELOC | GOLDTL `0x0054f4a0` | [`he_DeclineDuell.c`](../../../../src/Develop/DieGildeAddOn/game/he_DeclineDuell.c) |
| `cm_ExSetHE` | C source | RELOC | GOLDTL `0x004c9340` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Sub-machines

- [Duell prompt popup, kind 0x46 (HE_BELEIDIGUNG_MSG)](action-duell-intro.md): Action kind 0x46, HE_BELEIDIGUNG_MSG (message about an insult) in he_ActionNames, created by he_StartDuellCutscene for a player target. It opens an action popup that asks the target to accept or decline the Duell (duel), waits up to 2 game hours for a button, and reports the answer to the kind 0x47 record whose serial it carries at +0xac. The record has flags 9, so he_RunQueuedActions steps it on every pass instead of he_RunDueActions.

## Notes

- The 820 native bytes of he_RunDuellCutscene at GOLDTL 0x0054fd60 were read in full: command gate at 0x0054fd86, jump table at 0x00550080 (-2 and -1 to 0x0054ffbf, 0 to return, 1 to 0x0054ff09, 2 to 0x0054fdac). The control flow and every cm_SendSetHE mode agree with the C body.
- Create handler guard, confirmed in native code at 0x0054f99b: the bit 0x400 test runs only when challenger or target is NULL, and it then dereferences that pointer. When both are found the test is skipped, so a pair that is already marked is not rejected here. Modelled as written (inputs lookup_failed and already_duelling).
- The cutscene itself (packet id 0xa2, presumably cut_MainDuell) is outside this machine.
- he_AcceptDuell and he_DeclineDuell do not check the current state of this record; the model fires them from state 1 because the prompt action exists only on that path.
- Create handler registered for action kind 0x47; the per-step handler is he_RunDuellCutscene, which owns the states after this decision.
- he_StartDuellCutscene:25-33: the code tests the 0x400 bit only when one of the two lookups returned 0, so it reads through a null record in that case and never rejects a busy pair whose lookups both succeeded. The model follows the code as written; the simulator falls through to the later branches when lookup_failed is set without busy_0x400, where the native code would fault.
