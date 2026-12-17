# Viewport and debug camera dispatch

Generated from [`data/engine3d/d3-render-scene-cameras.json`](../../data/engine3d/d3-render-scene-cameras.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md) / [Scene frame render pass order](d3-render-scene-frame.md)

d3_RenderSceneCameras draws either one full viewport or the four editor viewports (top, front, side, main camera), then formats a status line for the selected debug node by its node kind.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-render-scene-cameras)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 13 |  |

Reviewed: a second reader compared every transition with the code.

![Viewport and debug camera dispatch](../../svg/engine3d/d3-render-scene-cameras.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Four viewports" as s1
    state "One viewport" as s2
    state "Node kind?" as s3
    [*] --> s0
    s0 --> s1: call [!busy && initialized && lock ≤ 0 && quad_view]
    s0 --> s2: call [!busy && initialized && lock ≤ 0]
    s0 --> s0: call
    s1 --> s3: drawn
    s2 --> s3: drawn
    s3 --> s0: [!has_node]
    s3 --> s0: [node_kind ≥ 1 && node_kind ≤ 4]
    s3 --> s0: [node_kind == 5 || node_kind == 6]
    s3 --> s0: [node_kind == 0]
    s3 --> s0: [node_kind == 8 && kind8_bit]
    s3 --> s0: [node_kind == 8]
    s3 --> s0: [node_kind == 7]
    s3 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No viewport is being drawn. The busy flag is clear. |  |
| Four viewports |  | normal | Top, front and side cameras into three quarter viewports, then d3_MegaCamera with d3_RenderScene and d3_UpdateScene. |  |
| One viewport |  | normal | Full viewport. A selected node of kind 3 becomes the active camera first. |  |
| Node kind? |  | choice | After drawing, the scene editor picks a status line format by the kind of the selected node (camera, light, model and so on). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call | `!busy && initialized && lock <= 0 && quad_view` | Four viewports | The built-in scene editor has its four pane layout on: draw top, front and side views plus the main camera. | `busy = 1`<br>`text = 0` | `d3_SetViewport` `d3_SetActiveCamera` `d3_RenderScene` `d3_UpdateScene` | `0x00444354` |
| 1 | Idle | call | `!busy && initialized && lock <= 0` | One viewport | Normal play: draw one full viewport through the active camera. | `busy = 1`<br>`text = 0` | `d3_SetViewport` `d3_SetActiveCamera` `d3_RenderScene` `d3_UpdateScene` | `0x00444441` |
| 2 | Idle | call |  | Idle | Busy, not initialised or lock held: nothing is drawn. |  |  | `0x004441ef` |
| 3 | Four viewports | drawn |  | Node kind? | The four panes are drawn; continue with the editor status line. |  |  | `0x004443f4` |
| 4 | One viewport | drawn |  | Node kind? | The single view is drawn; continue with the editor status line. |  |  | `0x00444484` |
| 5 | Node kind? | automatic | `!has_node` | Idle | Nothing is selected in the editor, which is the case in normal play: no status text. | `busy = 0` |  | `0x00444494` |
| 6 | Node kind? | automatic | `node_kind >= 1 && node_kind <= 4` | Idle | A positioned and oriented node (kinds 1 to 4, including cameras and models) is selected: its position and angles are formatted. | `text = 1`<br>`busy = 0` |  | `0x004444fc` |
| 7 | Node kind? | automatic | `node_kind == 5 \|\| node_kind == 6` | Idle | A light-like node (kinds 5 and 6) is selected: position, radius, intensity and falloff are formatted. The exact kinds are not named in the sources. | `text = 2`<br>`busy = 0` |  | `0x00444556` |
| 8 | Node kind? | automatic | `node_kind == 0` | Idle | A plain node is selected: position and radius are formatted. | `text = 3`<br>`busy = 0` |  | `0x00444595` |
| 9 | Node kind? | automatic | `node_kind == 8 && kind8_bit` | Idle | A kind 8 node with its directional bit set: position, angles and intensity are formatted. What kind 8 stands for is not established. | `text = 4`<br>`busy = 0` |  | `0x00444611` |
| 10 | Node kind? | automatic | `node_kind == 8` | Idle | A kind 8 node without the bit: position and intensity are formatted. | `text = 5`<br>`busy = 0` |  | `0x0044464c` |
| 11 | Node kind? | automatic | `node_kind == 7` | Idle | A kind 7 node is selected: position, angles and intensity are formatted. What kind 7 stands for is not established. | `text = 4`<br>`busy = 0` |  | `0x004446be` |
| 12 | Node kind? | automatic |  | Idle | The editor has no status line for this kind of node (above 8), so nothing is written. | `busy = 0` |  | `0x004444a3` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | d3_RenderSceneCameras() | The frame loop asks for the 3D viewports to be drawn. |
| `drawn` | Views drawn | All viewports of this call have been rendered. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `busy` | internal | bool | 0 |  | d3_RenderSceneCamerasBusy (0x006b85a1). |
| `initialized` | input | bool | 1 |  | d3_Initialized. |
| `lock` | input | int | 0 |  | d3_SceneRenderLock. |
| `quad_view` | input | bool | 0 |  | d3_QuadViewEnabled (0x006b85a0). |
| `has_node` | input | bool | 0 |  | d3_DebugSelectedNode is not null. |
| `node_kind` | input | int | 0 | 0 = plain node, 1 = kind 1, 2 = kind 2, 3 = camera, 4 = model, 5 = kind 5, 6 = kind 6, 7 = kind 7, 8 = kind 8 | Node kind at +0x218 of the selected node. |
| `kind8_bit` | input | bool | 0 |  | Mask 4 of the byte at +0x215 of the node (0x004445bc). |
| `text` | output | int | 0 | 0 = none, 1 = Pos and Ang, 2 = Pos, Radius, Intensity, FallOff, 3 = Pos and Radius, 4 = Pos, Ang, Intensity, 5 = Pos and Intensity | Status line format. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_RenderSceneCameras` | native disassembly | NEAR_MATCHING | GOLDTL `0x004441c0` | [`d3_RenderSceneCameras.c`](../../../../src/Develop/Units/d3/d3_RenderSceneCameras.c) |

## Notes

- C status NEAR_MATCHING; the branch structure and the jump table at 0x004446d8 were read from the GOLDTL bytes and agree with the C.
- The formatted text is written to a stack buffer and not used further inside this function.
- The quad view and the debug node selection belong to the built-in scene editor. No GOLD or GOLDDETL address is listed for this function in functions.tsv.
