# UI control drawing by kind

Generated from [`data/ui/ui-d2-render-element-kinds.json`](../../data/ui/ui-d2-render-element-kinds.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

The frame renderer of the 2D UI draws every control with the routine for its kind: pictures, animations, picture buttons, text buttons, window frames, input fields, labels, gauges and raw bitmaps. After all controls it draws the tooltip, the slider popup and the mouse cursor.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-render-element-kinds)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 11 | 20 |  |

Reviewed: a second reader compared every transition with the code.

![UI control drawing by kind](../../svg/ui/ui-d2-render-element-kinds.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Between controls" as s0
    state "Which kind of control?" as s1
    state "Picture" as s2
    state "Animation" as s3
    state "Picture button" as s4
    state "Text button" as s5
    state "Window frame" as s6
    state "Input field" as s7
    state "Text label" as s8
    state "Value gauge" as s9
    state "Raw bitmap" as s10
    [*] --> s0
    s0 --> s1: element
    s1 --> s2: [kind == 1]
    s2 --> s0
    s1 --> s3: [kind == 4]
    s3 --> s0
    s1 --> s4: [kind == 5 || kind == 8]
    s4 --> s0
    s1 --> s5: [kind == 9]
    s5 --> s0
    s1 --> s6: [kind == 0x40]
    s6 --> s0
    s1 --> s7: [kind == 0x41]
    s7 --> s0
    s1 --> s8: [kind == 0x43]
    s8 --> s0
    s1 --> s9: [kind == 0x45]
    s9 --> s0
    s1 --> s10: [kind == 0x47]
    s10 --> s0
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between controls |  | initial | The renderer walks all controls in z order, back to front. Each control that is in use (+0x04), not hidden (+0x48) and whose owner (+0x50) does not suppress drawing (+0x198) is handed to its draw routine. |  |
| Which kind of control? |  | choice | The clip rectangle is set to the control's rectangle cut down by the rectangles of all enclosing windows. A pending tooltip of a previous window group is drawn first. The control kind selects the draw routine through a jump table. |  |
| Picture |  | normal | Kind 1: a picture. It is drawn normal, highlighted, dimmed or scaled depending on the control's mode and flags. |  |
| Animation |  | normal | Kind 4: an animated picture. The animation slot draws its current frame. |  |
| Picture button |  | normal | Kinds 5 and 8: a button made of a picture with an optional caption. With flag mask 1 in +0x1d0 it is drawn highlighted while the mouse is over it or its +0x38 value is set (0x0046a583..0x0046a5a9), dimmed while disabled, and with a dimmed fill and a percent label while its progress value (+0x1f4) is nonzero. A button under the mouse with tooltip text registers its tooltip. |  |
| Text button |  | normal | Kind 9: a framed button with a text label. |  |
| Window frame |  | normal | Kind 0x40: a window background and border. It is skipped while its mode is 0 or less (hidden). |  |
| Input field |  | normal | Kind 0x41: an edit field with its text and cursor. |  |
| Text label |  | normal | Kind 0x43: a text label drawn with word wrap in its own font. Hidden labels (mode 0 or less, or field +0x78 set) are skipped. | [Label first draw mode](ui-d2-label-redraw-mode.md) |
| Value gauge |  | normal | Kind 0x45: a slider or bar. While it is drawn the surface clip starts at its own left and top bound and is limited by the size of its parent window; afterwards the clip is reset to the full screen. |  |
| Raw bitmap |  | normal | Kind 0x47: a picture from raw pixels, such as a savegame preview. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between controls | element |  | Which kind of control? | The next control in z order is due for drawing. |  | `d2_SetClipRect` | `0x0046a110` |
| 1 | Which kind of control? | automatic | `kind == 1` | Picture | The control is of this kind, so the picture routine draws it. |  | `d2_GetResourceData` `d2_DrawSpriteFromSet` `d2_DrawHighlightSprite` `d2_DrawDimmedSpriteFrame` `d2_DrawScaledSpriteQuad` | `0x0046a380` |
| 2 | Picture | automatic |  | Between controls | The picture is on the screen surface. The renderer goes on to the next control. |  |  | `0x0046aaac` |
| 3 | Which kind of control? | automatic | `kind == 4` | Animation | The control is of this kind, so the animation routine draws it. |  | `d2_DrawAnimationSlot` | `0x0046a514` |
| 4 | Animation | automatic |  | Between controls | The animation is on the screen surface. The renderer goes on to the next control. |  |  | `0x0046aaac` |
| 5 | Which kind of control? | automatic | `kind == 5 \|\| kind == 8` | Picture button | The control is of this kind, so the picture button routine draws it. |  | `d2_GetResourceData` `d2_DrawSpriteFromSet` `d2_DrawScaledSpriteQuad` `d2_DrawHighlightSprite` `d2_DrawDimmedSpriteFrame` `d2_SetClipRect` `d2_SelectFont` `d2_GetElementResourceSize` `d2_DrawWordWrappedText` | `0x0046a52b` |
| 6 | Picture button | automatic |  | Between controls | The picture button is on the screen surface. The renderer goes on to the next control. |  |  | `0x0046aaac` |
| 7 | Which kind of control? | automatic | `kind == 9` | Text button | The control is of this kind, so the text button routine draws it. |  | `d2_DrawTextButton` | `0x0046aa7c` |
| 8 | Text button | automatic |  | Between controls | The text button is on the screen surface. The renderer goes on to the next control. |  |  | `0x0046aaac` |
| 9 | Which kind of control? | automatic | `kind == 0x40` | Window frame | The control is of this kind, so the window frame routine draws it. |  | `d2_DrawWindow` | `0x0046a8fa` |
| 10 | Window frame | automatic |  | Between controls | The window frame is on the screen surface. The renderer goes on to the next control. |  |  | `0x0046aaac` |
| 11 | Which kind of control? | automatic | `kind == 0x41` | Input field | The control is of this kind, so the input field routine draws it. |  | `d2_DrawField` | `0x0046a91d` |
| 12 | Input field | automatic |  | Between controls | The input field is on the screen surface. The renderer goes on to the next control. |  |  | `0x0046aaac` |
| 13 | Which kind of control? | automatic | `kind == 0x43` | Text label | The control is of this kind, so the text label routine draws it. |  | `d2_SelectFont` `d2_DrawWordWrappedText` | `0x0046a935` |
| 14 | Text label | automatic |  | Between controls | The text label is on the screen surface. The renderer goes on to the next control. |  |  | `0x0046aaac` |
| 15 | Which kind of control? | automatic | `kind == 0x45` | Value gauge | The control is of this kind, so the value gauge routine draws it. |  | `d2_SetSurfaceClipRect` `d2_DrawValueGauge` | `0x0046aa26` |
| 16 | Value gauge | automatic |  | Between controls | The value gauge is on the screen surface. The renderer goes on to the next control. |  |  | `0x0046aaac` |
| 17 | Which kind of control? | automatic | `kind == 0x47` | Raw bitmap | The control is of this kind, so the raw bitmap routine draws it. |  | `d2_DrawBitmapElement` | `0x0046aa8d` |
| 18 | Raw bitmap | automatic |  | Between controls | The raw bitmap is on the screen surface. The renderer goes on to the next control. |  |  | `0x0046aaac` |
| 19 | Which kind of control? | automatic |  | Between controls | Unknown kinds draw nothing. The renderer goes on to the next control. |  |  | `0x0046aaac` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `element` | Next control in z order | The loop in d2_RenderAllElements reaches a control that must be drawn. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 1 | 1 = picture, 4 = animation, 5 = picture button, 8 = picture button, 9 = text button, 64 = 0x40 window, 65 = 0x41 input field, 67 = 0x43 label, 69 = 0x45 value gauge, 71 = 0x47 raw bitmap | Control kind (control field +0x20 in GOLDTL). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RenderAllElements` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0046a110` | [`d2_RenderAllElements.c`](../../../../src/Develop/Units/d2.v1/d2_RenderAllElements.c) |
| `d2_RenderFormToTextures` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00471490` | [`d2_RenderFormToTextures.c`](../../../../src/Develop/Units/d2.v1/d2_RenderFormToTextures.c) |

## Sub-machines

- [Full screen backdrop picture](ui-d2-backdrop-resource.md): One full screen backdrop picture (main menu, loading screen, credits, lobby, round summary) drawn behind all GUI elements. Setting a backdrop releases the previous one and takes a reference on the new resource; clearing the screen drops it.
- [Label first draw mode](ui-d2-label-redraw-mode.md): A text label has a mode value: 0 or less hides it, 2 marks a label that was just created or changed, 1 a label that was already drawn once. The renderer turns 2 into 1 when it draws the label.

## Findings

Native code differs from the recovered C source here.

- d2_RenderAllElements.c:710-717 (kinds 5 and 8) sets +0x3c to 0 when the control is not under the mouse and +0x38 is set, otherwise 1; native GOLDTL 0x0046a583..0x0046a5a9 sets it to 1 when the control is under the mouse or +0x38 is set and to 0 only when neither holds (both only with flag mask 1 in +0x1d0).

## Notes

- Read from GOLDTL native code (status SIZE_MISMATCH). The switch at 0x0046a37x subtracts 1 from the kind, compares with 0x46 and uses the byte table at 0x0046abe4 and the jump table at 0x0046abbc. All ten case targets were decoded from those tables and match the C switch.
- The whole GOLDTL listing 0x0046a110 to 0x0046abb9 was read. Before the loop the frame clears the whole render target when the argument is nonzero, otherwise only the bars above and below the game area (0x0046a168 to 0x0046a1ec). GOLDTL keeps no dirty rectangle list; only the GOLD branch of the C body calls d2_AddDirtyRect. Apart from the finding, the cases agree with the C body.
- d2_RenderFormToTextures (0x00471490) draws one form into book page textures with the same kind switch (tables 0x004719e0 and 0x004719c4): kinds 1, 4, 5/8, 0x41, 0x43 and 0x45 are handled, text buttons and bitmaps are not. Kind 0x40 is not in that switch, but each window of the form is drawn with d2_DrawWindow (0x00471575) before its controls, once per 256 pixel texture strip.
