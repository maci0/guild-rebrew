# Verhoer (interrogation) action

Generated from [`data/game-rules/verhoer-action.json`](../../data/game-rules/verhoer-action.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Crimes, privileges and laws](map-game-rules-law.md) / [Privileg handler dispatch](privilege-dispatch.md)

gm_HandleVerhoer lets an office holder order a Verhoer (interrogation) of another office holder. It costs 8 action points (entity value +0x194), sends an office command that removes the target from his office seat, and marks the privilege as used for this round (mask 0x40000 of +0x1cc).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/verhoer-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 18 | `entity + 0x1cc & 0x40000` |

Reviewed: a second reader compared every transition with the code.

![Verhoer (interrogation) action](../../svg/game-rules/verhoer-action.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "AI or player?" as s1
    state "Target picker open" as s2
    state "Office lookup" as s3
    state "Confirm dialog open" as s4
    state "Returned" as s5
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: run
    s5 --> s1: run
    any_state --> s0: round-update
    s1 --> s5: [!is_player && used]
    s1 --> s5: [!is_player && x194 ＜ 8]
    s1 --> s5: [!is_player && !target_ok]
    s1 --> s5: [!is_player && !slot_found]
    s1 --> s5: [!is_player]
    s1 --> s5: [used]
    s1 --> s2
    s2 --> s5: pick-cancel
    s2 --> s3: pick-target
    s3 --> s5: [!slot_found]
    s3 --> s4
    s4 --> s5: click-ok [blocker_ok]
    s4 --> s4: click-ok [!blocker_ok]
    s4 --> s5: click-cancel
    s4 --> s5: right-click
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No interrogation is being ordered. |  |
| AI or player? |  | choice | AI persons are checked and act at once; the local player goes through target picker and confirmation. |  |
| Target picker open |  | normal | The player chooses a person to interrogate from the picker (persons only, gm_TargetPersonTypeMask). |  |
| Office lookup |  | choice | The office seat of the chosen person is looked up before the confirmation is shown. |  |
| Confirm dialog open |  | normal | A confirmation form names the target (text 0x1e0f) and waits for confirm or cancel while the game loop runs. |  |
| Returned |  | normal | The action ended; the return code tells the caller whether an interrogation was ordered. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | run |  | AI or player? | An office holder invokes the interrogation privilege. | `ret = 0` |  | `gm_HandleVerhoer.c:52` |
| 1 | Returned | run |  | AI or player? | The interrogation privilege is invoked again. | `ret = 0` |  | `gm_HandleVerhoer.c:52` |
| 2 | any state | round-update |  | Idle | A new round begins: the mask 0x3d31ffc7 on +0x1cc clears mask 0x40000, so the person may interrogate again. | `used = 0` |  | `gm_RunRoundUpdate.c:114` |
| 3 | AI or player? | automatic | `!is_player && used` | Returned | The AI person already interrogated someone this round; the request is refused. | `ret = 0x20`<br>returns `0x20` |  | `gm_HandleVerhoer.c:67` |
| 4 | AI or player? | automatic | `!is_player && x194 < 8` | Returned | The AI person has fewer than 8 points and cannot afford it. | `ret = 0x20`<br>returns `0x20` |  | `gm_HandleVerhoer.c:70` |
| 5 | AI or player? | automatic | `!is_player && !target_ok` | Returned | The AI target does not exist or holds no office; 0x60 reports a bad target. | `ret = 0x60`<br>returns `0x60` | `gm_LookupEntityRecordById` | `gm_HandleVerhoer.c:74` |
| 6 | AI or player? | automatic | `!is_player && !slot_found` | Returned | No office seat matches the target office class; 0x40 reports the failure. | `ret = 0x40`<br>returns `0x40` | `amt_FindOfficeSlotByType` | `gm_HandleVerhoer.c:80` |
| 7 | AI or player? | automatic | `!is_player` | Returned | The AI person orders the interrogation: the office command removes the target from his seat, 8 points are paid and the round flag is set. A target of kind 6 or 7 is told by message 0x1e10. | `slot_arg = hour > 0xd ? 0xff : 3`<br>`x194 -= 8`<br>`used = 1`<br>`ret = 0x10`<br>returns `0x10` | `amt_SendOfficeCommand` `gm_ModifyHealth` `cm_RequestChangeBits` `io_FormatTextBuffer` `he_PostEntityMessage` | `gm_HandleVerhoer.c:89` |
| 8 | AI or player? | automatic | `used` | Returned | The player already interrogated someone this round; a message box says so. | `ret = 0x81`<br>returns `0x81` | `d2_ShowModalMessageBox` | `gm_HandleVerhoer.c:95` |
| 9 | AI or player? | automatic |  | Target picker open | The player is asked to choose whom to interrogate. |  | `d2_OpenTargetPicker` | `gm_HandleVerhoer.c:100` |
| 10 | Target picker open | pick-cancel |  | Returned | No target was chosen; the privilege stays available. | `ret = 2`<br>returns `2` |  | `gm_HandleVerhoer.c:102` |
| 11 | Target picker open | pick-target |  | Office lookup | A person was chosen; the game looks up the office seat. |  |  | `gm_HandleVerhoer.c:104` |
| 12 | Office lookup | automatic | `!slot_found` | Returned | The chosen person holds no office that can be summoned. | `ret = 0x40`<br>returns `0x40` | `amt_FindOfficeSlotByType` | `gm_HandleVerhoer.c:105` |
| 13 | Office lookup | automatic |  | Confirm dialog open | The confirmation form opens with the name of the target. | `ret = 2` | `d2_LoadForm` `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` | `gm_HandleVerhoer.c:107` |
| 14 | Confirm dialog open | click-ok | `blocker_ok` | Returned | The player confirms and can afford it: the office command removes the target from his seat, 8 points are paid, the round flag is set and the game waits for the flag change before the dialog closes. A target of kind 6 or 7 gets message 0x1e10. | `slot_arg = hour > 0xd ? 0xff : 3`<br>`x194 -= 8`<br>`used = 1`<br>`ret = 0x91`<br>returns `0x91` | `d2_CheckActionBlocker` `amt_SendOfficeCommand` `gm_ModifyHealth` `cm_RequestChangeBits` `cm_GetCommandStatus` `cm_StepCommandQueue` `io_FormatTextBuffer` `he_PostEntityMessage` `d2_DestroyForm` | `gm_HandleVerhoer.c:125` |
| 15 | Confirm dialog open | click-ok | `!blocker_ok` | Confirm dialog open | The player confirms but has fewer than 8 points; message 0x74 says so and the dialog stays open. |  | `d2_CheckActionBlocker` `d2_ShowModalMessageBox` | `gm_HandleVerhoer.c:117` |
| 16 | Confirm dialog open | click-cancel |  | Returned | The player cancels; nothing is spent. | returns `2` | `d2_DestroyForm` | `gm_HandleVerhoer.c:131` |
| 17 | Confirm dialog open | right-click |  | Returned | A right click dismisses the confirmation without ordering anything. | returns `2` | `d2_DestroyForm` | `gm_HandleVerhoer.c:135` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | gm_HandleVerhoer(entity, request) | The interrogation privilege is activated. |
| `pick-target` | Target picker returns a person | The player chose whom to interrogate. |
| `pick-cancel` | Target picker returns null | The player closed the target picker without a choice. |
| `click-ok` | Confirm button | The player confirms the interrogation. |
| `click-cancel` | Cancel button | The player backs out of the confirmation. |
| `right-click` | Right mouse button released | The usual shortcut that closes a dialog. |
| `round-update` | gm_RunRoundUpdate() | The yearly round update clears the once per round flag. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_player` | input | bool | 1 |  | Entity state byte +2 equals 6: the local player acts. |
| `used` | internal | bool | 0 |  | Mask 0x40000 of entity +0x1cc: an interrogation was already ordered this round. |
| `x194` | internal | int | 8 | 0..64 | Action points of the character (+0x194). |
| `target_ok` | input | bool | 1 |  | AI: the chosen target exists and holds an office (class +0x166 nonzero). |
| `slot_found` | input | bool | 1 |  | amt_FindOfficeSlotByType found the office seat of the target. |
| `hour` | input | int | 10 | 0..23 | gm_GameTimeHour, the hour of the game day. |
| `blocker_ok` | input | bool | 1 |  | d2_CheckActionBlocker(entity, 8) is nonzero: the player has at least 8 action points. Otherwise it shows text 0x74 in a message box. |
| `slot_arg` | output | int | 0 |  | Fourth argument of amt_SendOfficeCommand: 3 during the day, 0xff after hour 13. Its meaning is not established here. |
| `ret` | output | int | 0 | 2 = cancelled, 16 = 0x10 AI done, 32 = 0x20 refused, 64 = 0x40 office not found, 96 = 0x60 target missing, 129 = 0x81 already used, 145 = 0x91 player done | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleVerhoer` | C source | RELOC | GOLDTL `0x005dafd0` | [`gm_HandleVerhoer.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleVerhoer.c) |
| `gm_RunRoundUpdate` | C source | RELOC | GOLDTL `0x00543080` | [`gm_RunRoundUpdate.c`](../../../../src/Develop/DieGildeAddOn/game/gm_RunRoundUpdate.c) |

## Notes

- The caller is the wrapper gm_DispatchVerhoerAction (privilege table index 50), which is documented with privilege-dispatch.
- The player branch looks the office up from the picked person without testing that the person holds an office.
- The source names the cost call gm_ModifyHealth, but the command changes the action points at +0x194, the field the AI branch tests against 8 first.
- gm_HandleVerhoerPrivilege tests flag 0x40000 at +0x1c8, while this function sets 0x40000 at +0x1cc. Both offsets are as written in the source.
- The office command removes the target from his seat. gm_HandleVerhoer sends amt_SendOfficeCommand(seat, 0, 0, 3 or 0xff, 0xff) with no new holder and no setter. amt_ApplyOfficeAssignment (aemter.c:1370, GoldTL 0x004e8360 RELOC) then clears the seat's office from the holder's byte +0x166 or +0x169 (or bits 0x200, 0x400, 0x800 of +0x1cc for seats 0x23 to 0x25), sets the seat holder and setter to -1 and its state byte to 3 (before hour 14) or 0xff, with countdown 0 for state 3. The last argument 0xff makes the server skip amt_ValidateCommand (aemter.c:1043).
