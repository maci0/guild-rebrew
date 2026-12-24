# Invitation (Fest guest invitation) event

Generated from [`data/actions/action-invitation.json`](../../data/actions/action-invitation.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Runs event kind 54, the invitation one house receives to another house's Fest (feast). State 0 opens the invitation popup for a player guest, state 1 waits up to the deadline at +0x52 for the accept or decline button, state 2 lets ai_CheckFavorRankAcceptance answer. A non-player guest is forced into state 2 on every call. Accepting notifies the host; declining also removes the guest from the guest list. Kind 0x36 is HE_FEST_MSG (feast message) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-invitation)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 7 | 24 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Invitation (Fest guest invitation) event](../../svg/actions/action-invitation.svg)

```mermaid
stateDiagram-v2
    state "0 Show invitation" as s0
    state "1 Waiting for answer" as s1
    state "2 Automatic answer" as s2
    state "2 Automatic answer (same call)" as s3
    state "-1 / -2 Cancelled" as s4
    state "Invitation faults" as s5
    state "Freed" as s6
    [*] --> s0
    s4 --> s6: tick
    s0 --> s6: tick [variant ＞ 1]
    s1 --> s6: tick [variant ＞ 1]
    s2 --> s6: tick [variant ＞ 1]
    s0 --> s6: tick [!host_valid]
    s1 --> s6: tick [!host_valid]
    s2 --> s6: tick [!host_valid]
    s0 --> s3: tick [!guest_is_player]
    s1 --> s3: tick [!guest_is_player]
    s0 --> s6: tick [!popup_created]
    s0 --> s5: tick [variant == 1 && popup_created]
    s0 --> s1: tick [variant == 0 && popup_created]
    s1 --> s2: tick [expired]
    s1 --> s1: tick [!prompt_active || button == -1]
    s1 --> s6: tick [button == 2]
    s1 --> s6: tick [button == 1]
    s1 --> s6: tick [button != 1 && button != 2]
    s2 --> s6: tick [ai_accepts]
    s2 --> s6: tick [!ai_accepts]
    s3 --> s6: [ai_accepts]
    s3 --> s6: [!ai_accepts]
    s0 --> s4: cancel
    s1 --> s4: cancel
    s2 --> s4: cancel
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Show invitation | `0` | initial | A house has been invited to a Fest (feast) and has not seen the invitation yet. he_InitInvitation set +0x52 to two hours from now, gm_AddTime(t, 2, 0, 0), and action_state to 0. |  |
| 1 Waiting for answer | `1` | normal | The invited player sees the invitation popup and can accept or decline until the deadline. |  |
| 2 Automatic answer | `2` | normal | The guest did not answer in time or is not a player, so the game decides from the favor between the two houses. |  |
| 2 Automatic answer (same call) | `2` | choice | The game answers at once for a guest who is not a human player. action_state = 2 was written at 0x0054bdad and is handled in the same call. |  |
| -1 / -2 Cancelled | `-1` | normal | The invitation was withdrawn. The value -1 or -2 is set from outside this function; the next call closes an open popup and frees the record. |  |
| Invitation faults |  | final | A player guest's party invitation reads address 0x27 while building the popup text, stopping the game when that address is unmapped. |  |
| Freed |  | final | The invitation was answered or dropped. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | -1 / -2 Cancelled | tick |  | Freed | Close the popup if +0x74 is set, free. |  | `d2_CloseActionPopup` `he_FreeAction` | `0x0054bd25` |
| 1 | 0 Show invitation | tick | `variant > 1` | Freed | The record has an unknown invitation variant and is freed. When this can happen is not clear from the code. |  | `he_FreeAction` | `0x0054bd4c` |
| 2 | 1 Waiting for answer | tick | `variant > 1` | Freed | The record has an unknown invitation variant and is freed. When this can happen is not clear from the code. |  | `he_FreeAction` | `0x0054bd4c` |
| 3 | 2 Automatic answer | tick | `variant > 1` | Freed | The record has an unknown invitation variant and is freed. When this can happen is not clear from the code. |  | `he_FreeAction` | `0x0054bd4c` |
| 4 | 0 Show invitation | tick | `!host_valid` | Freed | The host or its guest list is gone, so the invitation is dropped. |  | `gm_ResolveEntityById` `gm_QueryEntities` `he_StartHandlungSearch` `d2_CloseActionPopup` `he_FreeAction` | `0x0054bd25` |
| 5 | 1 Waiting for answer | tick | `!host_valid` | Freed | The host or its guest list is gone, so the popup is closed and the invitation is dropped. |  | `d2_CloseActionPopup` `he_FreeAction` | `0x0054bd25` |
| 6 | 2 Automatic answer | tick | `!host_valid` | Freed | The host or its guest list is gone, so the invitation is dropped. |  | `d2_CloseActionPopup` `he_FreeAction` | `0x0054bd25` |
| 7 | 0 Show invitation | tick | `!guest_is_player` | 2 Automatic answer (same call) | The guest is not a human player, so no popup is shown and the game answers for the guest. action_state = 2. |  |  | `0x0054bdad` |
| 8 | 1 Waiting for answer | tick | `!guest_is_player` | 2 Automatic answer (same call) | The guest is not a player house, so the answer is decided automatically in this call. |  |  | `0x0054bdad` |
| 9 | 0 Show invitation | tick | `!popup_created` | Freed | The popup could not be created, so the invitation is dropped without an answer. |  | `d2_CreateActionPopupSlot` `he_FreeAction` | `0x0054c147` |
| 10 | 0 Show invitation | tick | `variant == 1 && popup_created` | Invitation faults | The party invitation tries to read a building that was never resolved for this variant. The popup text cannot be built when address 0x27 is unmapped. |  | `d2_CreateActionPopupSlot` `d2_SetForm` | `0x0054c1ad` |
| 11 | 0 Show invitation | tick | `variant == 0 && popup_created` | 1 Waiting for answer | Popup with template "Berufe\Messagebox_Meisterpruefung", message class 0x5ec, text 0x1770 (variant 0). +0x44 = now, +0x52 = now + 24 hours, sound _NACHRICHTEN_HS_28, action_state++. |  | `d2_CreateActionPopupSlot` `d2_SetForm` `io_AppendText` `gm_AddTime` `d3snd_PlaySoundEffect` | `0x0054c232` |
| 12 | 1 Waiting for answer | tick | `expired` | 2 Automatic answer | Deadline passed: close the popup, action_state++. |  | `gm_CompareGameTime` `d2_CloseActionPopup` | `0x0054bf8c` |
| 13 | 1 Waiting for answer | tick | `!prompt_active \|\| button == -1` | 1 Waiting for answer | Popup not active or no button pressed yet. |  |  | `0x0054bfa6` |
| 14 | 1 Waiting for answer | tick | `button == 2` | Freed | Accept: when the guest is on the list the host gets text 0x1785 (message 0x5ec). Close the popup, free. | `answer = on_list` | `io_FormatTextBuffer` `he_PostEntityMessage` `d2_CloseActionPopup` `he_FreeAction` | `0x0054c112` |
| 15 | 1 Waiting for answer | tick | `button == 1` | Freed | Decline: when on the list, write -1 into the entry (attribute change at +0x1c + 4 * index for variant 0; direct write at +0xac + 4 * index of the host action plus cm_SendSetHE(0, action) for variant 1) and send text 0x1786 to the host. Close the popup, free. | `answer = on_list ? 2 : 0`<br>`removed = on_list` | `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `cm_SendSetHE` `io_FormatTextBuffer` `he_PostEntityMessage` `d2_CloseActionPopup` `he_FreeAction` | `0x0054c112` |
| 16 | 1 Waiting for answer | tick | `button != 1 && button != 2` | Freed | Any other button value closes the popup and frees without an answer. |  | `d2_CloseActionPopup` `he_FreeAction` | `0x0054c112` |
| 17 | 2 Automatic answer | tick | `ai_accepts` | Freed | Accept: text 0x1785 to the host when the guest is on the list. Free. | `answer = on_list` | `ai_CheckFavorRankAcceptance` `io_FormatTextBuffer` `he_PostEntityMessage` `he_FreeAction` | `0x0054bf57` |
| 18 | 2 Automatic answer | tick | `!ai_accepts` | Freed | Decline: remove the guest from the list as in state 1 and send text 0x1786. Not on the list: free without message (0x0054be8d, 0x0054bee5). | `answer = on_list ? 2 : 0`<br>`removed = on_list` | `ai_CheckFavorRankAcceptance` `cm_RequestChangeAttribute` `cm_SendSetHE` `io_FormatTextBuffer` `he_PostEntityMessage` `he_FreeAction` | `0x0054bf57` |
| 19 | 2 Automatic answer (same call) | automatic | `ai_accepts` | Freed | The computer guest accepts; the host is told when the guest is on the list. | `answer = on_list` | `ai_CheckFavorRankAcceptance` `he_PostEntityMessage` `he_FreeAction` | `0x0054bf57` |
| 20 | 2 Automatic answer (same call) | automatic | `!ai_accepts` | Freed | The computer guest declines; it is removed from the guest list and the host is told. | `answer = on_list ? 2 : 0`<br>`removed = on_list` | `ai_CheckFavorRankAcceptance` `cm_RequestChangeAttribute` `cm_SendSetHE` `he_PostEntityMessage` `he_FreeAction` | `0x0054bf57` |
| 21 | 0 Show invitation | cancel |  | -1 / -2 Cancelled | The invitation is withdrawn before it is shown. Code outside this function writes -1 or -2; the scheduler writes -2 when the acting house is gone or dead. |  |  | `0x0054bca8` |
| 22 | 1 Waiting for answer | cancel |  | -1 / -2 Cancelled | The invitation is withdrawn while the player is still deciding. Code outside this function writes -1 or -2; the scheduler writes -2 when the acting house is gone or dead. |  |  | `0x0054bca8` |
| 23 | 2 Automatic answer | cancel |  | -1 / -2 Cancelled | The invitation is withdrawn before the game has answered for the guest. Code outside this function writes -1 or -2; the scheduler writes -2 when the acting house is gone or dead. |  |  | `0x0054bca8` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunInvitation(action) | One call from the action scheduler. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled or aborted. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `variant` | input | int | 0 | 0..2 | +0xbc: 0 = guest list on the host building (+0x10, object type 0x17), 1 = guest list in the host's kind 0x37 action (serial +0xc0). Other values free the record. |
| `host_valid` | input | bool | 1 |  | The host building, guest list object and host slot (variant 0) or the host action (variant 1) were found. |
| `guest_is_player` | input | bool | 1 |  | The guest house slot kind is 6 or 7. |
| `popup_created` | input | bool | 1 |  | d2_CreateActionPopupSlot left a popup slot at +0x74. |
| `expired` | input | bool | 0 |  | gm_CompareGameTime(gm_GameTime, +0x52) > 0. |
| `prompt_active` | input | bool | 1 |  | The popup's actor id equals he_ActivePromptActorId. |
| `button` | input | int | -1 | 1 = decline, 2 = accept, -1 = none | d2_DialogButtonAction. |
| `ai_accepts` | input | bool | 1 |  | ai_CheckFavorRankAcceptance(host, guest) == 1. |
| `on_list` | input | bool | 1 |  | The guest entity id is one of the four guest list entries. |
| `answer` | output | int | 0 | 0 = none, 1 = accepted (text 0x1785), 2 = declined (text 0x1786) | The guest's reply to the Fest (feast) invitation as reported to the host. It stays 0 when the guest is no longer on the guest list. |
| `removed` | output | bool | 0 |  | The guest list entry was set to -1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunInvitation` | native disassembly | RELOC | GOLDTL `0x0054bc90` | [`he_RunInvitation.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunInvitation.c) |
| `he_InitInvitation` | C source | RELOC | GOLDTL `0x0054bc40` | [`he_InitInvitation.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitInvitation.c) |

## Notes

- he_RunInvitation was SIZE_MISMATCH at the time in GOLDTL and GOLDDETL; transitions were read from the GOLDTL disassembly at 0x0054bc90 (state test chain at 0x0054bdb4). The C body in he_RunInvitation.c shows the same control flow.
- The state 2 paths that free the record do not close a popup; after a deadline expiry the popup was already closed at 0x0054bf80.
- In state 0 with variant 1 the first argument of text 0x1771 is read from host building +0x27 (0x0054c1a9), but the host building pointer is only set for variant 0 and is still 0, so a player guest of a variant 1 invitation makes the game read address 0x27. he_RunInvitation.c:119 does the same. he_StartFest sends variant 1 to each found guest, including player slots 6 and 7 (he_StartFest.c:37-56); the request payload is copied to the new action (he_CreateEventFromRequest.c:109).
- The host of variant 1 is found with he_StartHandlungSearch(2, 1, +0xc0, 0, 0x37); kind 0x37 is the Fest action, modeled outside this file set.
- d2_ShowFestInvitation (GOLDTL 0x005c18e0) is the player's feast planning dialog and creates the variant 0 invitations; it does not read them. On commit it sends a kind 0x37 Fest request (0x005c2001), then for each chosen guest writes the guest entity id into guest list entry +0x1c + 4 * i of the venue object and sends a kind 0x36 request (0x005c208c-0x005c2103, matching d2_ShowFestInvitation.c:294-294): +8 = guest, +0xc = venue building, +0x58 = next day at 20:00 (gm_AddTime 24 hours, hour word 0x14), +0x68 = 0 (variant +0xbc = 0), flags byte +0x36 = 9 for a guest house of slot kind 6 or 7, else 1. Unused list entries are set to -1.
- he_RunInvitation: GOLD 0x00543d10, GOLDDE 0x00543ac0, GOLDTL 0x0054bc90 and GOLDDETL 0x00532130. he_InitInvitation has rows in GOLDTL 0x0054bc40 and GOLDDETL 0x005320e0 only.
