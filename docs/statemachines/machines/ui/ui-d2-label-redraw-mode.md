# Label first draw mode

Generated from [`data/ui/ui-d2-label-redraw-mode.json`](../../data/ui/ui-d2-label-redraw-mode.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md) / [UI control drawing by kind](ui-d2-render-element-kinds.md)

A text label has a mode value: 0 or less hides it, 2 marks a label that was just created or changed, 1 a label that was already drawn once. The renderer turns 2 into 1 when it draws the label.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-label-redraw-mode)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 3 | `control->mode` |

Reviewed: a second reader compared every transition with the code.

![Label first draw mode](../../svg/ui/ui-d2-label-redraw-mode.svg)

```mermaid
stateDiagram-v2
    state "Fresh (2)" as s0
    state "Drawn (1)" as s1
    [*] --> s0
    s0 --> s1: draw [!suppressed]
    s0 --> s0: draw
    s1 --> s1: draw
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Fresh (2) | `2` | initial | The label was created or its text changed. It has not been on screen yet. |  |
| Drawn (1) | `1` | normal | The label has been drawn at least once with its current text. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Fresh (2) | draw | `!suppressed` | Drawn (1) | The label is drawn for the first time and is no longer marked as fresh. |  | `d2_SelectFont` `d2_DrawWordWrappedText` | `0x0046a999` |
| 1 | Fresh (2) | draw |  | Fresh (2) | The label is suppressed, so it is skipped and stays marked as fresh. |  |  | `0x0046a935` |
| 2 | Drawn (1) | draw |  | Drawn (1) | The label is drawn again, or skipped when suppressed. Its mode does not change. |  |  | `0x0046a935` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `draw` | Renderer reaches the label | The kind 0x43 case of d2_RenderAllElements runs for this control. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `suppressed` | input | bool | 0 |  | Control field +0x78 is nonzero. Such a label is not drawn. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RenderAllElements` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0046a110` | [`d2_RenderAllElements.c`](../../../../src/Develop/Units/d2.v1/d2_RenderAllElements.c) |

## Notes

- Native: cmp edi, 2 at 0x0046a994 and the store of 1 at 0x0046a999.
- The mode is control field +0x24 (D2_CONTROL_TL.mode). In the recovered C every create path sets it to 2 (d2_CreateElementCore, d2_CreateField, d2_AddWindowText, d2_CreateShowTxtElement, d2_CreateWindow, d2_OpenInputIcon) and only d2_RenderAllElements reads it: kinds 0x40 and 0x43 skip the control when it is 0 or less, kind 0x43 turns 2 into 1. The GOLD d2_DestroyGuiElement (0x0046e700, RELOC) zeroes the whole record, which gives mode 0. No C code writes a negative mode or sets 0 on a live control. A scan of all GOLDTL functions for stores to field +0x24 through registers loaded from d2_Controls (0x01015ea0, stride 0x2f4; linear register tracking) finds only stores of 2: d2_CreateField 0x00466e6d, d2_OpenInputIcon 0x0046741f, d2_CreateElementCore 0x00469a75, d2_CreateWindow 0x0046ebd9, d2_ShowTxt 0x0046fc13, d2_CreateShowTxtElement 0x0046fda0 and d2_AddWindowText 0x0046feff, besides the renderer's store of 1. So a live label is never hidden through its mode; mode 0 only comes from a cleared record.
