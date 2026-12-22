# Input field creation

Generated from [`data/ui/ui-d2-input-field-open.json`](../../data/ui/ui-d2-input-field-open.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Creates an edit field: finds a free slot in the 128 entry field table, fills in defaults and binds a control of kind 0x41 to it. The flags decide whether it is a number field sized to its digits, a short text field, or starts inactive.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-input-field-open)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 4 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![Input field creation](../../svg/ui/ui-d2-input-field-open.svg)

```mermaid
stateDiagram-v2
    state "No field" as s0
    state "Find a free slot" as s1
    state "Field created" as s2
    state "Table full" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s3: [free_slot ＞ 0x7f]
    s1 --> s2
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No field |  | initial | The field does not exist yet. |  |
| Find a free slot |  | choice | Slot 0 is never used. The search starts at slot 1. |  |
| Field created |  | final | The field has position, size, font and limits and its control draws in mode 2 (fresh, needs a first full draw). |  |
| Table full |  | final | No field was created. The caller gets -1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No field | enter |  | Find a free slot | The game looks for an unused entry in the field table. |  |  | `d2_OpenInputIcon.c:134` |
| 1 | Find a free slot | automatic | `free_slot > 0x7f` | Table full | All 127 usable slots are taken. An error message is reported. | `ret = -1` | `ReportClientMessage` | `d2_OpenInputIcon.c:141` |
| 2 | Find a free slot | automatic |  | Field created | The slot gets its defaults: three digits, step 1, default font, no default value. A number field is made as wide as its largest number. A new control is bound to the field. | `max = flag_text ? 0x20 : 999` | `d2_FindResourceByName` `d2_AllocateElement` `d2_MeasureTextWidth` | `d2_OpenInputIcon.c:195` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenInputIcon(x, y, w, h, flags) | A form or the markup renderer needs an edit field. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `free_slot` | input | int | 1 | 1..128 | First field slot from 1 on whose used flag is 0. |
| `flag_number` | input | bool | 0 |  | flags & 2: numeric field. The width is measured from the widest number. |
| `flag_text` | input | bool | 0 |  | flags & 1: text field. The maximum is the length 0x20 (32) instead of the value 999. |
| `flag_passive` | input | bool | 0 |  | flags & 0x30: control field +0x78 is set to 1 (the renderer skips labels with this field, exact meaning for fields unknown). |
| `max` | output | int | 999 |  | Largest value, or the text length for text fields. |
| `ret` | output | int | 0 |  | Return value: the control id, or -1 when the table is full. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenInputIcon` | C source | RELOC | GOLDTL `0x00467240` | [`d2_OpenInputIcon.c`](../../../../src/Develop/Units/d2.v1/d2_OpenInputIcon.c) |

## Notes

- Line numbers are for the GOLDTL body (lines 133-194).
