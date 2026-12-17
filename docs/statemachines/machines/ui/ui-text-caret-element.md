# Text caret element

Generated from [`data/ui/ui-text-caret-element.json`](../../data/ui/ui-text-caret-element.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Selected field control (text input, spin value, cycle field)](ui-selected-control.md)

The caret shown behind the text of a selected text field is one GUI element whose id is kept in d2_TextCaretElementId. It is created when a text field is selected, moved when the selection changes to another text field, and destroyed when the selection ends or moves to a field without the text flag.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-text-caret-element)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 8 | `d2_TextCaretElementId` |

Reviewed: a second reader compared every transition with the code.

![Text caret element](../../svg/ui/ui-text-caret-element.svg)

```mermaid
stateDiagram-v2
    state "-1 No caret" as s0
    state "Caret element exists" as s1
    [*] --> s0
    s0 --> s1: select-text-field
    s1 --> s1: select-text-field
    s1 --> s0: select-other-field
    s1 --> s0: deselect
    s1 --> s1: text-key
    s1 --> s0: enter-key
    s1 --> s1: tab-key [next_is_text]
    s1 --> s0: tab-key [!next_is_text]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| -1 No caret | `-1` | initial | d2_TextCaretElementId (0x67d8ec) is -1. |  |
| Caret element exists |  | normal | d2_TextCaretElementId holds an element id. Position: x = field x (+0x04) + d2_MeasureTextWidth(text +0x2c, font +0x138), y = field y (+0x08) - 7. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | -1 No caret | select-text-field |  | Caret element exists | Created with resource d2_ExtraSymbolsResourceId + 8. d2_EditCursorPosX and d2_EditCursorPosY (0x100f898, 0x100f89c) record the text end. |  | `d2_MeasureTextWidth` `d2_CreateElement` | `0x00474ac4` |
| 1 | Caret element exists | select-text-field |  | Caret element exists | The existing element is moved to the new field. | `moves++` | `d2_MeasureTextWidth` `d2_PositionControl` | `0x00474ad6` |
| 2 | Caret element exists | select-other-field |  | -1 No caret | The new selection has no text flag: destroy the caret. |  | `d2_DestroyElement` | `0x00474aea` |
| 3 | Caret element exists | deselect |  | -1 No caret | Two sites: the cleanup at function entry when nothing is selected (0x0047492d) and the right button release (0x00474bef). |  | `d2_DestroyElement` | `0x00474bef` |
| 4 | Caret element exists | text-key |  | Caret element exists | After each key the caret is moved to the new text end: x = field x + text width, y = d2_EditCursorPosY - 7. | `moves++` | `d2_MeasureTextWidth` `d2_PositionControl` | `0x00474419` |
| 5 | Caret element exists | enter-key |  | -1 No caret | Enter ends the input: the caret is destroyed and d2_TextCaretElementId set to -1. |  | `d2_DestroyElement` | `0x0047439f` |
| 6 | Caret element exists | tab-key | `next_is_text` | Caret element exists | The old caret is destroyed and a new one is created at the next field's text end, then moved again by the common tail. | `moves++` | `d2_DestroyElement` `d2_MeasureTextWidth` `d2_CreateElement` `d2_PositionControl` | `0x004745f5` |
| 7 | Caret element exists | tab-key | `!next_is_text` | -1 No caret | The field Tab lands on has no text flag (+0x28 mask 1): the caret is destroyed and not recreated. |  | `d2_DestroyElement` | `0x0047458d` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `select-text-field` | Text field selected | A field with flag bit 0x01 becomes tp_d2_SelectedControl. |
| `select-other-field` | Non-text field selected | A field without flag bit 0x01 becomes tp_d2_SelectedControl. |
| `deselect` | Selection ends | Right button release with a field selected, or a frame that finds tp_d2_SelectedControl 0. |
| `text-key` | Key typed into the field | d2_HandleTextInput (0x00474300) handles a key other than Enter and Tab while a field is selected and reaches its common tail at 0x004743b7. |
| `enter-key` | Enter in the field | Scancode 28 in d2_HandleTextInput: the selection is cleared (0x00474386). |
| `tab-key` | Tab in the field | Scancode 15 in d2_HandleTextInput: the selection moves to the next or previous input field of the window (0x00474537). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `moves` | output | int | 0 |  | Number of d2_PositionControl calls on the existing caret. |
| `next_is_text` | input | bool | 1 |  | The field Tab moves to has mask 1 of +0x28 (text flag) set. When Tab finds no other field, the current field is kept and its flag decides. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateSelectedControl` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004748b0` | [`d2_UpdateSelectedControl.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateSelectedControl.c) |

## Notes

- Read from the GOLDTL bytes of d2_UpdateSelectedControl (SIZE_MISMATCH C) and of d2_HandleTextInput (0x00474300, SIZE_MISMATCH). d2_UpdateSelectedControl does not move the caret while the user types; d2_HandleTextInput does, in its common tail (0x004743df to 0x00474419), and destroys or recreates it on Enter and Tab.
- GOLD uses the Y offset global 0x5febac and the image global 0x5fe758 instead of the constants 7 and d2_ExtraSymbolsResourceId + 8 (C text only).
