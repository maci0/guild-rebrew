# Beweise details and accuse dialog

Generated from [`data/ui/ui-d2-beweise-details-trial-dialog.json`](../../data/ui/ui-d2-beweise-details-trial-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Orders and intrigue dialogs](map-ui-intrigue.md) / [Beweise sichten (review evidence) dialog](ui-d2-beweise-sichten-dialog.md)

Lists the evidence against one person, one line per crime with severity icons, and offers a button that starts the court trial. The button is missing when the person is immune through privilege 0x16 and disabled when no record is flagged usable.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-beweise-details-trial-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 4 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Beweise details and accuse dialog](../../svg/ui/ui-d2-beweise-details-trial-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Prechecks" as s1
    state "Evidence list open" as s2
    state "Returned" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s3: [!subject_valid]
    s1 --> s3: [evidence_count ＜ 1]
    s1 --> s2: [immune]
    s1 --> s2
    s2 --> s2: accuse [trial_enabled]
    s2 --> s2: right-click
    s2 --> s3: [close_requested != 0]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Prechecks |  | choice | The details are only shown for a real person against whom the actor holds at least one piece of evidence. |  |
| Evidence list open |  | normal | The player reads one line per known crime with severity icons. A button offers to accuse the person in court. |  |
| Returned |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Prechecks | The player clicked a person in the evidence overview. |  |  | `d2_RunBeweiseDetailsTrialDialog:19` |
| 1 | Prechecks | automatic | `!subject_valid` | Returned | The person has no dynasty slot, so there is nobody to accuse. Nothing is shown. | `ret = 0` |  | `d2_RunBeweiseDetailsTrialDialog:19` |
| 2 | Prechecks | automatic | `evidence_count < 1` | Returned | The actor holds no evidence against this person. The caller is told there is no case. | `ret = 0x60` |  | `d2_RunBeweiseDetailsTrialDialog:23` |
| 3 | Prechecks | automatic | `immune` | Evidence list open | The person is immune from prosecution through an office privilege. The list is shown with a notice in place of the accuse button. | `trial_enabled = 0` | `d2_SortCrimeRecordsByKind` `d2_LoadForm` `d2_ShowWrappedText` `gm_GetLawEntry` | `d2_RunBeweiseDetailsTrialDialog:61` |
| 4 | Prechecks | automatic |  | Evidence list open | The evidence list is shown. The accuse button is greyed out unless at least one proof is usable in court. | `trial_enabled = has_usable` | `d2_SortCrimeRecordsByKind` `d2_LoadForm` `d2_ShowWrappedText` `gm_GetLawEntry` `d2_GetWindowListItem` `d2_SetElementEnabled` | `d2_RunBeweiseDetailsTrialDialog:65` |
| 5 | Evidence list open | accuse | `trial_enabled` | Evidence list open | The player presses accuse. The court trial starts, and the special close value 3 also closes the evidence overview behind this dialog. | `started = 1`<br>`close_requested = 3` | `gs_StartCourtTrial` | `d2_RunBeweiseDetailsTrialDialog:76` |
| 6 | Evidence list open | right-click |  | Evidence list open | The player right-clicks to go back to the evidence overview without accusing. | `close_requested = 1` |  | `d2_RunBeweiseDetailsTrialDialog:72` |
| 7 | Evidence list open | automatic | `close_requested != 0` | Returned | The evidence list is removed from the screen. |  | `d2_DestroyForm` | `d2_RunBeweiseDetailsTrialDialog:81` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunBeweiseDetailsTrialDialog(actor, target) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `accuse` | Accuse button pressed | List item made from text 0x1745. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `subject_valid` | input | bool | 1 |  | The subject's slot is not 0xffff. |
| `evidence_count` | input | int | 1 | 0..32 | gs_CollectEvidenceIndicesForTarget result. |
| `immune` | input | bool | 0 |  | gm_CheckPrivilege(0x16, subject, query) & 2. |
| `has_usable` | input | bool | 1 |  | A crime record has byte x25 equal to 1 and viewer and subject differ. |
| `close_requested` | internal | int | 0 | 0..3 | d2_DialogCloseRequested. The accuse button writes 3. |
| `trial_enabled` | output | bool | 0 |  | The accuse button exists and is enabled. |
| `started` | output | bool | 0 |  | The court trial against the person was started. |
| `ret` | output | int | 0 |  | Return value: 0, or 0x60 without evidence. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunBeweiseDetailsTrialDialog` | C source | RELOC | GOLDTL `0x005d9f70` | [`d2_RunBeweiseDetailsTrialDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunBeweiseDetailsTrialDialog.c) |
| `d2_RunBeweiseDetailsAltTrialDialog` | C source | RELOC | GOLDTL `0x005da560` | [`d2_RunBeweiseDetailsAltTrialDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunBeweiseDetailsAltTrialDialog.c) |

## Notes

- d2_RunBeweiseDetailsAltTrialDialog (d2_RunBeweiseDetailsAltTrialDialog:16-78) differs: it returns 0 without evidence, always creates the button and disables it when immune or nothing is usable (d2_RunBeweiseDetailsAltTrialDialog:62), calls gs_StartCourtTrial with mode 1 and returns its result, 0x20 otherwise.
- GOLD body: 0x005cdce0, GOLD.d2_RunBeweiseDetailsTrialDialog, with d2_CenterDialogWindows and d2_DestroyForm.
- The accuse guard models the disabled element. The C code itself only compares the element id.
