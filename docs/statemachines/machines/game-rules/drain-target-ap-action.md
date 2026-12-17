# Interrogate someone privilege (drain target points)

Generated from [`data/game-rules/drain-target-ap-action.json`](../../data/game-rules/drain-target-ap-action.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Crimes, privileges and laws](map-game-rules-law.md) / [Privileg handler dispatch](privilege-dispatch.md) / [Privileg request protocol](privilege-request.md)

An office privilege that costs the actor 2 points and takes 3 points from a chosen person. Mask 0x8000 of flags +0x1c8 marks it as used and blocks a second use.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/drain-target-ap-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 6 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Interrogate someone privilege (drain target points)](../../svg/game-rules/drain-target-ap-action.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "NPC or player" as s1
    state "Target picker open" as s2
    state "Modal dialog open" as s3
    state "Dialog closing" as s4
    state "Returned" as s5
    [*] --> s0
    s0 --> s1: start
    s1 --> s5: [!is_local && ap ＜ 2]
    s1 --> s5: [!is_local && used]
    s1 --> s5: [!is_local && !target_found]
    s1 --> s5: [!is_local]
    s1 --> s5: [used]
    s1 --> s2
    s2 --> s5: picker-cancelled
    s2 --> s3: picked
    s3 --> s4: ok [blocker_ok]
    s3 --> s3: ok [!blocker_ok]
    s3 --> s4: cancel
    s3 --> s4: right-click
    s4 --> s5
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The action has not been started. |  |
| NPC or player |  | choice | AI persons act at once from the request data. The human player is asked through the interface. |  |
| Target picker open |  | normal | The player chooses the person who will lose action points. |  |
| Modal dialog open |  | normal | The player sees the confirmation form. main_RunFrameLoop runs until d2_DialogCloseRequested is set. |  |
| Dialog closing |  | choice | The player closed the form. The result is passed on. |  |
| Returned |  | final | The action function has returned to the privilege handler. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | start |  | NPC or player | An office holder starts the privilege that takes action points from another person. Its texts (0x1dd6 to 0x1dda, key _PA_UNIQUE_VERHOER in the game's text data) name it Verhoer, 'Interrogate someone'. | `result = 2` |  | `gm_HandleDrainTargetAP.c:42` |
| 1 | NPC or player | automatic | `!is_local && ap < 2` | Returned | The AI person has fewer than the 2 action points needed. Code 0x20 is a failure bit: AI callers treat any result with a bit of 0x60 set as not carried out (ai_DispatchPrivilege.c:69, ai_ExecuteAmtAction.c:86). | `ret = 0x20` |  | `gm_HandleDrainTargetAP.c:55` |
| 2 | NPC or player | automatic | `!is_local && used` | Returned | The AI person already used this privilege. The same failure code 0x20 as for missing points is returned. | `ret = 0x20` |  | `gm_HandleDrainTargetAP.c:58` |
| 3 | NPC or player | automatic | `!is_local && !target_found` | Returned | The chosen victim no longer exists. Code 0x60 sets both failure bits, so the AI caller treats the request as not carried out. | `ret = 0x60` | `gm_LookupEntityRecordById` | `gm_HandleDrainTargetAP.c:62` |
| 4 | NPC or player | automatic | `!is_local` | Returned | The AI person spends 2 points, the victim loses 3 and the privilege is marked used. A victim who is a player character (kind 6 or 7) also gets message 0x1dda. Code 0x10 tells the AI caller the action was carried out. | `ap -= 2`<br>`used = 1`<br>`ret = 0x10` | `gm_LookupEntityRecordById` `cm_RequestModifyHealth` `cm_RequestChangeBits` `io_FormatTextBuffer` `he_PostEntityMessage` | `gm_HandleDrainTargetAP.c:65` |
| 5 | NPC or player | automatic | `used` | Returned | The player already used this privilege. A message box (text 0x1ce0, 'You have already used this privilege here...') says so. | `ret = 0x81` | `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `gm_HandleDrainTargetAP.c:76` |
| 6 | NPC or player | automatic |  | Target picker open | The player is shown the list of persons to choose a victim. |  | `io_FormatTextBuffer` `d2_OpenTargetPicker` | `gm_HandleDrainTargetAP.c:85` |
| 7 | Target picker open | picker-cancelled |  | Returned | The player left the picker. Nothing is spent. | `ret = 2` |  | `gm_HandleDrainTargetAP.c:86` |
| 8 | Target picker open | picked |  | Modal dialog open | A victim is chosen. The player sees a confirmation form. |  | `d2_LoadForm` `io_AppendText` `d2_GetWindowListItem` | `gm_HandleDrainTargetAP.c:89` |
| 9 | Modal dialog open | ok | `blocker_ok` | Dialog closing | The player confirms: 2 points are spent, the victim loses 3 and the privilege is marked used. The game waits for the flag change command, shows result box 0x1dd9 and, when the victim is a player character (kind 6 or 7), posts message 0x1dda to the victim. | `ap -= 2`<br>`used = 1`<br>`result = 0x81` | `d2_CheckActionBlocker` `cm_RequestModifyHealth` `cm_RequestChangeBits` `cm_GetCommandStatus` `cm_StepCommandQueue` `io_FormatTextBuffer` `d2_ShowModalMessageBox` `he_PostEntityMessage` | `gm_HandleDrainTargetAP.c:99` |
| 10 | Modal dialog open | ok | `!blocker_ok` | Modal dialog open | The player confirms with fewer than 2 action points: message 0x74 says so, nothing is spent and the form stays open. |  | `d2_CheckActionBlocker` `d2_ShowModalMessageBox` | `gm_HandleDrainTargetAP.c:100` |
| 11 | Modal dialog open | cancel |  | Dialog closing | The player backs out with the cancel button. Nothing is spent. |  |  | `gm_HandleDrainTargetAP.c:125` |
| 12 | Modal dialog open | right-click |  | Dialog closing | A right click closes the dialog like cancel. Nothing is spent. |  |  | `gm_HandleDrainTargetAP.c:129` |
| 13 | Dialog closing | automatic |  | Returned | The form is removed and the privilege handler learns whether the action was carried out. | `ret = result` | `d2_DestroyForm` | `gm_HandleDrainTargetAP.c:133` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | gm_HandleDrainTargetAP(entity, request) | The privilege handler runs the action. |
| `picked` | target picked | d2_OpenTargetPicker returns nonzero: the player chose a person. |
| `picker-cancelled` | picker cancelled | The player left the target picker without a choice. |
| `ok` | OK button | The player confirms the dialog. |
| `cancel` | Cancel button | The player presses cancel. |
| `right-click` | right mouse button released | The game treats a right click as closing the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_local` | input | bool | 1 |  | Entity kind byte +2 equals 6 (local player). |
| `ap` | input | int | 9 | 0..20 | Entity field +0x194, the action points the action spends. cm_RequestModifyHealth takes them off. |
| `blocker_ok` | input | bool | 1 |  | d2_CheckActionBlocker(entity, 2) is nonzero: the player has at least 2 action points (entity +0x194). Otherwise it shows text 0x74 in a message box. |
| `result` | internal | int | 0 |  | Local result variable. |
| `ret` | output | int | 0 |  | Return value. |
| `used` | internal | bool | 0 |  | Mask 0x8000 of entity flags +0x1c8: this privilege was already used. |
| `target_found` | input | bool | 1 |  | NPC: request +0x214 resolves to an entity, the person who loses points. |
| `victim_player` | input | bool | 1 |  | The victim's kind byte +2 is 6 or 7 (a player character). Only then is message 0x1dda posted to the victim. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleDrainTargetAP` | C source | RELOC | GOLDTL `0x005d7e80` | [`gm_HandleDrainTargetAP.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleDrainTargetAP.c) |

## Notes

- Return code 0x81 goes to the privilege panel d2_ShowPrivilegien: bit 0x80 tells it the privilege state changed, so it rebuilds its list, and it keeps only bits 0xa of the code as the entry's state (d2_ShowPrivilegien.c:257-261), here 0. In the list, 2 marks a usable entry and 9 a greyed one (d2_ShowPrivilegien.c:216-232). Result 2 (cancel) leaves the panel unchanged.
- Texts used (game's text data): 0x1dd7 asks whom to interrogate, 0x1dd8 is the confirmation dialog with the cost, 0x1dd9 tells the actor the target lost the points, 0x1dda tells the target 'You are being interrogated!' and that it cost him points.
