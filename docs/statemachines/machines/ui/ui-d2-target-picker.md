# Office overview target picker

Generated from [`data/ui/ui-d2-target-picker.json`](../../data/ui/ui-d2-target-picker.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal overview of nine office buildings (form special\amt1) used to pick a person as the target of an action. A picture button opens the office list of that building, the text button opens the tabbed list of all persons. The picker closes once a sub dialog returned a target, unless a callback or query flag 4 keeps it open.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-target-picker)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 6 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Office overview target picker](../../svg/ui/ui-d2-target-picker.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Office overview open" as s1
    state "Office list dialog" as s2
    state "Tabbed selection dialog" as s3
    state "Evaluate sub dialog result" as s4
    state "Closed" as s5
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: office-button
    s1 --> s3: list-button
    s2 --> s4: sub-closed
    s3 --> s4: sub-closed
    s4 --> s5: [result != 0 && !has_callback && !keep_open]
    s4 --> s1
    s1 --> s1: right-click
    s1 --> s5: [close_requested]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Office overview open |  | normal | The player sees a picture of nine office buildings and a button for the full person list. The ninth building is only clickable while its office is occupied. Entry: `btn8_enabled = office7_occupied`. |  |
| Office list dialog |  | normal | d2_RunOfficeListDialog(order[i], query, title, 0, callback). The overview is hidden. |  |
| Tabbed selection dialog |  | normal | d2_ShowTabbedSelectionDialog(query, title, -1, callback). The overview is hidden. |  |
| Evaluate sub dialog result |  | choice | The game looks at what the sub dialog returned to decide whether the picker is finished. |  |
| Closed |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Office overview open | An action needs a person as target. The overview of the office buildings appears with the action's title. |  | `d2_LoadForm` `d2_AddElementToWindow` `d2_ShowCenteredText` | `0x005cd494` |
| 1 | Office overview open | office-button |  | Office list dialog | The player clicks one of the office buildings. The overview is hidden and the list of office holders in that building opens. |  | `d2_SetFormVisibility` `d2_RunOfficeListDialog` | `0x005cd7d3` |
| 2 | Office overview open | list-button |  | Tabbed selection dialog | The player clicks the list button. The overview is hidden and a tabbed list of all persons opens. |  | `d2_SetFormVisibility` `d2_ShowTabbedSelectionDialog` | `0x005cd751` |
| 3 | Office list dialog | sub-closed |  | Evaluate sub dialog result | The office list closed. The overview is shown again and the picked person, if any, becomes the result. | `result = sub_result` | `d2_SetFormVisibility` | `0x005cd7f5` |
| 4 | Tabbed selection dialog | sub-closed |  | Evaluate sub dialog result | The tabbed list closed. The overview is shown again and the picked person, if any, becomes the result. | `result = sub_result` | `d2_SetFormVisibility` | `0x005cd76e` |
| 5 | Evaluate sub dialog result | automatic | `result != 0 && !has_callback && !keep_open` | Closed | A person was picked and the caller wants a single answer. The picker closes and returns that person. |  | `d2_DestroyForm` | `0x005cd778` |
| 6 | Evaluate sub dialog result | automatic |  | Office overview open | Nothing was picked, or the caller's callback or query flag 4 keeps the picker open for another choice. The overview stays on screen. | `result = 0` |  | `0x005cd6d5` |
| 7 | Office overview open | right-click |  | Office overview open | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `0x005cd71f` |
| 8 | Office overview open | automatic | `close_requested` | Closed | The player dismissed the overview without picking anyone. The picker returns no target. |  | `d2_DestroyForm` | `0x005cd7ac` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenTargetPicker(query, title, unused, callback) | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `office-button` | One of the nine picture buttons pressed | Player input: one of the nine picture buttons pressed. |
| `list-button` | Text button pressed | List item of window 3 created from text 0x1687. |
| `sub-closed` | Sub dialog returns | The nested dialog ended and control is back in this loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `office7_occupied` | input | bool | 1 |  | amt_HasOccupiedOfficeType7() returned nonzero. Polled every frame. |
| `sub_result` | input | int | 1 |  | Value returned by the sub dialog. Nonzero is the picked record. |
| `has_callback` | input | bool | 0 |  | The callback argument is not null. |
| `keep_open` | input | bool | 0 |  | Query byte +0x14 has mask 4 set: the caller wants the overview to stay open after a pick. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `btn8_enabled` | output | bool | 1 |  | Ninth picture button is clickable (fields +0x5c = 1, +0x1d0 = 3). |
| `result` | output | int | 0 |  | Return value: the picked person record, or 0 when nobody was picked. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenTargetPicker` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005cd440` | [`d2_OpenTargetPicker.c`](../../../../src/Develop/Units/d2.v1/d2_OpenTargetPicker.c) |

## Notes

- Read from GOLDTL native code because the C body has status SIZE_MISMATCH. The loop from 0x005cd6d5 to 0x005cd7ff was read instruction by instruction and matches the C body.
- The button order table maps button index 0..8 to office groups 0, 8, 6, 4, 5, 1, 2, 3, 7 (stores at 0x005cd450).
- Button 1 stays unclickable when query+0x18 is nonzero: the setup loop (0x005cd5fe to 0x005cd69e, checked instruction by instruction) skips the writes of +0x5c = 1 and +0x1d0 = 3 for index 1 in that case (0x005cd5fe to 0x005cd60c) and matches the C body. Every button gets font 0x55 at +0x84 and its office group label through d2_ShowCenteredText.
- Wrappers d2_OpenDuelTargetPicker, d2_OpenPaymentTargetPicker, d2_OpenSpionageTargetPicker and d2_OpenStraftatAccusePicker only fill the 0x50 byte query and pass a callback.
