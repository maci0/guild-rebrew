# Kerkermeister bestechen (bribe the jailer), kind 0x39 (HE_KERKER_MEISTER_BESTECHEN)

Generated from [`data/actions/action-captive-release-offer.json`](../../data/actions/action-captive-release-offer.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

A prisoner A (+0xac) offers the jailer B (+0xb0) the amount at +0xb4 to be let go. Kind 0x39, HE_KERKER_MEISTER_BESTECHEN (bribe the jailer) in he_ActionNames. A player B (entity state 6 or 7) gets a popup and answers with a button. For any other B the outcome is rolled with gm_RollFavorRatioCheck once the due time has passed. If the bribe is accepted, A gets text 0x19b3 and is released: cm_SendBlockCharacter(A, -f_1b1) brings the block counter +0x1b1 to 0. If it is refused, A gets text 0x19b4 and stays locked up.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-captive-release-offer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 7 | 18 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Kerkermeister bestechen (bribe the jailer), kind 0x39 (HE_KERKER_MEISTER_BESTECHEN)](../../svg/actions/action-captive-release-offer.svg)

```mermaid
stateDiagram-v2
    state "Record allocated" as s0
    state "0 Open popup" as s1
    state "1 Wait for answer" as s2
    state "2 Automatic decision" as s3
    state "-1 Cancelled" as s4
    state "-2 Owner invalid" as s5
    state "Record freed" as s6
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: create
    any_state --> s5: cancel
    any_state --> s4: abort
    any_state --> s6: tick [!both_found]
    any_state --> s3: tick [!b_is_player && due]
    s1 --> s1: tick [!b_is_player]
    s2 --> s2: tick [!b_is_player]
    s4 --> s4: tick [!b_is_player]
    s5 --> s5: tick [!b_is_player]
    s3 --> s6: [favor_roll]
    s3 --> s6
    s1 --> s2: tick
    s2 --> s2: tick [!prompt_active || selection == -1]
    s2 --> s6: tick [selection == 2]
    s2 --> s6: tick [selection == 1]
    s2 --> s6: tick
    s4 --> s6: tick
    s5 --> s6: tick
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Record allocated |  | initial | The request was accepted and a record slot filled; the create handler of this action kind is about to run once. |  |
| 0 Open popup | `0` | normal | A human jailer is offered the bribe. The popup has not been shown yet. |  |
| 1 Wait for answer | `1` | normal | The popup with the bribe is open and the jailer has not answered yet. |  |
| 2 Automatic decision | `2` | choice | Written and handled in the same call when B is not a player. |  |
| -1 Cancelled | `-1` | normal | The action was cancelled or has finished and asked for its own removal. The next dispatch cleans up. |  |
| -2 Owner invalid | `-2` | normal | The framework found the owner entity gone or replaced and marked the action for removal. |  |
| Record freed |  | final | The record slot is zeroed and free for a new action. Nothing of this action remains. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Record allocated | create |  | 0 Open popup | Due time = now + 1 hour + (gm_RandomMod(0x1e) - 0x14) minutes. |  | `gm_AddTime` `gm_RandomMod` | `he_StartCaptiveReleaseOffer:4` |
| 1 | any state | cancel |  | -2 Owner invalid | The owner entity of the action no longer exists or was replaced. The framework marks the record so the handler removes it on this dispatch. Kind 0x39 is not checked for a dead owner. |  |  | `he_CancelInvalidBuildingAction:41` |
| 2 | any state | abort |  | -1 Cancelled | Another part of the game cancels this action. The handler sees the cancel value on its next dispatch. |  |  | `cm_ExSetHE:19` |
| 3 | any state | tick | `!both_found` | Record freed | The prisoner or the jailer no longer exists, so the bribe is dropped. |  | `he_FreeAction` | `he_RunCaptiveReleaseOffer:14` |
| 4 | any state | tick | `!b_is_player && due` | 2 Automatic decision | The response time has passed, so the computer controlled jailer decides now. Every state value, including -1 and -2, is replaced by 2. |  |  | `he_RunCaptiveReleaseOffer:21` |
| 5 | 0 Open popup | tick | `!b_is_player` | 0 Open popup | A computer controlled jailer takes his time: nothing happens until the response time has passed. |  |  | `he_RunCaptiveReleaseOffer:19` |
| 6 | 1 Wait for answer | tick | `!b_is_player` | 1 Wait for answer | A computer controlled jailer takes his time: nothing happens until the response time has passed. |  |  | `he_RunCaptiveReleaseOffer:19` |
| 7 | -1 Cancelled | tick | `!b_is_player` | -1 Cancelled | A computer controlled jailer takes his time: nothing happens until the response time has passed. |  |  | `he_RunCaptiveReleaseOffer:19` |
| 8 | -2 Owner invalid | tick | `!b_is_player` | -2 Owner invalid | A computer controlled jailer takes his time: nothing happens until the response time has passed. |  |  | `he_RunCaptiveReleaseOffer:19` |
| 9 | 2 Automatic decision | automatic | `favor_roll` | Record freed | The jailer takes the bribe. The prisoner A gets text 0x19b3 and walks free: cm_SendBlockCharacter(A, -f_1b1) brings the block counter down to 0. | `result = 1` | `gm_RollFavorRatioCheck` `he_PostEntityMessage` `cm_SendBlockCharacter` `he_FreeAction` | `he_RunCaptiveReleaseOffer:71` |
| 10 | 2 Automatic decision | automatic |  | Record freed | The jailer refuses the bribe. The prisoner A gets text 0x19b4 and stays locked up. cm_RequestCopyEntityData(A, B, 10, 1) also changes the favor between the two by 10. | `result = 2` | `gm_RollFavorRatioCheck` `he_PostEntityMessage` `cm_RequestCopyEntityData` `he_FreeAction` | `he_RunCaptiveReleaseOffer:76` |
| 11 | 0 Open popup | tick |  | 1 Wait for answer | Creates the popup (form Berufe Messagebox Meisterpruefung, type 0x5ec) with text 0x19b2. |  | `d2_CreateActionPopupSlot` `d2_SetForm` `io_AppendText` | `he_RunCaptiveReleaseOffer:30` |
| 12 | 1 Wait for answer | tick | `!prompt_active \|\| selection == -1` | 1 Wait for answer | The player has not pressed a button of this popup yet. |  |  | `he_RunCaptiveReleaseOffer:34` |
| 13 | 1 Wait for answer | tick | `selection == 2` | Record freed | The player B, the jailer who was offered a bribe (kind 0x39 is HE_KERKER_MEISTER_BESTECHEN, bribe the jailer, in he_ActionNames), accepts. A is told with text 0x19b3 and walks free: cm_SendBlockCharacter(A, -f_1b1) brings A's block counter +0x1b1 down to 0. GoldTL and GoldDETL test selection == 2, GOLD tests selection == 0 here. | `result = 1` | `he_PostEntityMessage` `cm_SendBlockCharacter` `d2_CloseActionPopup` `he_FreeAction` | `he_RunCaptiveReleaseOffer:47` |
| 14 | 1 Wait for answer | tick | `selection == 1` | Record freed | The jailer, a human player, refuses the bribe. Only text 0x19b4 is sent; no cm_RequestCopyEntityData on this path. | `result = 2` | `he_PostEntityMessage` `d2_CloseActionPopup` `he_FreeAction` | `he_RunCaptiveReleaseOffer:51` |
| 15 | 1 Wait for answer | tick |  | Record freed | The popup was closed with a button that is neither accept nor refuse. The bribe ends without any message. | `result = 3` | `d2_CloseActionPopup` `he_FreeAction` | `he_RunCaptiveReleaseOffer:54` |
| 16 | -1 Cancelled | tick |  | Record freed | The cancelled action is removed and its record slot released. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunCaptiveReleaseOffer:59` |
| 17 | -2 Owner invalid | tick |  | Record freed | The cancelled action is removed and its record slot released. |  | `d2_CloseActionPopup` `he_FreeAction` | `he_RunCaptiveReleaseOffer:59` |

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
| `both_found` | input | bool | 1 |  | gm_LookupEntityRecordById found the prisoner A (+0xac) and the jailer B (+0xb0). |
| `b_is_player` | input | bool | 1 |  | The jailer B is a human player: entity state 6 or 7. |
| `due` | input | bool | 1 |  | gm_CompareGameTime(action+0x52, gm_GameTime) <= 0. |
| `prompt_active` | input | bool | 0 |  | he_ActivePromptActorId equals the popup's dialog id (slot+8). |
| `selection` | input | int | -1 | 0 = accept in GOLD, 1 = refuse, 2 = accept in GoldTL and GoldDETL, -1 = none yet | d2_DialogButtonAction, the button the player pressed in the popup. GOLD uses 0 for accept, GoldTL and GoldDETL use 2. The machine follows GoldTL. |
| `favor_roll` | input | bool | 0 |  | gm_RollFavorRatioCheck(A index, B index, +0xb4, A->f_1b1 * 16000) != 0: the jailer takes the bribe. The chance rises with the amount and B's favor and falls with the prisoner's remaining block counter. |
| `result` | output | int | 0 | 0 = none, 1 = accepted: text 0x19b3, cm_SendBlockCharacter(A, -f_1b1) releases A, 2 = refused: text 0x19b4, 3 = closed without text | How the bribe ended: the prisoner is released, refused, or the popup was closed without an answer. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunCaptiveReleaseOffer` | C source | RELOC | GOLDTL `0x00566d00` | [`he_RunCaptiveReleaseOffer.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunCaptiveReleaseOffer.c) |
| `he_StartCaptiveReleaseOffer` | C source | RELOC | GOLDTL `0x00566cb0` | [`he_StartCaptiveReleaseOffer.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartCaptiveReleaseOffer.c) |
| `he_RunCaptiveReleaseOffer` | C source | RELOC | GOLD `0x0055ea20` | [`he_RunCaptiveReleaseOffer.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunCaptiveReleaseOffer.c) |
| `he_CancelInvalidBuildingAction` | C source | RELOC | GOLDTL `0x00546be0` | [`he_CancelInvalidBuildingAction.c`](../../../../src/Develop/DieGildeAddOn/game/he_CancelInvalidBuildingAction.c) |
| `cm_ExSetHE` | C source | RELOC | GOLDTL `0x004c9340` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- Edition difference: he_RunCaptiveReleaseOffer:41 releases character A on selection == 0, GoldTL and GoldDETL on selection == 2. Nothing else differs.
- The player refusal (selection 1) posts text 0x19b4 without cm_RequestCopyEntityData, unlike the automatic refusal. The handler moves no money on any path, so the bribe at +0xb4 is not paid here.
- Texts (Massnahmen/Text_M30_Kerker_Zellenoptionen.res, English): 0x19b2 'A prisoner has a request: X offers you %T to be released from custody. Will you let X go free or continue to stew?' with an accept and a refuse button; 0x19b3 'Lucky you! X pockets your bonus and sets you free.'; 0x19b4 'X is not very impressed with your %T and leaves you to stew for a while longer.' They confirm the accept and refuse reading of the two paths.
