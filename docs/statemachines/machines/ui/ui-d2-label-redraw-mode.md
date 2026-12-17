# Label first draw mode

Generated from [`data/ui/ui-d2-label-redraw-mode.json`](../../data/ui/ui-d2-label-redraw-mode.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md) / [UI control drawing by kind](ui-d2-render-element-kinds.md)

A text label has a mode value: 0 or less hides it, 2 marks a label that was just created or changed, 1 a label that was already drawn once. The renderer turns 2 into 1 when it draws the label.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-label-redraw-mode)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 3 | `control->mode` |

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
- The hidden modes (0 or less) are set by other code and are not modeled here. What else reads the fresh mark was not traced.
