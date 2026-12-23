# Diebesgilde training dialog

Generated from [`data/ui/ui-d2-diebesgilde-training-dialog.json`](../../data/ui/ui-d2-diebesgilde-training-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Training rows of the Diebesgilde. A right click first clears pending row selections and only closes the dialog when nothing is selected.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-diebesgilde-training-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 6 | 9 | `CountDisplayCounters() != 0` |

Reviewed: a second reader compared every transition with the code.

![Diebesgilde training dialog](../../svg/ui/ui-d2-diebesgilde-training-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Owner allowed?" as s1
    state "Not opened" as s2
    state "No row selected" as s3
    state "Rows selected" as s4
    state "Closed" as s5
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: [owner_blocked]
    s1 --> s3
    s3 --> s4: select-row
    s4 --> s4: select-row
    s4 --> s3: right-click
    s4 --> s3: click-reset
    s3 --> s3: click-reset
    s3 --> s5: right-click
    s2 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Owner allowed? |  | choice | The owner check decides whether the dialog opens at all. |  |
| Not opened |  | final | The building's master runs the business, so the training form does not open; d2_CheckOwnerBlocked shows message 0x78 with the master's name instead. |  |
| No row selected |  | normal | The rows are shown and no selection is pending. A right click now closes the dialog. |  |
| Rows selected |  | normal | At least one display counter is in use. A right click or the reset button only clears the row element values and the counters. |  |
| Closed |  | final | The form is destroyed and the camera mode ends. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Owner allowed? | The player opens the training in the guild. |  | `d2_CheckOwnerBlocked` | `d2_RunDiebesgildeTraining.c:32` |
| 1 | Owner allowed? | automatic | `owner_blocked` | Not opened | The owner found by gm_FindBuildingOwner has mask 1 set in byte +0x1b4, so the player is told the master takes care of it. |  | `gm_FindBuildingOwner` `d2_ShowModalMessageBox` | `d2_RunDiebesgildeTraining.c:32` |
| 2 | Owner allowed? | automatic |  | No row selected | The form locations\diebesgilde\diebesgilde_trainieren appears with fresh rows. |  | `d2_LoadForm` `d2_ResetTrainingRows` `d2_SetOverlayAnimation` | `d2_RunDiebesgildeTraining.c:33` |
| 3 | No row selected | select-row |  | Rows selected | The player ticks a training row. |  | `d2_UpdateTrainingRows` | `d2_RunDiebesgildeTraining.c:37` |
| 4 | Rows selected | select-row |  | Rows selected | The player ticks another row. |  | `d2_UpdateTrainingRows` | `d2_RunDiebesgildeTraining.c:37` |
| 5 | Rows selected | right-click |  | No row selected | The first right click only withdraws the pending selection. |  | `CountDisplayCounters` `d2_SetElementValue` `ResetDisplayCounters` | `d2_RunDiebesgildeTraining.c:43` |
| 6 | Rows selected | click-reset |  | No row selected | The reset button withdraws the pending selection. |  | `d2_SetElementValue` `ResetDisplayCounters` | `d2_RunDiebesgildeTraining.c:52` |
| 7 | No row selected | click-reset |  | No row selected | Nothing is selected, so the reset has no visible effect. |  | `ResetDisplayCounters` | `d2_RunDiebesgildeTraining.c:52` |
| 8 | No row selected | right-click |  | Closed | With nothing selected the right click leaves the dialog. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunDiebesgildeTraining.c:39` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunDiebesgildeTraining(e) | The game calls this function. |
| `select-row` | A training row is ticked | An item field of a row (one object the person carries) holds a nonzero value; d2_UpdateTrainingRows then adds that value to the display counter keyed by object type + 0xdf, so CountDisplayCounters is above 0. |
| `click-reset` | Button action 0x113 | The player presses the reset button of the form. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owner_blocked` | input | bool | 0 |  | d2_CheckOwnerBlocked(e) is nonzero. Tested only by d2_RunDiebesgildeTraining: the building's master runs the business and the player is told 'X is taking care of that!' (see character-script-flag). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunDiebesgildeTraining` | C source | RELOC | GOLDTL `0x005ae4f0` | [`d2_RunDiebesgildeTraining.c`](../../../../src/Develop/Units/d2.v1/d2_RunDiebesgildeTraining.c) |
| `d2_RunDiebesgildeTrainierenDialog` | C source | RELOC | GOLDTL `0x005c7170` | [`d2_RunDiebesgildeTrainierenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunDiebesgildeTrainierenDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- d2_RunDiebesgildeTrainierenDialog (GoldTL only, 0x005c7170) has the same loop without the owner check and also centers the form (d2_RunDiebesgildeTrainierenDialog.c:32 to 61).
- The rows and counters are maintained by d2_UpdateTrainingRows, which is not covered by this machine. Loop flags 0x677c7.
- The clear loops reset only row_element values, not the item fields. d2_UpdateTrainingRows runs again at the top of the next pass and re-adds a counter for every item field that still holds a value (d2_UpdateTrainingRows.c:370 to 176), so the machine's return to clean lasts only while no item field is set.
