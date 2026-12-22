# Set element value dispatcher

Generated from [`data/ui/ui-d2-set-element-value.json`](../../data/ui/ui-d2-set-element-value.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Routes a variadic value write by control kind and edit flags: text edit, numeric edit with optional step rounding, number control (kind 0x45) or a plain two state element.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-set-element-value)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 7 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Set element value dispatcher](../../svg/ui/ui-d2-set-element-value.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Classify control" as s0
    state "Edit text copied" as s1
    state "Numeric edit∶ min, max, value stored" as s2
    state "Numeric edit rounded to step" as s3
    state "Kind 0x45∶ three values (four with bit 0x10) stored" as s4
    state "State byte written twice" as s5
    state "Nothing written" as s6
    state "any state" as any_state
    [*] --> s0
    any_state --> s6: set [!idOk]
    any_state --> s1: set [kind == 0x41 && (editFlags & 1) != 0]
    any_state --> s3: set [kind == 0x41 && (editFlags & 2) != 0 && (editFl…]
    any_state --> s2: set [kind == 0x41 && (editFlags & 2) != 0]
    any_state --> s4: set [kind == 0x45]
    any_state --> s5: set [dirty]
    any_state --> s6: set
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Classify control |  | initial | A dialog wants to put a value into one of its controls. |  |
| Edit text copied |  | normal | Rejected when the text is longer than 0xfe. |  |
| Numeric edit: min, max, value stored |  | normal | A number input field received its range and its current value. |  |
| Numeric edit rounded to step |  | normal | Range and value are aligned to d2_GetValueStep; more than 0x19 steps clamps the maximum to step * 25; the value is raised to the minimum unless it is -1 and flag 0x40 is set. |  |
| Kind 0x45: three values (four with bit 0x10) stored |  | normal | A slider or gauge control received minimum, maximum and current value. A control with flag 0x10 in the byte at number offset + 8 also takes a fourth value, stored at number offset + 0x10. |  |
| State byte written twice |  | normal | A simple on/off style element received its new state. |  |
| Nothing written |  | normal | The control cannot take a value, so nothing changes. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | set | `!idOk` | Nothing written | The control handle is invalid, so the write is dropped. | `path = 0` |  | `d2_SetElementValue.c:43` |
| 1 | any state | set | `kind == 0x41 && (editFlags & 1) != 0` | Edit text copied | The control is a text field and receives the new string. | `path = 1` |  | `d2_SetElementValue.c:50` |
| 2 | any state | set | `kind == 0x41 && (editFlags & 2) != 0 && (editFlags & 0x80) != 0` | Numeric edit rounded to step | The control is a number field that only allows multiples of a step, so the range and value are rounded to that step. | `path = 3` | `d2_GetValueStep` | `d2_SetElementValue.c:69` |
| 3 | any state | set | `kind == 0x41 && (editFlags & 2) != 0` | Numeric edit: min, max, value stored | The control is a plain number field and receives range and value. | `path = 2` |  | `d2_SetElementValue.c:60` |
| 4 | any state | set | `kind == 0x45` | Kind 0x45: three values (four with bit 0x10) stored | The control is a slider or gauge and receives range and value. | `path = 4` |  | `d2_SetElementValue.c:89` |
| 5 | any state | set | `dirty` | State byte written twice | Any other element that tracks a state gets that state byte. | `path = 5` |  | `d2_SetElementValue.c:101` |
| 6 | any state | set |  | Nothing written | The element holds no value at all. | `path = 0` |  | `d2_SetElementValue.c:101` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set` | d2_SetElementValue(id, ...) | Dialog code calls d2_SetElementValue for a control. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `idOk` | input | bool | 1 |  | id is not -1 and not above the pool limit. |
| `kind` | input | int | 65 | 0 = other, 0x41 = edit field, 0x45 = number control | Control kind. |
| `editFlags` | input | int | 2 |  | Flag word at +0x28 of the edit data. 1 text, 2 numeric, 0x40 allow -1, 0x80 stepped. |
| `dirty` | input | bool | 1 |  | One of the two words at the dirty offset is nonzero. |
| `path` | output | int | 0 |  | 1 text, 2 numeric, 3 stepped numeric, 4 number control, 5 state byte. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_SetElementValue` | C source | RELOC | GOLDTL `0x00472380` | [`d2_SetElementValue.c`](../../../../src/Develop/Units/d2.v1/d2_SetElementValue.c) |
| `d2_SetElementFont` | C source | RELOC | GOLDTL `0x00472900` | [`d2_SetElementFont.c`](../../../../src/Develop/Units/d2.v1/d2_SetElementFont.c) |

## Notes

- d2_SetElementFont is the same kind of write for the font: it stores the font on the control and, for kind 0x40 and 0x41, also in the kind specific side table.
- GOLD is 390 bytes, GOLDTL and GOLDDETL 389.
