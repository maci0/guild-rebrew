# Event message box action

Generated from [`data/actions/he-run-event-messagebox.json`](../../data/actions/he-run-event-messagebox.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Action kind 0x11: one message box shown to the local player. State 0 opens the popup from one of seven templates chosen by the flag byte +0xf0, state 1 waits for a button, a timeout or, for cutscene invitations, the cutscene start. The handler runs only for the local player's house while the world HUD is active. Kind 0x11 is HE_MESSAGEBOX (message box) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-event-messagebox)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 7 | 27 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Event message box action](../../svg/actions/he-run-event-messagebox.svg)

```mermaid
stateDiagram-v2
    state "Created" as s0
    state "0 Open popup" as s1
    state "1 Wait for answer" as s2
    state "Answer check (state 1)" as s3
    state "Answer check (state -1)" as s4
    state "-1 / -2 End requested" as s5
    state "Freed" as s6
    state "any state" as any_state
    [*] --> s0
    s0 --> s6: start [!house_is_player]
    s0 --> s1: start
    s1 --> s1: step [!local]
    s1 --> s6: step [!popup_ok]
    s1 --> s2: step
    s2 --> s2: step [!local]
    s2 --> s4: step [f_cut && !cut_found]
    s2 --> s3: step [f_cut && !cut_due]
    s2 --> s6: step [f_cut && cut_flag80]
    s2 --> s4: step [f_cut]
    s2 --> s6: step [timeout]
    s2 --> s3: step
    s3 --> s2: [!prompt_active && !modal]
    s3 --> s2: [button == -1 && !modal]
    s3 --> s2: [button == 2 && f_qj && !bld_found]
    s3 --> s6: [button == 2]
    s3 --> s6: [button == 1 || modal || (button != -1 && modal_…]
    s3 --> s2
    s4 --> s5: [!prompt_active && !modal]
    s4 --> s5: [button == -1 && !modal]
    s4 --> s5: [button == 2 && f_qj && !bld_found]
    s4 --> s6: [button == 2]
    s4 --> s6: [button == 1 || modal || (button != -1 && modal_…]
    s4 --> s5
    s5 --> s5: step [!local]
    s5 --> s6: step
    any_state --> s5: cancel
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Created |  | initial | The action record exists but its start handler has not run yet. |  |
| 0 Open popup | `0` | normal | The message is waiting to be shown. The next call builds the popup window for the local player. |  |
| 1 Wait for answer | `1` | normal | The popup is on screen. The game waits for the player to click a button, for the message to expire or for the announced cutscene to begin. |  |
| Answer check (state 1) |  | choice | Shared button test at 0x0055fa09. |  |
| Answer check (state -1) |  | choice | Same test, reached after the cutscene branch wrote -1. |  |
| -1 / -2 End requested | `-1, -2` | normal | End or cancel was requested. The next handler call cleans up and frees the record. |  |
| Freed |  | final | The message box is closed or was never shown. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Created | start | `!house_is_player` | Freed | The slot kind of the record's house is not 6. |  | `he_FreeAction` | `he_event_messagebox.c:54` |
| 1 | Created | start |  | 0 Open popup | A message for a human player is ready to be shown. action_state = 0, voice handle +0xec = 0. |  |  | `he_event_messagebox.c:49` |
| 2 | 0 Open popup | step | `!local` | 0 Open popup | The message belongs to another player or the player is not in the world view, so nothing is shown yet. |  |  | `0x0055f5db` |
| 3 | 0 Open popup | step | `!popup_ok` | Freed | The UI has no free popup slot. The message is dropped without being shown. |  | `d2_CreateActionPopupSlot` `he_FreeAction` | `0x0055f7c0` |
| 4 | 0 Open popup | step |  | 1 Wait for answer | Template by +0xf0 bits: 2 quickjump (with 1: big), 1 big, 0x20 history, 4 cutscene, 0x40 help, else plain. Writes the text at +0x7c, plays NeueMessage_s_01 unless gm_InWorldHud is 2, bit 8 highlights the control, bit 0x10 queues the voice whose name is the second string stored after the text at +0x7c. Timeout: 24 hours for a cutscene, else 8 hours, doubled when the word at +0x56 is below 6. |  | `d2_CreateActionPopupSlot` `d2_CenterDialogWindows` `io_AppendText` `sb_PlayVoice` `d3snd_QueueSound` `gm_AddTime` | `0x0055f909` |
| 5 | 1 Wait for answer | step | `!local` | 1 Wait for answer | Not the local player's message or the world view is not active: the popup is not serviced this call. |  |  | `0x0055f5db` |
| 6 | 1 Wait for answer | step | `f_cut && !cut_found` | Answer check (state -1) | The event the player was invited to no longer exists, so the invitation ends. The cutscene record is gone: action_state = -1, then the answer check still runs. |  | `cut_FindCutsceneById` | `0x0055f93b` |
| 7 | 1 Wait for answer | step | `f_cut && !cut_due` | Answer check (state 1) | A cutscene invitation whose cutscene has not started yet. Only the buttons are checked. |  | `cut_FindCutsceneById` `gm_CompareGameTime` | `0x0055f956` |
| 8 | 1 Wait for answer | step | `f_cut && cut_flag80` | Freed | Cutscene start time passed and its flag byte +0x26 has bit 0x80: sets cutscene field +4 to 1 (skipped for a quickjump box with a building id when cutscene bit 0x10 is set), closes and frees. |  | `cut_FindCutsceneById` `gm_CompareGameTime` `d2_CloseActionPopup` `he_FreeAction` | `0x0055fc9d` |
| 9 | 1 Wait for answer | step | `f_cut` | Answer check (state -1) | The player did not answer before the event began, so it takes place without him. The local player is removed from the cutscene (directly when gm_ClientModeFlags & 8, by request when & 4) and action_state = -1. |  | `cut_FindCutsceneById` `gm_CompareGameTime` `cut_RemoveParticipant` `cm_RequestRemoveCutsceneParticipant` | `0x0055f9ba` |
| 10 | 1 Wait for answer | step | `timeout` | Freed | Game time is past +0x52. The queued voice is not stopped on this path. A help box (bit 0x40) clears tb_TimerPaused unless gm_ClientModeFlags & 4. | `result = 3` | `gm_CompareGameTime` `d2_CloseActionPopup` `he_FreeAction` | `0x0055fc85` |
| 11 | 1 Wait for answer | step |  | Answer check (state 1) | An ordinary message that has not expired. Only the buttons are checked. |  |  | `0x0055fa09` |
| 12 | Answer check (state 1) | automatic | `!prompt_active && !modal` | 1 Wait for answer | Neither this popup nor a modal UI action on it has the input focus, so the box stays open. |  |  | `0x0055fa2f` |
| 13 | Answer check (state 1) | automatic | `button == -1 && !modal` | 1 Wait for answer | The player has not pressed a button yet. The box stays open. |  |  | `0x0055fa49` |
| 14 | Answer check (state 1) | automatic | `button == 2 && f_qj && !bld_found` | 1 Wait for answer | Quickjump building not found: return without closing. A cutscene box has already set cutscene field +4 to 1, and d2_UiActionModalActive stays set. |  |  | `0x0055fbec` |
| 15 | Answer check (state 1) | automatic | `button == 2` | Freed | Button 2. A cutscene box sets cutscene field +4 to 1 (skipped for a quickjump box with a building id when cutscene bit 0x10 is set). A quickjump box enters the building +0xb0 at object +0xb4. Stops the voice, a help box clears tb_TimerPaused unless gm_ClientModeFlags & 4, closes and frees. d2_UiActionModalActive is not cleared on this path. | `result = 2` | `cut_FindCutsceneById` `gm_StartFilteredEntitySearch` `d2_EnterBuildingObjekt` `sb_StopVoice` `io_ClearInputState` `d2_CloseActionPopup` `he_FreeAction` | `0x0055fc9d` |
| 16 | Answer check (state 1) | automatic | `button == 1 \|\| modal \|\| (button != -1 && modal_any)` | Freed | Button 1, a modal UI action on this popup, or any other button value while a modal UI action is active on any popup. A cutscene box whose cutscene still exists is handled as when the cutscene starts: with cutscene flag 0x80 it sets cutscene field +4 to 1 (same quickjump exception), otherwise the local player leaves the cutscene. The voice stops, a help box clears tb_TimerPaused unless gm_ClientModeFlags & 4, the popup closes, d2_UiActionModalActive is cleared. | `result = 1` | `cut_FindCutsceneById` `cut_RemoveParticipant` `cm_RequestRemoveCutsceneParticipant` `sb_StopVoice` `io_ClearInputState` `d2_CloseActionPopup` `he_FreeAction` | `0x0055fb7a` |
| 17 | Answer check (state 1) | automatic |  | 1 Wait for answer | Any other button value: only d2_UiActionModalActive is cleared. |  |  | `0x0055fb82` |
| 18 | Answer check (state -1) | automatic | `!prompt_active && !modal` | -1 / -2 End requested | The popup does not have the input focus. The record stays marked as ended and is cleaned up on the next call. |  |  | `0x0055fa2f` |
| 19 | Answer check (state -1) | automatic | `button == -1 && !modal` | -1 / -2 End requested | No button pressed. The record stays marked as ended and is cleaned up on the next call. |  |  | `0x0055fa49` |
| 20 | Answer check (state -1) | automatic | `button == 2 && f_qj && !bld_found` | -1 / -2 End requested | Quickjump building not found: return without closing. A cutscene box has already set cutscene field +4 to 1, and d2_UiActionModalActive stays set. |  |  | `0x0055fbec` |
| 21 | Answer check (state -1) | automatic | `button == 2` | Freed | Button 2. A cutscene box sets cutscene field +4 to 1 (skipped for a quickjump box with a building id when cutscene bit 0x10 is set). A quickjump box enters the building +0xb0 at object +0xb4. Stops the voice, a help box clears tb_TimerPaused unless gm_ClientModeFlags & 4, closes and frees. d2_UiActionModalActive is not cleared on this path. | `result = 2` | `cut_FindCutsceneById` `gm_StartFilteredEntitySearch` `d2_EnterBuildingObjekt` `sb_StopVoice` `io_ClearInputState` `d2_CloseActionPopup` `he_FreeAction` | `0x0055fc9d` |
| 22 | Answer check (state -1) | automatic | `button == 1 \|\| modal \|\| (button != -1 && modal_any)` | Freed | Button 1, a modal UI action on this popup, or any other button value while a modal UI action is active on any popup. A cutscene box whose cutscene still exists is handled as when the cutscene starts: with cutscene flag 0x80 it sets cutscene field +4 to 1 (same quickjump exception), otherwise the local player leaves the cutscene. The voice stops, a help box clears tb_TimerPaused unless gm_ClientModeFlags & 4, the popup closes, d2_UiActionModalActive is cleared. | `result = 1` | `cut_FindCutsceneById` `cut_RemoveParticipant` `cm_RequestRemoveCutsceneParticipant` `sb_StopVoice` `io_ClearInputState` `d2_CloseActionPopup` `he_FreeAction` | `0x0055fb7a` |
| 23 | Answer check (state -1) | automatic |  | -1 / -2 End requested | Any other button value: only d2_UiActionModalActive is cleared. |  |  | `0x0055fb82` |
| 24 | -1 / -2 End requested | step | `!local` | -1 / -2 End requested | Not the local player's message or the world view is not active: the cleanup waits. |  |  | `0x0055f5db` |
| 25 | -1 / -2 End requested | step |  | Freed | Stops the queued voice (bit 0x10 and +0xec nonzero), clears tb_TimerPaused for a help box, closes the popup and frees. |  | `sb_StopVoice` `d2_CloseActionPopup` `he_FreeAction` | `0x0055fc9e` |
| 26 | any state | cancel |  | -1 / -2 End requested | Another part of the game cancels the action (the record owner no longer exists, the building is gone or the player aborted). The handler sees -1 or -2 on its next call. |  |  | `0x0055f5ff` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | start handler | The start handler runs once when the record is created. |
| `step` | handler call | One call of the run handler, made when the due time at +0x52 is reached. |
| `cancel` | cancel (-1 / -2) | action_state is set to -1 or -2 from outside (cm_ExSetHE or a cancel request). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `house_is_player` | input | bool | 1 |  | Start handler: gm_SlotTableKindView[house].kind == 6. |
| `local` | input | bool | 1 |  | gm_LocalPlayerSlot equals the record's house and gm_InWorldHud is nonzero. |
| `popup_ok` | input | bool | 1 |  | d2_CreateActionPopupSlot filled the slot pointer at +0x74. |
| `f_qj` | input | bool | 0 |  | +0xf0 bit 2: quickjump box with a building id in +0xb0. |
| `f_cut` | input | bool | 0 |  | +0xf0 bit 4: cutscene invitation, cutscene id in +0xb8. |
| `cut_found` | input | bool | 1 |  | cut_FindCutsceneById finds the cutscene. |
| `cut_due` | input | bool | 0 |  | Game time is past the cutscene time at +0x18 of the cutscene record. |
| `cut_flag80` | input | bool | 0 |  | Cutscene flag byte +0x26 has bit 0x80. |
| `timeout` | input | bool | 0 |  | gm_CompareGameTime(now, +0x52) > 0. |
| `prompt_active` | input | bool | 1 |  | he_ActivePromptActorId equals the popup's form id. |
| `modal` | input | bool | 0 |  | d2_UiActionModalActive is set and tp_d2_ActiveHudSlot is this popup. |
| `modal_any` | input | bool | 0 |  | d2_UiActionModalActive is set, whichever popup holds tp_d2_ActiveHudSlot. Tested alone for a button value other than -1, 1 and 2 (0x0055fa67). |
| `button` | input | int | -1 | 1 = close, 2 = confirm or jump, -1 = none | d2_DialogButtonAction. |
| `bld_found` | input | bool | 1 |  | gm_StartFilteredEntitySearch finds the quickjump building. |
| `result` | output | int | 0 | 0 = open or cancelled, 1 = closed, 2 = confirmed, 3 = timed out | How the box ended. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunEventMessagebox` | native disassembly | NEAR_MATCHING | GOLDTL `0x0055f5c0` | [`he_event_messagebox.c`](../../../../src/Develop/DieGildeAddOn/game/he_event_messagebox.c) |
| `he_StartEventMessagebox` | C source | RELOC | GOLDTL `0x0055f590` | [`he_event_messagebox.c`](../../../../src/Develop/DieGildeAddOn/game/he_event_messagebox.c) |

## Findings

Native code differs from the recovered C source here.

- he_event_messagebox.c:298-304 (button 2 path) stops the voice when +0xec != 0x10 and writes 0x10 to +0xec and to tb_TimerPaused; native 0x0055fc09-0x0055fc42 stops it when +0xec != 0 and writes 0 to both, as the other exit paths do.

## Notes

- he_RunEventMessagebox is SIZE_MISMATCH in GOLDTL and GOLDDETL. The transitions were read from the GOLDTL disassembly at 0x0055f5c0 (jump table at 0x0055fcb8, index action_state + 2: -2 and -1 share 0x0055fc62, 0 is 0x0055f606, 1 is 0x0055f915). The C body in he_event_messagebox.c shows the same control flow.
- The answer check returns at once when the slot pointer +0x74 is 0 (0x0055fa0e). That case is not modelled because state 1 is only entered with a slot.
- Two modal tests exist in the native code and in he_event_messagebox.c:208-238, which agree: for no button (-1) the box closes only when d2_UiActionModalActive is set and tp_d2_ActiveHudSlot is this popup (0x0055fa47-0x0055fa51, input modal); for a button value other than -1, 1 and 2 only the flag is tested (0x0055fa67, input modal_any), so a modal action on another popup also closes this box.
- In the button 2 path of a cutscene box the native code dereferences the cutscene record without a null test (0x0055fbc8).
- he_StartEventMessagebox is RELOC and taken from the C source. Registered in he_RegisterActionHandlers.c:145.
