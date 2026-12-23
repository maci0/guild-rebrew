# Beweise sichten (review evidence) dialog

Generated from [`data/ui/ui-d2-beweise-sichten-dialog.json`](../../data/ui/ui-d2-beweise-sichten-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Orders and intrigue dialogs](map-ui-intrigue.md)

Privilege handler that lists every person the actor holds evidence against as a card with counts. A click on a card opens the evidence details, from where a court trial can be started. Non player actors skip the UI and start the trial directly.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-beweise-sichten-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Beweise sichten (review evidence) dialog](../../svg/ui/ui-d2-beweise-sichten-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Player or AI" as s1
    state "AI path" as s2
    state "Card list open" as s3
    state "Evidence details" as s4
    state "Returned" as s5
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: [!is_player]
    s1 --> s3
    s2 --> s5: [!actor_ok]
    s2 --> s5: [!target_ok]
    s2 --> s5: [evidence_count == 0]
    s2 --> s5
    s3 --> s4: card-click
    s4 --> s3: details-closed
    s3 --> s3: right-click
    s3 --> s5: [close_requested]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Player or AI |  | choice | The same handler serves the human player and computer dynasties. Only the human player gets dialogs. |  |
| AI path |  | choice | A computer controlled character decides without UI whether it can take its target to court. |  |
| Card list open |  | normal | Form privillegien\Beweise_Sichten. Text per card: count (total) and 0x1748 or 0x1749. |  |
| Evidence details |  | normal | The evidence against the clicked person is listed in a second dialog. | [Beweise details and accuse dialog](ui-d2-beweise-details-trial-dialog.md) |
| Returned |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Player or AI | A character uses the privilege to review evidence it holds against others. |  |  | `d2_RunBeweiseSichtenDialog.c:199` |
| 1 | Player or AI | automatic | `!is_player` | AI path | The character is computer controlled, so no dialog is shown. |  |  | `d2_RunBeweiseSichtenDialog.c:200` |
| 2 | Player or AI | automatic |  | Card list open | The character is the human player. Every person the player holds evidence against is shown as a card with the number of proofs. With no such person text 0x1741 is shown instead. |  | `d2_LoadForm` `gm_CollectEntityCrimesByGroup` `gm_LookupEntityRecordById` `d2_BuildPersonStatusDesc` `io_FormatTextBuffer` `d2_DrawPersonCard` `d2_CreateRightAlignedText` `io_AppendText` | `d2_RunBeweiseSichtenDialog.c:214` |
| 3 | AI path | automatic | `!actor_ok` | Returned | The computer character is in state 0xd (probably dead or absent, not named in the code) and cannot accuse anyone. | `result = 0x60` |  | `d2_RunBeweiseSichtenDialog.c:201` |
| 4 | AI path | automatic | `!target_ok` | Returned | The requested target does not exist or is in state 0xd. There is no case. | `result = 0x60` | `gm_LookupEntityRecordById` | `d2_RunBeweiseSichtenDialog.c:204` |
| 5 | AI path | automatic | `evidence_count == 0` | Returned | The computer character holds no evidence against the target. There is no case. | `result = 0x60` | `gs_CollectEvidenceIndicesForTarget` | `d2_RunBeweiseSichtenDialog.c:208` |
| 6 | AI path | automatic |  | Returned | The computer character has evidence. The court trial against the target starts at once. | `result = trial_result` | `gs_StartCourtTrial` | `d2_RunBeweiseSichtenDialog.c:212` |
| 7 | Card list open | card-click |  | Evidence details | The player clicks a person's card. The list of evidence against that person opens. |  | `d2_RunBeweiseDetailsTrialDialog` | `d2_RunBeweiseSichtenDialog.c:267` |
| 8 | Evidence details | details-closed |  | Card list open | The details dialog closed. Its return value (0 when it was shown, whether or not a trial started, 0x60 without evidence) replaces the handler's result. | `result = trial_result` |  | `d2_RunBeweiseSichtenDialog.c:268` |
| 9 | Card list open | right-click |  | Card list open | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_RunBeweiseSichtenDialog.c:256` |
| 10 | Card list open | automatic | `close_requested` | Returned | The card list is removed from the screen and the handler returns its result. |  | `d2_DestroyForm` | `d2_RunBeweiseSichtenDialog.c:271` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunBeweiseSichtenDialog(e, request) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `card-click` | Person card pressed | Player input: person card pressed. |
| `details-closed` | Details dialog returns | The nested dialog ended and control is back in this loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_player` | input | bool | 1 |  | Entity type byte e+2 is 6 or 7, a human player's character. |
| `actor_ok` | input | bool | 1 |  | State byte e+0x166 of the acting character is not 0xd (the state that bars it from accusing, not named in the code). |
| `target_ok` | input | bool | 1 |  | The requested target record exists and its byte +0x166 is not 0xd. |
| `evidence_count` | input | int | 1 | 0.. | gs_CollectEvidenceIndicesForTarget result. |
| `trial_result` | input | int | 32 |  | Value returned by gs_StartCourtTrial on the AI path, or by d2_RunBeweiseDetailsTrialDialog on the player path. The details dialog returns 0 when it was shown or the slot is invalid and 0x60 without evidence; it drops the gs_StartCourtTrial result. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `result` | output | int | 32 |  | Return code: 0x20 by default, 0x60 when the AI path has no case, the gs_StartCourtTrial result on the AI path, and after a card click the details dialog result (0 or 0x60). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunBeweiseSichtenDialog` | C source | RELOC | GOLDTL `0x005da250` | [`d2_RunBeweiseSichtenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunBeweiseSichtenDialog.c) |
| `d2_RunBeweiseSichtenAltDialog` | C source | RELOC | GOLDTL `0x005da820` | [`d2_RunBeweiseSichtenAltDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunBeweiseSichtenAltDialog.c) |

## Sub-machines

- [Beweise details and accuse dialog](ui-d2-beweise-details-trial-dialog.md): Lists the evidence against one person, one line per crime with severity icons, and offers a button that starts the court trial. The button is missing when the person is immune through privilege 0x16 and disabled when no record is flagged usable.

## Notes

- d2_RunBeweiseSichtenAltDialog (0x005da820, d2_RunBeweiseSichtenAltDialog.c:197-271) is the same flow. Its AI path starts the trial with last argument 1 instead of 0 (line 215), and its loop also registers d2_RunBeweiseSichtenDialog as the frame loop identity (line 268).
- The details dialog sets d2_DialogCloseRequested to 3 when a trial starts, which also ends this loop on the next frame loop call.
- GOLD body of the Alt variant: 0x005ce2f0, lines 101-186 of the same file.
