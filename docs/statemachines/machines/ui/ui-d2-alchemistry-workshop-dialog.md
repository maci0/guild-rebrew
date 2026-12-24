# Alchemist contract (workshop) dialog

Generated from [`data/ui/ui-d2-alchemistry-workshop-dialog.json`](../../data/ui/ui-d2-alchemistry-workshop-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Shows the hired alchemist of a Domizil with four skill bars, a training button and a dismiss button. The panel is rebuilt when the running action kind changes or 0x32 game ticks passed. Without an alchemist only a text is shown.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-alchemistry-workshop-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 9 | 17 |  |

Reviewed: a second reader compared every transition with the code.

![Alchemist contract (workshop) dialog](../../svg/ui/ui-d2-alchemistry-workshop-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Alchemist present?" as s1
    state "Open without alchemist" as s2
    state "Workshop panel open" as s3
    state "Reload the alchemist" as s4
    state "Skill confirm dialog" as s5
    state "Skill training dialog" as s6
    state "Dismiss confirmation" as s7
    state "Closed" as s8
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: [!has_owner]
    s1 --> s3
    s2 --> s2: right-click
    s2 --> s8: [close_requested]
    s3 --> s4: refresh
    s4 --> s8: [!has_owner]
    s4 --> s3
    s3 --> s5: skill-button
    s5 --> s3: sub-closed
    s3 --> s6: train-button
    s6 --> s3: sub-closed
    s3 --> s7: fire-button
    s7 --> s3: sub-closed [fire_confirmed]
    s7 --> s3: sub-closed
    s3 --> s3: right-click
    s3 --> s8: [close_requested]
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Alchemist present? |  | choice | The Domizil may or may not have a hired alchemist. The dialog content depends on that. |  |
| Open without alchemist |  | normal | Loop identity is d2_ShowAlchemyFormulaBook (d2_RunAlchemistryWorkshopDialog:56). |  |
| Workshop panel open |  | normal | The player sees the hired alchemist with four skill bars, a training button and a dismiss button, plus a progress gauge while he works. Entry: `progress_shown = action_kind`. |  |
| Reload the alchemist |  | choice | After a refresh the alchemist is looked up again, because he may have left or been dismissed in the meantime. |  |
| Skill confirm dialog |  | normal | d2_RunDomizilSkillConfirmDialog(building, workshop, index). |  |
| Skill training dialog |  | normal | d2_RunDomizilSkillDialog(building, workshop). |  |
| Dismiss confirmation |  | normal | d2_ConfirmFireAlchemist(building, workshop). |  |
| Closed |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Alchemist present? | The player opens the alchemist contract. The game looks up the hired alchemist and what he is doing. |  | `ahm_GetWorkshopOwner` `he_GetActionProgress` `d2_LoadForm` | `d2_RunAlchemistryWorkshopDialog:34` |
| 1 | Alchemist present? | automatic | `!has_owner` | Open without alchemist | No alchemist is hired. The dialog only shows a text saying so. |  |  | `d2_RunAlchemistryWorkshopDialog:49` |
| 2 | Alchemist present? | automatic |  | Workshop panel open | An alchemist is hired. His skill bars and the training and dismiss buttons are drawn. |  | `d2_AddWindowValueGauge` `d2_AddWindowTextButton` `d2_DrawSegmentedBar` `d2_GetWindowListItem` | `d2_RunAlchemistryWorkshopDialog:60` |
| 3 | Open without alchemist | right-click |  | Open without alchemist | The player right-clicks to dismiss the empty contract dialog. | `close_requested = 1` |  | `d2_RunAlchemistryWorkshopDialog:53` |
| 4 | Open without alchemist | automatic | `close_requested` | Closed | The empty contract dialog is removed from the screen. |  | `d2_DestroyForm` | `d2_RunAlchemistryWorkshopDialog:56` |
| 5 | Workshop panel open | refresh |  | Reload the alchemist | The alchemist started or finished a task, or some game time passed. The panel is rebuilt so the bars show current values. |  | `ahm_GetWorkshopOwner` | `d2_RunAlchemistryWorkshopDialog:170` |
| 6 | Reload the alchemist | automatic | `!has_owner` | Closed | The alchemist is gone after the refresh. The dialog closes on its own after one more frame. |  | `main_RunFrameLoop` `d2_DestroyForm` | `d2_RunAlchemistryWorkshopDialog:172` |
| 7 | Reload the alchemist | automatic |  | Workshop panel open | The alchemist is still there. His bars and buttons are drawn again with fresh values. |  | `d2_AddWindowValueGauge` `d2_AddWindowTextButton` `d2_DrawSegmentedBar` | `d2_RunAlchemistryWorkshopDialog:178` |
| 8 | Workshop panel open | skill-button |  | Skill confirm dialog | The player clicks one of the four skills. The panel is hidden and a dialog asks to confirm improving that skill. |  | `d2_SetFormVisibility` `d2_RunDomizilSkillConfirmDialog` | `d2_RunAlchemistryWorkshopDialog:249` |
| 9 | Skill confirm dialog | sub-closed |  | Workshop panel open | The skill confirm dialog closed. The contract panel is shown again. |  | `d2_SetFormVisibility` | `d2_RunAlchemistryWorkshopDialog:253` |
| 10 | Workshop panel open | train-button |  | Skill training dialog | The player presses the training button. The panel is hidden and the skill training dialog opens. |  | `d2_SetFormVisibility` `d2_RunDomizilSkillDialog` | `d2_RunAlchemistryWorkshopDialog:257` |
| 11 | Skill training dialog | sub-closed |  | Workshop panel open | The training dialog closed. The contract panel is shown again. |  | `d2_SetFormVisibility` | `d2_RunAlchemistryWorkshopDialog:260` |
| 12 | Workshop panel open | fire-button |  | Dismiss confirmation | The player presses the dismiss button. The panel is hidden and a dialog asks whether to fire the alchemist. |  | `d2_SetFormVisibility` `d2_ConfirmFireAlchemist` | `d2_RunAlchemistryWorkshopDialog:262` |
| 13 | Dismiss confirmation | sub-closed | `fire_confirmed` | Workshop panel open | The player confirmed firing the alchemist. The contract panel has nothing left to show and closes. | `close_requested = 1` | `d2_SetFormVisibility` | `d2_RunAlchemistryWorkshopDialog:264` |
| 14 | Dismiss confirmation | sub-closed |  | Workshop panel open | The player kept the alchemist. The contract panel is shown again. |  | `d2_SetFormVisibility` | `d2_RunAlchemistryWorkshopDialog:267` |
| 15 | Workshop panel open | right-click |  | Workshop panel open | The player right-clicks to dismiss the contract panel. | `close_requested = 1` |  | `d2_RunAlchemistryWorkshopDialog:245` |
| 16 | Workshop panel open | automatic | `close_requested` | Closed | The contract panel is removed and the camera returns to the room. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunAlchemistryWorkshopDialog:270` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunAlchemistryWorkshopDialog(building) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `refresh` | Action kind changed or 0x32 ticks passed | action_kind differs from the value at entry or gm_GameTicks is above the entry tick + 0x32. |
| `skill-button` | One of four skill buttons pressed | ids[5]..ids[8]. |
| `train-button` | Training button pressed | ids[4], text 0x42f9. |
| `fire-button` | Dismiss button pressed | ids[3], text 0x4049. |
| `sub-closed` | Sub dialog returns | The nested dialog ended and control is back in this loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_owner` | input | bool | 1 |  | ahm_GetWorkshopOwner(building) returned a record. |
| `action_kind` | input | int | 0 | 0 = idle, 1 = text 0x404b, 2 = text 0x404c with an object name, 3 = text 0x404d with a skill name, 4 = gauge without a text of its own | What the hired alchemist is doing right now (he_GetActionProgress returns 0 to 4): idle or one of four tasks. Kinds 1 to 3 have their own text; for kind 4 the gauge is added but the progress text buffer is not filled before it is shown (d2_RunAlchemistryWorkshopDialog:137-158). |
| `fire_confirmed` | input | bool | 0 |  | d2_ConfirmFireAlchemist returned nonzero. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `progress_shown` | output | int | 0 |  | Progress gauge and text of the last frame, same values as action_kind. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunAlchemistryWorkshopDialog` | C source | RELOC | GOLDTL `0x00585910` | [`d2_RunAlchemistryWorkshopDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunAlchemistryWorkshopDialog.c) |

## Notes

- The progress gauge and its text are redrawn every frame while action_kind is nonzero (d2_RunAlchemistryWorkshopDialog:134-169).
- The entry action kind and tick are not updated after a rebuild in the C body, so after 0x32 ticks the panel is rebuilt on every frame.
