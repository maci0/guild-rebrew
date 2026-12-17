# Dialog button action latch

Generated from [`data/ui/ui-dialog-button-action.json`](../../data/ui/ui-dialog-button-action.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

d2_DialogButtonAction holds the action code of the control clicked in the current frame. d2_ProcessMouseInput rewrites it once per frame: -1 when the left button was not pressed, the hit test code when a clickable control was pressed. Dialog bodies compare it with -1, 0, 1 or 2.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-dialog-button-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 4 | `d2_DialogButtonAction` |

Not yet reviewed by a second reader.

![Dialog button action latch](../../svg/ui/ui-dialog-button-action.svg)

```mermaid
stateDiagram-v2
    state "-1 No action" as s0
    state "Action code latched" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: frame-no-click
    any_state --> s1: frame-click [hit_action != -1 && clickable]
    s0 --> s0: frame-click
    s1 --> s1: frame-click
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| -1 No action | `-1` | initial | No button was clicked in this frame. Dialog bodies that test for -1 do nothing. |  |
| Action code latched |  | normal | Holds for this frame. Radio group members are updated and d2_MousePressedChildId is set. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | frame-no-click |  | -1 No action | Also clears tp_d2_HoveredControl and sets d2_MousePressedChildId to -1. | `action = -1`<br>`sound = 0` |  | `0x004750fc` |
| 1 | any state | frame-click | `hit_action != -1 && clickable` | Action code latched | The player clicked a button or other control, and the open dialog can react to it in this frame. io_MessageBoxClickPending is set to 1. If the control is in one of the 8 radio groups, every member is set to 0 except the clicked one. | `action = hit_action`<br>`toggled += is_toggle`<br>`sound = is_toggle ? 1 : (hit_action == 1 ? 2 : 1)` | `sb_PlayVoice` `d2_SetElementValue` | `0x00474f78` |
| 2 | -1 No action | frame-click |  | -1 No action | No control hit, or the control is not clickable. The value is left as it was. |  |  | `0x00474f3e` |
| 3 | Action code latched | frame-click |  | Action code latched | Not clickable: the previous code stays until a frame without a press. |  |  | `0x00474f6d` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame-no-click` | Frame without left button press | A frame in which the player did not press the left mouse button. |
| `frame-click` | Frame with left button press | A frame in which the player pressed the left mouse button somewhere on screen. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hit_action` | input | int | 2 |  | d2_HitTestGui result (d2_HoveredControlId). -1 means nothing hit. |
| `clickable` | input | bool | 1 |  | Control field +0x58 or +0x5c is set and the kind is not 0x45. |
| `is_toggle` | input | bool | 0 |  | Control field +0x58 is set: the click flips the control value. |
| `action` | output | int | -1 |  | d2_DialogButtonAction. |
| `toggled` | output | int | 0 |  | Number of value flips applied to the control (+0x38 ^= 1). |
| `sound` | output | int | 0 | 0 = none, 1 = MausclickLinks_s_01, 2 = alternate sample | Sample played by sb_PlayVoice. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ProcessMouseInput` | native disassembly | RELOC | GOLDTL `0x00474e80` | [`d2_ProcessMouseInput.c`](../../../../src/Develop/Units/d2.v1/d2_ProcessMouseInput.c) |

## Notes

- The C body is SIZE_MISMATCH in all three editions. States and transitions were read from the GOLDTL listing at 0x00474e80.
- d2_UpdateRadioGroup also writes d2_DialogButtonAction when Enter presses the selected radio control. That path belongs to ui-radio-group-update.
- GOLD (d2_ProcessMouseInput 0x004784b0, SIZE_MISMATCH) was read: it uses 0x2ec byte controls, takes the hit code from d2_HitTestGui, treats a control as clickable when +0x48 or +0x4c is nonzero and the kind at +0x18 is not 0x45 (0x0047856e to 0x00478584), then stores the code in d2_DialogButtonAction (0xf8a668) and sets io_MessageBoxClickPending (0x6310bc) to 1. A toggle (+0x48) flips +0x28, copies it to +0x2c and plays MausclickLinks_s_01; otherwise code 1 plays MausclickRechts_s_01 and other codes MausclickLinks_s_01. The 8 radio groups (stride 0x8c) are updated as in GOLDTL, and without a press the global is set to -1 (0x0047871a). The same transitions hold.
