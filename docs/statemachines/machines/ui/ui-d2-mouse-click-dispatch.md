# Per frame mouse click dispatch

Generated from [`data/ui/ui-d2-mouse-click-dispatch.json`](../../data/ui/ui-d2-mouse-click-dispatch.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Once per frame the UI turns the mouse state into the values every dialog loop reads. A left click on a clickable control publishes that control's action code in d2_DialogButtonAction, flips toggle controls and switches radio groups. A frame without a click resets the action to -1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-mouse-click-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 4 | 9 | `d2_DialogButtonAction` |

Reviewed: a second reader compared every transition with the code.

![Per frame mouse click dispatch](../../svg/ui/ui-d2-mouse-click-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Between frames" as s0
    state "What is under the cursor?" as s1
    state "Button activated" as s2
    state "Radio group check" as s3
    [*] --> s0
    s0 --> s1: frame
    s1 --> s0: [!click]
    s1 --> s0: [hit_code == -1]
    s1 --> s0: [!(clickable || toggle) || kind == 0x45]
    s1 --> s2
    s2 --> s3: [toggle]
    s2 --> s3
    s3 --> s0: [in_radio_group]
    s3 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between frames |  | initial | The dialog code reads the published values. d2_CurrentElementId names the control under the cursor. |  |
| What is under the cursor? |  | choice | The hit test found the control and window under the cursor. Hover state and wheel scrolling are already updated. |  |
| Button activated |  | choice | The control's action code is published and io_MessageBoxClickPending is set to 1. A control without a form record sets the active form id (0x100f884) to -1; one whose form record has +0x19c set and +0x198 clear sets it to that form's id; otherwise the id is kept (0x00474f84..0x00474fa9). |  |
| Radio group check |  | choice | If the control belongs to a radio group, the group must show exactly this entry as selected. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between frames | frame |  | What is under the cursor? | A new frame starts. The cursor position is tested against all controls and the child index inside the hit window is looked up. |  | `d2_HitTestGui` `d2_UpdateSelectedControl` `d2_UpdateMouseHoverAndScroll` | `0x00474e80` |
| 1 | What is under the cursor? | automatic | `!click` | Between frames | No click this frame. Dialog loops see 'no button pressed' and the pressed control is forgotten. | `action = -1` |  | `0x004750fc` |
| 2 | What is under the cursor? | automatic | `hit_code == -1` | Between frames | The player clicked on empty screen. The action value of the previous frame is left as it is. |  |  | `0x00474f3e` |
| 3 | What is under the cursor? | automatic | `!(clickable \|\| toggle) \|\| kind == 0x45` | Between frames | The player clicked a control that is not a button, such as a label or a gauge. No action is published. |  |  | `0x00474f63` |
| 4 | What is under the cursor? | automatic |  | Button activated | The player clicked a button. Its action code becomes visible to the dialog loop for this frame. | `action = hit_code` |  | `0x00474f78` |
| 5 | Button activated | automatic | `toggle` | Radio group check | A check box flips between on and off and the click sound plays. | `checked = !checked` | `sb_PlayVoice` | `0x00474fc7` |
| 6 | Button activated | automatic |  | Radio group check | A plain button plays the left click sound MausclickLinks_s_01; a control whose action code is 1 plays MausclickRechts_s_01 instead (0x00474ff4). |  | `sb_PlayVoice` | `0x00474ff4` |
| 7 | Radio group check | automatic | `in_radio_group` | Between frames | The clicked entry becomes the selected one of its radio group and all other entries of the group are switched off. |  | `d2_SetElementValue` | `0x0047506e` |
| 8 | Radio group check | automatic |  | Between frames | The control is in no radio group. The child index of the pressed control is stored and the frame continues. |  |  | `0x004750d4` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d2_ProcessMouseInput() | Called once per frame before the dialog code runs. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `click` | input | bool | 0 |  | io_LeftButtonPressed (0x14ce8d8): the left button went down this frame. |
| `hit_code` | input | int | -1 | -1..255 | Result of d2_HitTestGui for the cursor position. -1 means no control is under the cursor. |
| `clickable` | input | bool | 0 |  | Control field +0x5c is nonzero: a plain button. |
| `toggle` | input | bool | 0 |  | Control field +0x58 is nonzero: a check box style control. |
| `kind` | input | int | 1 | 0..255 | Control kind. Kind 0x45 (value gauge) never produces a click action here. |
| `in_radio_group` | input | bool | 0 |  | The control id is a member of one of the eight radio groups. |
| `action` | output | int | -1 | -1..255 | d2_DialogButtonAction (0x100f1dc). -1 means no button was pressed this frame. |
| `checked` | output | bool | 0 |  | Toggle state of the clicked control (+0x38, copied to +0x3c). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ProcessMouseInput` | native disassembly | RELOC | GOLDTL `0x00474e80` | [`d2_ProcessMouseInput.c`](../../../../src/Develop/Units/d2.v1/d2_ProcessMouseInput.c) |

## Notes

- Read from GOLDTL native code (status SIZE_MISMATCH) to the end at 0x00475214. It matches the C body. Transitions without a known instruction address cite the matching C line.
- After the click handling the function also scans 32 hot rectangles for hover and press (lines 245-257) and moves the scrollbar thumb of a window with flag 0x20 while the left button is held (lines 258-271). Both were read natively: rectangle loop up to 0x100f504 with the click test of 0x14ce8d8 (0x00475133..0x00475170), held button 0x14ce8d0 and window flag 0x20 at 0x00475188..0x004751a2, thumb position and line stores at 0x004751d0..0x004751f9, d2_WindowScrollChangedNoop at 0x00475207 when the position changed. They match the C body.
- The control offsets given are the GOLDTL ones (+0x58, +0x5c, +0x38, +0x3c). GOLD uses +0x48, +0x4c, +0x28.
