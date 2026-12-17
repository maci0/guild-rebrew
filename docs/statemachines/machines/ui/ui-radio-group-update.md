# Radio group selection update

Generated from [`data/ui/ui-radio-group-update.json`](../../data/ui/ui-radio-group-update.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Per frame update of one radio group (a list of up to 32 control ids with one selected index). The selection follows the hovered control while the mouse moves, steps with the arrow keys or the mouse wheel, and Enter presses the selected control. A static flag remembers whether the mouse or the keyboard moved the selection last.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-radio-group-update)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 7 | 18 | `d2_RadioGroupCursorInit` |

Reviewed: a second reader compared every transition with the code.

![Radio group selection update](../../svg/ui/ui-radio-group-update.svg)

```mermaid
stateDiagram-v2
    state "0 Keyboard or settled" as s0
    state "1 Mouse steering" as s1
    state "Hover scan" as s2
    state "Key and wheel step" as s3
    state "Apply selection" as s4
    state "Enter test" as s5
    state "Return" as s6
    [*] --> s1
    s0 --> s2: frame [count ＞ 0 && moved]
    s0 --> s3: frame [count ＞ 0]
    s1 --> s2: frame [count ＞ 0]
    s2 --> s3: [fieldSelected]
    s2 --> s3: [hover ≥ 0 && hover ＜ count && (!clickOnly || c…]
    s2 --> s3
    s3 --> s4: [key == 0xc8 || (wheelDown && wheelFree)]
    s3 --> s4: [key == 0xd0 || (wheelUp && wheelFree)]
    s3 --> s4
    s4 --> s6: [cur == -1 && sel != -1]
    s4 --> s6: [cur == -1]
    s4 --> s5: [cur != sel || !mouseFlag]
    s4 --> s5
    s5 --> s6: [key == 0x1c && isTextButton]
    s5 --> s6: [key == 0x1c]
    s5 --> s6
    s6 --> s1: [mouseFlag]
    s6 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Keyboard or settled | `0` | normal | d2_RadioGroupCursorInit is 0. d2_SelectRadioGroup is repeated on every call. |  |
| 1 Mouse steering | `1` | initial | d2_RadioGroupCursorInit is 1. The hover scan runs on every call until the hovered index equals the stored selection. |  |
| Hover scan |  | choice | Loop over the group ids at 0x4696a7. |  |
| Key and wheel step |  | choice | Tests at 0x4696e4. |  |
| Apply selection |  | choice | Tests at 0x4697aa. |  |
| Enter test |  | choice | Test at 0x4697e6. |  |
| Return |  | choice | End of the call: the flag value picks the resting state. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Keyboard or settled | frame | `count > 0 && moved` | Hover scan | The cursor left the saved position: switch to mouse steering. | `cur = sel`<br>`mouseFlag = 1` |  | `0x00469688` |
| 1 | 0 Keyboard or settled | frame | `count > 0` | Key and wheel step | Cursor unchanged: skip the hover scan. | `cur = sel` |  | `0x00469686` |
| 2 | 1 Mouse steering | frame | `count > 0` | Hover scan | Mouse steering is active: run the hover scan again. | `cur = sel` |  | `0x00469668` |
| 3 | Hover scan | automatic | `fieldSelected` | Key and wheel step | A selected field blocks the scan. The flag stays 1. |  |  | `0x00469699` |
| 4 | Hover scan | automatic | `hover >= 0 && hover < count && (!clickOnly \|\| clicked) && hover != sel` | Key and wheel step | The hovered control is another group member: it becomes the candidate. | `cur = hover` |  | `0x004696cc` |
| 5 | Hover scan | automatic |  | Key and wheel step | The candidate equals the stored selection: mouse steering ends. | `mouseFlag = 0` |  | `0x004696da` |
| 6 | Key and wheel step | automatic | `key == 0xc8 \|\| (wheelDown && wheelFree)` | Apply selection | Up or wheel down: previous entry, wrapping to the last. The cursor position is saved. When the wheel caused it the cursor warps to the center of the new control. | `cur = cur - 1`<br>`mouseFlag = 0`<br>`cur = (cur < 0 ? count - 1 : cur) % count` | `io_SetMouseCursorPos` | `0x00469722` |
| 7 | Key and wheel step | automatic | `key == 0xd0 \|\| (wheelUp && wheelFree)` | Apply selection | Down or wheel up: next entry, wrapping to the first. | `cur = cur + 1`<br>`mouseFlag = 0`<br>`cur = (cur < 0 ? count - 1 : cur) % count` | `io_SetMouseCursorPos` | `0x0046971f` |
| 8 | Key and wheel step | automatic |  | Apply selection | No step key and no usable wheel input. |  |  | `0x004697aa` |
| 9 | Apply selection | automatic | `cur == -1 && sel != -1` | Return | Nothing selected any more: clear all group controls. | `sel = -1`<br>`selectCalls++` | `d2_SelectRadioGroup` | `0x0046986b` |
| 10 | Apply selection | automatic | `cur == -1` | Return | Nothing is selected and nothing was selected before. |  |  | `0x00469869` |
| 11 | Apply selection | automatic | `cur != sel \|\| !mouseFlag` | Enter test | New index, or keyboard mode: write the selection to the controls. | `cur = (cur < 0 ? count - 1 : cur) % count`<br>`sel = cur`<br>`selectCalls++` | `d2_SelectRadioGroup` | `0x004697dc` |
| 12 | Apply selection | automatic |  | Enter test | Mouse mode and unchanged index: no write. |  |  | `0x004697da` |
| 13 | Enter test | automatic | `key == 0x1c && isTextButton` | Return | Enter on a text button. d2_CurrentElementId becomes the selected control id. Action 1 when bit 0x10 of +0x1d0 is set, else 2. | `pressed = 1`<br>`key = 0`<br>`dialogAction = buttonFlag10 ? 1 : 2` |  | `0x00469839` |
| 14 | Enter test | automatic | `key == 0x1c` | Return | Enter on any other control: the action is the control's +0x08 field. | `pressed = 1`<br>`key = 0`<br>`dialogAction = controlValue` |  | `0x00469854` |
| 15 | Enter test | automatic |  | Return | The last key is not Enter: return. |  |  | `0x004697ed` |
| 16 | Return | automatic | `mouseFlag` | 1 Mouse steering | The flag is 1: stay in mouse steering. |  |  | `0x00469876` |
| 17 | Return | automatic |  | 0 Keyboard or settled | The flag is 0: keyboard or settled. |  |  | `0x00469876` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d2_UpdateRadioGroup(group) | One call from a dialog frame loop. Set the input variables first. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | input | int | 3 | 0..32 | g_102cbc4[group].count (group +0x04). A group with count <= 0 is skipped. |
| `moved` | input | bool | 0 |  | The cursor (io_ActiveCursorX/Y, 0x14ce8c0 and 0x14ce8c2) differs from the saved position d2_RadioGroupLastMouseX/Y (0x6b8af8, 0x6b8afc). |
| `hover` | input | int | -1 | -1..31 | Index inside the group of the control that equals d2_CurrentElementId (0x67d370), or -1 when the hovered control is not in the group. |
| `clickOnly` | input | bool | 0 |  | Bit 0 of the group flags (group +0x00). When set, hovering selects only while io_LeftButtonClicked (0x14ce8cc) is nonzero. |
| `clicked` | input | bool | 0 |  | io_LeftButtonClicked (0x14ce8cc). |
| `fieldSelected` | input | bool | 0 |  | tp_d2_SelectedControl (0x7725d0) is nonzero: a text or value field owns the input, so the hover scan is skipped. |
| `key` | input | int | 0 | 0 = none, 28 = 0x1C Enter, 200 = 0xC8 Up, 208 = 0xD0 Down | io_LastKeyScancode (0x14cf950). |
| `wheelDown` | input | bool | 0 |  | io_MouseWheelDown (0x14ce904). Steps the selection back by one. |
| `wheelUp` | input | bool | 0 |  | io_MouseWheelUp (0x14ce900). Steps the selection forward by one. |
| `wheelFree` | input | bool | 1 |  | d2_HoverWheelWindow (0x67d38c) equals -1: no scrollable window under the cursor claims the wheel. |
| `isTextButton` | input | bool | 1 |  | The selected control has kind 9 (d2_CONTROL_TEXT_BUTTON, control +0x20). |
| `buttonFlag10` | input | bool | 0 |  | Bit 0x10 of the selected control's byte +0x1d0. |
| `controlValue` | input | int | 2 |  | Field +0x08 of the selected control. Used as the dialog action for controls that are not text buttons. |
| `mouseFlag` | internal | bool | 1 |  | d2_RadioGroupCursorInit (0x67d3d0). 1 while the mouse is steering the selection. |
| `cur` | internal | int | 0 |  | Working copy of the selected index during one call. |
| `sel` | output | int | 0 | -1..31 | g_102cbc4[group].sel (group +0x08). -1 means nothing is selected. |
| `selectCalls` | output | int | 0 |  | Number of d2_SelectRadioGroup calls. Each call sets value 1 on the selected control and 0 on all others. |
| `dialogAction` | output | int | 0 |  | d2_DialogButtonAction (0x100f1dc) written by Enter. |
| `pressed` | output | bool | 0 |  | io_LeftButtonPressed (0x14ce8d8) set to 1 by Enter, so the frame loop treats Enter as a click on the selected control. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateRadioGroup` | native disassembly | RELOC | GOLDTL `0x00469630` | [`d2_UpdateRadioGroup.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateRadioGroup.c) |
| `d2_SelectRadioGroup` | C source | RELOC | GOLDTL `0x004695a0` | [`d2_SelectRadioGroup.c`](../../../../src/Develop/Units/d2.v1/d2_SelectRadioGroup.c) |

## Notes

- The C body has status SIZE_MISMATCH in GOLDTL, GOLDDETL and GOLD. All transitions were read from the GOLDTL bytes at 0x00469630 and agree with the C text.
- d2_RadioGroupCursorInit (0x67d3d0, .data) holds 1 in the GOLDTL image, so the first call after start runs the hover scan. The model starts in mouse with mouseFlag 1.
- The flag and the saved cursor position are single globals shared by all radio groups, not per group fields.
- GOLD (0x0046c6b0): the Enter branch is reversed for kind 9. It writes d2_DialogButtonAction = (flags byte +0x1c0 & 0x10) >> 4 for kind 9 and the +0x08 value for every other kind. Checked in the GOLD listing at 0x0046c93d to 0x0046c9af: Enter (scancode 0x1c) sets the click flag 0x1467398, clears the key byte, stores the selected id in 0x5fe710, then tests kind +0x18 == 9 and writes the masked +0x1c0 bit or +0x08 to 0xf8a668.
- A group record is 0x8c bytes: flags, count, sel, then 32 ids (0x102cbc0 base in GOLDTL).
