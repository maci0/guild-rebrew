# Erpressung (blackmail) dialog

Generated from [`data/ui/ui-d2-erpressung-dialog.json`](../../data/ui/ui-d2-erpressung-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Orders and intrigue dialogs](map-ui-intrigue.md)

Blackmail action. A computer character rolls against the evidence it holds and either sends the blackmail or loses favour. A player gets a list of persons with known crimes and picks a victim.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-erpressung-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 7 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![Erpressung (blackmail) dialog](../../svg/ui/ui-d2-erpressung-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not called" as s0
    state "Player or computer?" as s1
    state "Computer attempt" as s2
    state "Victim list shown" as s3
    state "Returned 0x60" as s4
    state "Returned 0x10" as s5
    state "Returned 0x20 or 0x92" as s6
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: [!is_player]
    s1 --> s3
    s2 --> s4: [!target_ok]
    s2 --> s5: [ai_roll_ok]
    s2 --> s5
    s3 --> s3: click-person [!can_act]
    s3 --> s3: click-person [victim_immune]
    s3 --> s3: click-person [evidence ＜ 3]
    s3 --> s6: click-person [deal_closed]
    s3 --> s3: click-person
    s3 --> s6: right-click
    s4 --> [*]
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not called |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Player or computer? |  | choice | Players get the list, computer characters act directly. |  |
| Computer attempt |  | choice | The computer character's evidence is weighed against a random number. |  |
| Victim list shown |  | normal | One person card per known offender with crime count and evidence count, or text 0x1d50 when nobody qualifies. |  |
| Returned 0x60 |  | final | The requested victim does not exist. |  |
| Returned 0x10 |  | final | The computer character either blackmailed its victim or lost favour with it. |  |
| Returned 0x20 or 0x92 |  | final | The list was closed. 0x92 tells the caller that a blackmail was attempted. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not called | open |  | Player or computer? | A character starts a blackmail. | `ret = 0x20` |  | `d2_RunErpressungDialog.c:107` |
| 1 | Player or computer? | automatic | `!is_player` | Computer attempt | The character is computer controlled. |  | `gm_LookupEntityRecordById` | `d2_RunErpressungDialog.c:108` |
| 2 | Player or computer? | automatic |  | Victim list shown | The player sees who can be blackmailed. |  | `d2_LoadForm` `gm_CollectEntityCrimesByGroup` `d2_BuildPersonStatusDesc` `d2_DrawPersonCard` | `d2_RunErpressungDialog.c:139` |
| 3 | Computer attempt | automatic | `!target_ok` | Returned 0x60 | The person to be blackmailed does not exist, so the computer character's attempt ends at once. | `ret = 0x60` |  | `d2_RunErpressungDialog.c:110` |
| 4 | Computer attempt | automatic | `ai_roll_ok` | Returned 0x10 | Enough evidence: action 0x45, HE_ERPRESSUNG (blackmail), is requested with the current game time. The dialog also computes now + 96 hours with gm_AddTime but never uses it; the 96-hour wait comes from the action's start handler he_StartDuellChallenge (he_StartDuellChallenge.c:66). | `ret = 0x10` | `gs_CollectEvidenceForTarget` `gm_RandomMod` `gm_AddTime` `cm_SendCopyEntityData` | `d2_RunErpressungDialog.c:131` |
| 5 | Computer attempt | automatic |  | Returned 0x10 | Too little evidence: the attempt only costs 0x1a favour with the victim. | `ret = 0x10` | `cm_RequestCopyEntityData` | `d2_RunErpressungDialog.c:135` |
| 6 | Victim list shown | click-person | `!can_act` | Victim list shown | The player lacks the 2 action points; nothing happens. |  |  | `d2_RunErpressungDialog.c:186` |
| 7 | Victim list shown | click-person | `victim_immune` | Victim list shown | This person cannot be blackmailed right now; text 0x1d52. |  | `d2_ShowModalMessageBox` | `d2_RunErpressungDialog.c:188` |
| 8 | Victim list shown | click-person | `evidence < 3` | Victim list shown | Fewer than three pieces of evidence are not enough; a message says so. |  | `d2_ShowModalMessageBox` | `d2_RunErpressungDialog.c:192` |
| 9 | Victim list shown | click-person | `deal_closed` | Returned 0x20 or 0x92 | The blackmail is carried out and the list closes. | `ret = 0x92` | `gm_HandleErpressung` | `d2_RunErpressungDialog.c:196` |
| 10 | Victim list shown | click-person |  | Victim list shown | The attempt was made but the handler asks to keep the list open. | `ret = 0x92` | `gm_HandleErpressung` | `d2_RunErpressungDialog.c:199` |
| 11 | Victim list shown | right-click |  | Returned 0x20 or 0x92 | The player right clicks, which dismisses the dialog. |  |  | `d2_RunErpressungDialog.c:206` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunErpressungDialog(entity, request) | The game calls this function. |
| `click-person` | Click a person card | The player clicks this control of the dialog. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_player` | input | bool | 1 |  | Entity type byte +2 is 6 or 7. |
| `target_ok` | input | bool | 1 |  | Non player path: the requested target resolves. |
| `ai_roll_ok` | input | bool | 1 |  | Non player path: gs_CollectEvidenceForTarget count >= gm_RandomMod(8). |
| `can_act` | input | bool | 1 |  | d2_CheckActionBlocker(p, 2) is nonzero. |
| `victim_immune` | input | bool | 0 |  | Mask 0x200 of the victim's flags at +0x1c8: the person is already being blackmailed. |
| `evidence` | input | int | 3 | 0..20 | Evidence count of the clicked person. |
| `deal_closed` | input | bool | 1 |  | gm_HandleErpressung returned nonzero. |
| `ret` | output | int | 0 | 16 = 0x10 computer handled, 32 = 0x20 nothing done, 96 = 0x60 no target, 146 = 0x92 blackmail attempted | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunErpressungDialog` | C source | RELOC | GOLDTL `0x005d5930` | [`d2_RunErpressungDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunErpressungDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- Mask 0x200 at +0x1c8 marks a person who is already being blackmailed (set on the victim by he_StartDuellChallenge, the start handler registered for action 0x45 at he_RegisterEventHandlers.c:142). GOLD differs by 3 bytes in size and uses ERPRESSUNG_ macros for form and message. Loop flags 0x657c7.
