# Dependency diagram open

Generated from [`data/ui/ui-d2-dependency-diagram-open.json`](../../data/ui/ui-d2-dependency-diagram-open.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Opens the diagram that shows which goods or buildings are needed for another one. It loads and centers the form, writes the title, lets d2_BuildDependencyDiagram lay out the nodes and draws a line from every parent node to its child.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-dependency-diagram-open)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 4 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![Dependency diagram open](../../svg/ui/ui-d2-dependency-diagram-open.svg)

```mermaid
stateDiagram-v2
    state "Not shown" as s0
    state "Lay out the nodes" as s1
    state "Diagram shown" as s2
    state "No diagram" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s3: [build_failed]
    s1 --> s2
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not shown |  | initial | No diagram is on screen. |  |
| Lay out the nodes |  | choice | The form is centered and titled and the node layout is computed for the window size. |  |
| Diagram shown |  | final | The player sees the nodes connected by lines. The caller's loop handles input and closing. |  |
| No diagram |  | final | The form was destroyed again and the caller gets -1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not shown | enter |  | Lay out the nodes | The diagram form opens in the screen center. The game tick is remembered and the title names the building or the good. |  | `d2_LoadForm` `d2_CenterDialogWindows` `io_AppendText` `d2_BuildDependencyDiagram` | `d2_OpenDependencyDiagram.c:62` |
| 1 | Lay out the nodes | automatic | `build_failed` | No diagram | The node layout cannot be built, for example because nothing depends on the item. The form is removed at once. | `ret = -1` | `d2_DestroyForm` | `d2_OpenDependencyDiagram.c:75` |
| 2 | Lay out the nodes | automatic |  | Diagram shown | The node states are refreshed and a line is drawn from each node to the nodes that list it as first or second parent. |  | `d2_UpdateDependencyDiagram` `d2_DrawDependencyLine` | `d2_OpenDependencyDiagram.c:104` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenDependencyDiagram(form, a, b) | The player asks what is needed to make a good or to build a building. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_building` | input | bool | 0 |  | The 16 bit word *b is 0xfd. The title is then the building name, otherwise the name of the good. |
| `build_failed` | input | bool | 0 |  | d2_BuildDependencyDiagram returned nonzero. |
| `ret` | output | int | 0 |  | Return value: the form id, or -1 on failure. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenDependencyDiagram` | C source | RELOC | GOLDTL `0x0050f780` | [`d2_OpenDependencyDiagram.c`](../../../../src/Develop/Units/d2.v1/d2_OpenDependencyDiagram.c) |

## Notes

- The node states themselves are documented by another machine (ui-d2-dependency-node-state).
