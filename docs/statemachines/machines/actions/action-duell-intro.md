# Duell prompt popup, kind 0x46 (HE_BELEIDIGUNG_MSG)

Generated from [`data/actions/action-duell-intro.json`](../../data/actions/action-duell-intro.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Beleidigung (insult) and duel, kind 0x47 (HE_BELEIDIGUNG)](action-duell-cutscene.md)

Action kind 0x46, HE_BELEIDIGUNG_MSG (message about an insult) in he_ActionNames, created by he_StartDuellCutscene for a player target. It opens an action popup that asks the target to accept or decline the Duell (duel), waits up to 2 game hours for a button, and reports the answer to the kind 0x47 record whose serial it carries at +0xac. The record has flags 9, so he_RunQueuedActions steps it on every pass instead of he_RunDueActions.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-duell-intro)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 5 | 12 | `((HE_ACTION_RECORD*) o)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Duell prompt popup, kind 0x46 (HE_BELEIDIGUNG_MSG)](../../svg/actions/action-duell-intro.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Open popup" as s1
    state "1 Waiting for button" as s2
    state "-2 Cancelled by framework" as s3
    state "Record freed" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create
    s1 --> s4: tick [!duel_valid]
    s1 --> s2: tick [duel_valid && popup_created]
    s1 --> s4: tick [duel_valid && !popup_created]
    s2 --> s4: tick [!duel_valid]
    s2 --> s4: tick [deadline_passed]
    s2 --> s2: tick [!prompt_active || button == -1]
    s2 --> s4: tick [button == 2]
    s2 --> s4: tick [button == 1]
    s2 --> s4: tick [button != 1 && button != 2]
    any_state --> s3: cancel
    s3 --> s4: tick
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The prompt action has just been created for the challenged player and has not shown anything yet. |  |
| 0 Open popup | `0` | normal | The duel prompt still has to be opened on the challenged player's screen. |  |
| 1 Waiting for button | `1` | normal | The challenged player sees the popup with the challenger's portrait and can accept or decline. The offer lapses after 2 game hours. |  |
| -2 Cancelled by framework | `-2` | normal | Value -1 is handled the same way but no code path found writes -1 to a kind 0x46 record. |  |
| Record freed |  | final | The prompt is closed and its record is released. The answer, if any, has been passed to the duel request. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create |  | 0 Open popup | The prompt starts its life with a 2 hour deadline, measured from creation until the popup is actually opened. |  | `gm_AddTime` | `he_InitDuellIntro:4` |
| 1 | 0 Open popup | tick | `!duel_valid` | Record freed | The duel is off because the request or a duelist is gone, so the player is not asked. Closes the popup if one exists. If the kind 0x47 record was found: its due_time = now and cm_SendSetHE(-1) for it. Then he_FreeAction. | `answer = duel_found ? 3 : 0` | `d2_CloseActionPopup` `cm_SendSetHE` `he_FreeAction` | `he_RunDuellIntro:76` |
| 2 | 0 Open popup | tick | `duel_valid && popup_created` | 1 Waiting for button | The challenged player sees who demands the duel and has two hours to answer. Popup built: voice sample NeueMessage_s_01 unless gm_InWorldHud == 2, text 0x1d6c, portrait tile of the challenger, text 0x1d6b. Start time = now, due_time = now + 2 hours, action_state++. |  | `d2_CreateActionPopupSlot` `sb_PlayVoice` `d2_SetForm` `io_AppendText` `d2_BuildPersonStatusDesc` `d2_DrawPersonTile` `gm_AddTime` | `he_RunDuellIntro:68` |
| 3 | 0 Open popup | tick | `duel_valid && !popup_created` | Record freed | No popup slot: the record is freed without telling the kind 0x47 record, which then runs into its own 24 hour timeout. |  | `d2_CreateActionPopupSlot` `he_FreeAction` | `he_RunDuellIntro:85` |
| 4 | 1 Waiting for button | tick | `!duel_valid` | Record freed | The duel request or one of the duelists vanished while the popup was open. The popup closes and the request, if it still exists, is ended. | `answer = duel_found ? 3 : 0` | `d2_CloseActionPopup` `cm_SendSetHE` `he_FreeAction` | `he_RunDuellIntro:76` |
| 5 | 1 Waiting for button | tick | `deadline_passed` | Record freed | The player let the two hours pass, which counts as a refusal. he_DeclineDuell runs and the popup closes. | `answer = 2` | `he_DeclineDuell` `d2_CloseActionPopup` `he_FreeAction` | `he_RunDuellIntro:20` |
| 6 | 1 Waiting for button | tick | `!prompt_active \|\| button == -1` | 1 Waiting for button | The player has not answered yet, or another prompt currently has the input focus. Keep waiting. |  |  | `he_RunDuellIntro:26` |
| 7 | 1 Waiting for button | tick | `button == 2` | Record freed | The player accepts the duel. Both duelists are notified and the duel request moves on to the agreed state. | `answer = 1` | `he_AcceptDuell` `d2_CloseActionPopup` `he_FreeAction` | `he_RunDuellIntro:32` |
| 8 | 1 Waiting for button | tick | `button == 1` | Record freed | The player refuses the duel. The refusal costs the target favor with the office holders and ends the request. | `answer = 2` | `he_DeclineDuell` `d2_CloseActionPopup` `he_FreeAction` | `he_RunDuellIntro:35` |
| 9 | 1 Waiting for button | tick | `button != 1 && button != 2` | Record freed | Any other button closes the popup and frees the record without calling accept or decline. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunDuellIntro:38` |
| 10 | any state | cancel |  | -2 Cancelled by framework | The challenged character is gone or dead, so the framework marks the prompt as cancelled. |  |  | `he_CancelInvalidBuildingAction:41` |
| 11 | -2 Cancelled by framework | tick |  | Record freed | Same abort path as an invalid duel record. | `answer = duel_found ? 3 : 0` | `d2_CloseActionPopup` `cm_SendSetHE` `he_FreeAction` | `he_RunDuellIntro:76` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | he_InitDuellIntro() | Create handler: start time (+0x44) = now, due_time = now + 2 hours. |
| `tick` | he_RunDuellIntro() | Dispatch call from he_RunQueuedActions. |
| `cancel` | he_CancelInvalidBuildingAction() | The framework writes action_state = -2 when the owner entity (the target) is gone or dead (kind 0x46 is in its list). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `duel_valid` | input | bool | 1 |  | he_StartHandlungSearch(1, 1, +0xac) found the kind 0x47 record and both of its duelists exist. |
| `duel_found` | input | bool | 1 |  | The kind 0x47 record itself was found (needed to send it -1 on abort). |
| `popup_created` | input | bool | 1 |  | d2_CreateActionPopupSlot left a slot pointer at +0x74. |
| `deadline_passed` | input | bool | 0 |  | gm_CompareGameTime(gm_GameTime, +0x52) > 0: more than 2 hours since the popup opened. |
| `prompt_active` | input | bool | 0 |  | he_ActivePromptActorId equals this popup's dialog id (slot + 8). |
| `button` | input | int | -1 | 0 = other, 1 = decline, 2 = accept, -1 = none | d2_DialogButtonAction. The accept button is 2 in GoldTL and GoldDETL, 0 in Gold. |
| `answer` | output | int | 0 | 0 = none, 1 = accepted, 2 = declined, 3 = aborted | What was reported to the kind 0x47 record. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_InitDuellIntro` | C source | RELOC | GOLDTL `0x0054f340` | [`he_InitDuellIntro.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitDuellIntro.c) |
| `he_RunDuellIntro` | C source | RELOC | GOLDTL `0x0054f600` | [`he_RunDuellIntro.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunDuellIntro.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |

## Notes

- Gold edition: accept button value is 0 instead of 2 and the popup uses the Gold control layout (the DUELL_ macros above he_RunDuellIntro). The state logic is the same.
- Any action_state other than 0, 1, -1, -2 returns without action (default case).
- The flags value 9 comes from the create request built in he_StartDuellCutscene:110; bit 8 puts the record in he_ActiveActions, which he_RunQueuedActions walks without a due time check.
