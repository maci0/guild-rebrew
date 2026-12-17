# Input field key handling

Generated from [`data/ui/ui-d2-text-input-keys.json`](../../data/ui/ui-d2-text-input-keys.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Selected field control (text input, spin value, cycle field)](ui-selected-control.md)

Handles one key press for the input field that has the keyboard focus. Backspace deletes the last character, Enter ends the input, Tab moves the focus to the next or previous visible field of the same window, Escape and the function keys are left for others, and any other key appends a character if the field has room.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-text-input-keys)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 2 | 8 | `tp_d2_SelectedControl` |

Reviewed: a second reader compared every transition with the code.

![Input field key handling](../../svg/ui/ui-d2-text-input-keys.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Field has the focus" as s0
    state "Focus released" as s1
    [*] --> s0
    s0 --> s0: key-backspace
    s0 --> s1: key-enter
    s0 --> s0: key-tab [other_field]
    s0 --> s0: key-tab
    s0 --> s0: key-reserved
    s0 --> s0: key-other [numeric && (!digit_key || shift)]
    s0 --> s0: key-other [length ＜ max_len && fits_width]
    s0 --> s0: key-other
    s1 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Field has the focus |  | initial | The player types into the field. The caret sits behind the text. |  |
| Focus released |  | final | The input is finished. No field is selected until the player clicks one again (see ui-selected-control). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Field has the focus | key-backspace |  | Field has the focus | The last character is removed and the caret moves left. The key is consumed. | `length = max(length - 1, 0)` | `d2_MeasureTextWidth` `d2_PositionControl` | `0x0047433a` |
| 1 | Field has the focus | key-enter |  | Focus released | The player confirms the input. The field is unmarked, the selection pointer and button latch are cleared and the caret disappears. The key is not consumed, so the dialog can react to Enter. | `caret = 0` | `d2_DestroyElement` | `0x00474364` |
| 2 | Field has the focus | key-tab | `other_field` | Field has the focus | The focus jumps to the next visible input field after the stored tab index, or the previous one with shift. The search wraps only when the stored index is already at the last (or, with shift, the first) field; it does not continue past the end. The caret is rebuilt at the new field if it is a text field (flag 1). length restarts for the new field in this model. | `focus_moves++`<br>`length = 0` | `d2_DestroyElement` `d2_MeasureTextWidth` `d2_CreateElement` | `0x00474426` |
| 3 | Field has the focus | key-tab |  | Field has the focus | No other field was found in the search direction. The caret is destroyed and rebuilt at the same field only if it is a text field (flag 1); a field without flag 1 is left without a caret. The key is consumed. |  | `d2_DestroyElement` `d2_MeasureTextWidth` `d2_CreateElement` | `0x00474581` |
| 4 | Field has the focus | key-reserved |  | Field has the focus | Escape and function keys are not text. Only the caret position is refreshed and the key stays for other handlers. |  | `d2_MeasureTextWidth` `d2_PositionControl` | `0x004743b1` |
| 5 | Field has the focus | key-other | `numeric && (!digit_key \|\| shift)` | Field has the focus | A numeric field accepts only unshifted digit keys. Everything else is ignored. |  |  | `0x0047462d` |
| 6 | Field has the focus | key-other | `length < max_len && fits_width` | Field has the focus | The key is translated to a character (upper case table with shift) and appended. Numeric fields re-read their value from the text afterwards. | `length++` | `io_TranslateKeyCode` `d2_MeasureTextWidth` `d2_PositionControl` | `0x004746cc` |
| 7 | Field has the focus | key-other |  | Field has the focus | The field is full or the text would leave the field. The key is consumed without effect. |  |  | `0x00474707` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `key-backspace` | Scancode 14 | The player presses Backspace to delete the last character. |
| `key-enter` | Scancode 28 | The player presses Enter to finish typing. |
| `key-tab` | Scancode 15 | The player presses Tab to move to another input field. |
| `key-reserved` | Scancode 1, 59 to 68, 87, 88 | Escape and F1 to F12. |
| `key-other` | Any other scancode | The player presses a letter, digit or any other key not listed above. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `numeric` | input | bool | 0 |  | Field flag 2: the field holds a number. |
| `digit_key` | input | bool | 1 |  | Scancode 2 to 0xb, the digit row. |
| `shift` | input | bool | 0 |  | Left or right shift is held. |
| `max_len` | input | int | 8 | 0.. | Maximum text length of the field. |
| `fits_width` | input | bool | 1 |  | The field has no pixel width limit or the caret is still inside it. |
| `other_field` | input | bool | 1 |  | The window has another visible kind 0x41 control in the search direction. |
| `length` | internal | int | 0 | 0.. | strlen of the field text. |
| `caret` | output | bool | 1 |  | The caret element exists. |
| `focus_moves` | output | int | 0 |  | Focus changes caused by Tab. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_HandleTextInput` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00474300` | [`d2_HandleTextInput.c`](../../../../src/Develop/Units/d2.v1/d2_HandleTextInput.c) |

## Notes

- The C body is SIZE_MISMATCH in all editions. The key switch was read from the GOLDTL jump table at 0x00474714 (scancode minus 1, range 0x57): 1, 59 to 68, 87 and 88 go to the common tail, 14 to 0x47433a, 15 to 0x474426, 28 to 0x474364, all others to 0x47461e.
- For numeric fields the code converts the stored number to text before appending (call at 0x00474663 to the libcmt _itoa at 0x00657a73, radix 10) and back to a number in the common tail (call at 0x004743c5 to the libcmt atoi at 0x0064eeec), stored at element +0x12c.
- The maximum length is field +0x18 for text fields (flag 1) and byte +0x24 otherwise.
