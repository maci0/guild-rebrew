# Selected field control (text input, spin value, cycle field)

Generated from [`data/ui/ui-selected-control.json`](../../data/ui/ui-selected-control.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Tracks which field control (control kind 0x41) owns the input. A left button press on a field selects it, a right button release deselects it. While a field is selected the function runs text input, the spin drag, hold-to-repeat value stepping and click-to-cycle. Called once per frame from d2_ProcessMouseInput.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-selected-control)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 11 | `tp_d2_SelectedControl` |

Reviewed: a second reader compared every transition with the code.

![Selected field control (text input, spin value, cycle field)](../../svg/ui/ui-selected-control.svg)

```mermaid
stateDiagram-v2
    state "No field selected" as s0
    state "Field selected" as s1
    state "Spin drag" as s2
    [*] --> s0
    s0 --> s1: frame [held && hoverField == 2 && !latch]
    s0 --> s0: frame
    s2 --> s0: frame [!dragLock && (!held || !isSpin)]
    s2 --> s2: frame
    s1 --> s0: frame [rightReleased]
    s1 --> s1: frame [held && hoverField == 2 && !latch]
    s1 --> s2: frame [held && isSpin]
    s1 --> s1: frame [!held && pressed && hoverField == 1 && isSpin]
    s1 --> s1: frame [held && pressed && hoverField == 1 && isCycle]
    s1 --> s1: frame [held]
    s1 --> s1: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No field selected | `0` | initial | The player is not typing in or changing any field. tp_d2_SelectedControl (0x7725d0) is 0, and a leftover caret element is destroyed. |  |
| Field selected |  | normal | The player has clicked a field and can type in it or change its value. tp_d2_SelectedControl points to a field record and control +0x3c of its element is 1. | [Text caret element](ui-text-caret-element.md) |
| Spin drag |  | normal | d2_ActiveDragState is 1. The mouse Y range is clamped to the value range when field flag 0x80 is set. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No field selected | frame | `held && hoverField == 2 && !latch` | Field selected | Press on a field. The field becomes tp_d2_SelectedControl, its element mark (+0x3c) is set, d2_ActiveControlMaxLen takes field +0x12c, d2_ComboCycleIndex takes the element's index in its parent window. A text field gets the caret element at text end. The value -1 rule of the repeat step (flag 0x40, max, +0x1c, value and display counter count all 0) is also applied at selection (0x00474a47). | `latch = 1`<br>`idle = 0`<br>`caret = isText`<br>`ret = 0` | `d2_MeasureTextWidth` `d2_CreateElement` `d2_HandleTextInput` `d2_UpdateSelectedControlDrag` `d2_HandleSliderInput` | `0x004749c2` |
| 1 | No field selected | frame |  | No field selected | Nothing selected. A caret element that still exists is destroyed. The slider input and the hover tooltip still run. | `latch = held ? latch : 0`<br>`caret = 0`<br>`ret = 0` | `d2_DestroyElement` `d2_HandleSliderInput` `d2_SetMouseTooltip` | `0x0047492d` |
| 2 | Spin drag | frame | `!dragLock && (!held \|\| !isSpin)` | No field selected | Drag reset: the button is up or the selection is no longer a spin field. The saved mouse top and bottom bounds are restored and the selection is cleared. | `dragging = 0`<br>`latch = held ? latch : 0`<br>`caret = 0`<br>`ret = 0` | `d2_ClearSelectedControl` `d2_DestroyElement` | `0x004748df` |
| 3 | Spin drag | frame |  | Spin drag | Drag continues. d2_UpdateSelectedControlDrag returns 1 while the button is held and the value is not -1, and the function returns 1 before the cycle and tooltip code. | `latch = held ? 1 : 0`<br>`ret = held ? 1 : 0` | `d2_UpdateSelectedControlDrag` `d2_UpdateSpinValue` | `0x00474c2d` |
| 4 | Field selected | frame | `rightReleased` | No field selected | Right button release deselects. A text field first clears input button flag 0x10. The element mark is reset and the caret element is destroyed. | `latch = 0`<br>`caret = 0`<br>`ret = 0` | `io_ClearInputButtonFlags` `d2_DestroyElement` | `0x00474bbb` |
| 5 | Field selected | frame | `held && hoverField == 2 && !latch` | Field selected | Press on a different field: the old element mark is cleared and the new field takes over. The caret is created, moved or destroyed to match the new field's text flag. | `latch = 1`<br>`idle = 0`<br>`caret = isText`<br>`ret = 0` | `d2_MeasureTextWidth` `d2_CreateElement` `d2_PositionControl` `d2_DestroyElement` | `0x004749a9` |
| 6 | Field selected | frame | `held && isSpin` | Spin drag | Button held on a selected spin field: d2_UpdateSelectedControlDrag starts the drag, saves the mouse bounds and the start value, and the function returns 1. | `latch = 1`<br>`dragging = 1`<br>`ret = 1` | `d2_GetValueStep` `d2_UpdateSpinValue` | `d2_UpdateSelectedControlDrag.c:46` |
| 7 | Field selected | frame | `!held && pressed && hoverField == 1 && isSpin` | Field selected | Hold-to-repeat: while field max (+0x18) is above the value (+0x12c), and neither the value nor field +0x13c is -1, the value grows by d2_GetValueStep. When max, +0x1c, the value and the display counter count are all 0 and flag 0x40 is set, the value becomes -1. The native step (0x00474b14) does not test the button: it also runs on every held frame while io_LeftButtonPressed stays set, before the drag code; the model shows those frames as the drag transitions, and this transition is the release frame, after which io_LeftButtonPressed is cleared. | `latch = 0`<br>`repeats++`<br>`idle = 1`<br>`pressed = 0`<br>`ret = 0` | `d2_GetValueStep` `CountDisplayCounters` `d2_HandleTextInput` | `0x00474b4e` |
| 8 | Field selected | frame | `held && pressed && hoverField == 1 && isCycle` | Field selected | Cycle field clicked: field +0x14c advances and wraps to the base (+0x148) after base + count (+0x150) - 1. The field text id is updated. | `latch = 1`<br>`cycles++`<br>`ret = 0` | `d2_SetFieldTextId` | `0x00474c5b` |
| 9 | Field selected | frame | `held` | Field selected | Button held on the selected field without a repeat or cycle step: only the latch is set. | `latch = 1`<br>`ret = 0` | `d2_HandleTextInput` `d2_UpdateSelectedControlDrag` `d2_HandleSliderInput` | `0x00474b0e` |
| 10 | Field selected | frame |  | Field selected | Button up with a field selected: idle state 1 and io_LeftButtonPressed is cleared, then text input runs. | `latch = 0`<br>`idle = 1`<br>`pressed = 0`<br>`ret = 0` | `d2_HandleTextInput` `d2_UpdateSelectedControlDrag` `d2_HandleSliderInput` `d2_SetMouseTooltip` | `0x00474c13` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d2_UpdateSelectedControl() | One call per frame. Set the input variables first. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `held` | input | bool | 0 |  | io_LeftButtonHeld (0x14ce8d0). |
| `pressed` | input | bool | 0 |  | io_LeftButtonPressed (0x14ce8d8). The function clears it when a field is selected and the button is up. |
| `rightReleased` | input | bool | 0 |  | io_RightButtonReleased (0x14ce8e0). |
| `dragLock` | input | bool | 0 |  | io_LeftButtonDragLock (0x14ce8dc). Blocks the drag reset and jumps a spin value to its maximum. |
| `hoverField` | input | int | 0 | 0 = no field under cursor, 1 = the selected field, 2 = another field | d2_CurrentElementId (0x67d370) is a control of kind 0x41 whose field record points back to it (field +0x134). Value 1 means that field is tp_d2_SelectedControl. |
| `isText` | input | bool | 1 |  | Field flags (+0x28) bit 0x01: text field with a caret element. |
| `isSpin` | input | bool | 0 |  | Field flags bit 0x02: numeric value that repeats and drags. |
| `isCycle` | input | bool | 0 |  | Field flags bit 0x10: a click advances the text id in a fixed range. |
| `latch` | internal | bool | 0 |  | d2_ActiveButtonLatch (0x7725e4). Set while the button is held with a field selected, so one press cannot move the selection to a second field. |
| `dragging` | internal | bool | 0 |  | d2_ActiveDragState (0x7725e8). 1 while a spin field is dragged vertically. Set by d2_UpdateSelectedControlDrag. |
| `caret` | output | bool | 0 |  | d2_TextCaretElementId (0x67d8ec) is not -1: the caret element exists. |
| `idle` | output | bool | 0 |  | d2_ActiveControlIdleState (0x100f950). 0 on selection, 1 once the button is released. |
| `repeats` | output | int | 0 |  | Number of hold-to-repeat value steps taken (field +0x12c += d2_GetValueStep). |
| `cycles` | output | int | 0 |  | Number of cycle steps (field +0x14c). |
| `ret` | output | int | 0 |  | Return value. 1 when the spin drag consumed the frame. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateSelectedControl` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004748b0` | [`d2_UpdateSelectedControl.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateSelectedControl.c) |
| `d2_UpdateSelectedControlDrag` | C source | RELOC | GOLDTL `0x00474780` | [`d2_UpdateSelectedControlDrag.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateSelectedControlDrag.c) |
| `d2_ClearSelectedControl` | C source | RELOC | GOLDTL `0x00473fe0` | [`d2_ClearSelectedControl.c`](../../../../src/Develop/Units/d2.v1/d2_ClearSelectedControl.c) |

## Sub-machines

- [Input field key handling](ui-d2-text-input-keys.md): Handles one key press for the input field that has the keyboard focus. Backspace deletes the last character, Enter ends the input, Tab moves the focus to the next or previous visible field of the same window, Escape and the function keys are left for others, and any other key appends a character if the field has room.
- [Text caret element](ui-text-caret-element.md): The caret shown behind the text of a selected text field is one GUI element whose id is kept in d2_TextCaretElementId. It is created when a text field is selected, moved when the selection changes to another text field, and destroyed when the selection ends or moves to a field without the text flag.

## Notes

- d2_UpdateSelectedControl has status SIZE_MISMATCH in GOLDTL, GOLDDETL and GOLD. Its transitions were read from the GOLDTL bytes at 0x004748b0 and agree with the C text. The drag start and the selection clear come from the RELOC C of d2_UpdateSelectedControlDrag and d2_ClearSelectedControl.
- The native call order inside one frame is fixed: drag reset, latch clear, caret cleanup, selection change, latch set, repeat step, right release, idle and text input, drag, cycle step, slider input, tooltip. The model picks one transition per frame, so a frame that both repeats and cycles is shown as the first matching one.
- d2_HandleTextInput (0x00474300, SIZE_MISMATCH) and d2_HandleSliderInput are called here but belong to other machines. In the GOLDTL listing d2_HandleTextInput writes tp_d2_SelectedControl (0x7725d0) twice: Enter (scancode 28) clears it to 0 together with 0x7725e4 and the field's +0x3c (0x00474386), and Tab (scancode 15) moves it to the next or, with Shift (0x14cf736 or 0x14cf72a), the previous kind 0x41 control whose field +0x48 is 0 in the same window's child list (0x00474426 to 0x00474537). The search starts over from the first (or last) child only when the current field is the last (or first); otherwise it stops at the end of the list and the selection stays. d2_HandleSliderInput (0x00474040, RELOC) does not write it.
- The tooltip at the end is independent of the selection: any hovered control with bit 0x40 in byte +0x1d0 shows its text at +0xcc.
- GOLD (0x00477ec0): the control stride and offsets differ (kind at +0x18, mark at +0x2c, tooltip flag +0x1c0, text +0xbc), the caret Y offset and image come from globals 0x5febac and 0x5fe758 instead of 7 and d2_ExtraSymbolsResourceId + 8, and d2_HandleSliderDrag is called without the early return 1. Read from the C text only.
- A right button release while a spin drag runs deselects the field (0x00474bbb) but leaves d2_ActiveDragState at 1; the next frame takes the drag reset path (0x004748df) because no field is selected. The drag only starts while the field value is not -1 (d2_UpdateSelectedControlDrag.c:43); the model's drag start guard omits that test.
