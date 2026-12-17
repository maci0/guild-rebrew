# Stammbaum portrait click enable

Generated from [`data/ui/ui-d2-stammbaum-dialog-clickable.json`](../../data/ui/ui-d2-stammbaum-dialog-clickable.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Stammbaum dialog](ui-d2-stammbaum-dialog.md)

Decides during each Stammbaum rebuild which portrait frames accept clicks. The value is written to control field +0x5c of the frame element and depends only on the mode byte and, for the bottom row in the choose mode, on the record's word +0xa.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-stammbaum-dialog-clickable)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 2 |  |

Reviewed: a second reader compared every transition with the code.

![Stammbaum portrait click enable](../../svg/ui/ui-d2-stammbaum-dialog-clickable.svg)

```mermaid
stateDiagram-v2
    state "Not built" as s0
    state "Flags written" as s1
    [*] --> s0
    s0 --> s1: rebuild
    s1 --> s1: rebuild
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not built |  | initial | The tree was not drawn yet, so no frame has a permission. |  |
| Flags written |  | normal | Each row of portraits knows whether the player may click it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not built | rebuild |  | Flags written | First drawing: from the HUD every relative may be clicked, in the death cutscene only bottom row relatives above the threshold 10 (most likely an age limit, not confirmed). Middle row loop ends at the text call 0x005d1401, top row at 0x005d14c1, bottom row at 0x005d15ac. | `middle_row = ((mode & 1) && !(mode & 0xc)) \|\| (mode & 0x10) != 0`<br>`top_row = !(mode & 0xc)`<br>`bottom_row = ((mode & 1) && !(mode & 0xc)) \|\| ((mode & 2) && (mode & 8) && word_a > 10)` |  | `0x005d154b` |
| 1 | Flags written | rebuild |  | Flags written | Every later drawing applies the same rule again. | `middle_row = ((mode & 1) && !(mode & 0xc)) \|\| (mode & 0x10) != 0`<br>`top_row = !(mode & 0xc)`<br>`bottom_row = ((mode & 1) && !(mode & 0xc)) \|\| ((mode & 2) && (mode & 8) && word_a > 10)` |  | `0x005d154b` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `rebuild` | Tree rebuild | The tree is drawn again and every portrait frame gets its click permission. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 17 | 0..31 | Mode flag byte of the dialog. |
| `word_a` | input | int | 20 | 0..99 | Word +0xa of the bottom row record's entity slot. |
| `top_row` | output | bool | 0 |  | Top row frames (records +0x60 and +0x64) are clickable. |
| `middle_row` | output | bool | 0 |  | Middle row list frames are clickable. |
| `bottom_row` | output | bool | 0 |  | A bottom row frame is clickable. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunStammbaumDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005d0660` | [`d2_RunStammbaumDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunStammbaumDialog.c) |

## Notes

- Read from the GOLDTL decompile. With mode 0x11 every frame is clickable. With mode 0xa only bottom row records with word +0xa above 10 are clickable.
- The GOLDTL listing has three +0x5c writes, one in each name text loop at the end of the rebuild: 0x005d13c4 for the six middle row entries, 0x005d1484 for the two top row entries, 0x005d157d for the five bottom row entries. Each write goes to the frame handle stored beside every non-empty entry. The person is middle entry 2 (id stored at 0x005d07a7, frame handle at 0x005d0acf) and the partner middle entry 3 (0x005d07dd, 0x005d0b8b), so their frames follow middle_row as well.
