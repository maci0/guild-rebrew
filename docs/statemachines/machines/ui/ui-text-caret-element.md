# Text caret element

Generated from [`data/ui/ui-text-caret-element.json`](../../data/ui/ui-text-caret-element.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Selected field control (text input, spin value, cycle field)](ui-selected-control.md)

The caret shown behind the text of a selected text field is one GUI element whose id is kept in d2_TextCaretElementId. It is created when a text field is selected, moved when the selection changes to another text field, and destroyed when the selection ends or moves to a field without the text flag.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-text-caret-element)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 4 | `d2_TextCaretElementId` |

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

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `select-text-field` | Text field selected | A field with flag bit 0x01 becomes tp_d2_SelectedControl. |
| `select-other-field` | Non-text field selected | A field without flag bit 0x01 becomes tp_d2_SelectedControl. |
| `deselect` | Selection ends | Right button release with a field selected, or a frame that finds tp_d2_SelectedControl 0. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `moves` | output | int | 0 |  | Number of d2_PositionControl calls on the existing caret. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateSelectedControl` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004748b0` | [`d2_UpdateSelectedControl.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateSelectedControl.c) |

## Notes

- Read from the GOLDTL bytes of d2_UpdateSelectedControl (SIZE_MISMATCH C). The caret is not moved here while the user types. d2_HandleTextInput (0x00474300, SIZE_MISMATCH) also references the caret globals and was not read for this machine.
- GOLD uses the Y offset global 0x5febac and the image global 0x5fe758 instead of the constants 7 and d2_ExtraSymbolsResourceId + 8 (C text only).
