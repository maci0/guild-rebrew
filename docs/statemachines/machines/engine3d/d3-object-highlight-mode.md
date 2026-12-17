# Node kind 5 and 6 switch

Generated from [`data/engine3d/d3-object-highlight-mode.json`](../../data/engine3d/d3-object-highlight-mode.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md) / [Scene object spawn and node kind](d3-object-spawn.md)

d3_SetHighlightMode visits every scene node with mask 6 and switches r named nodes between kind 5 and kind 6, then relights the scene. The graphics options call it with 0 or 1.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-object-highlight-mode)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 |  |

Not yet reviewed by a second reader.

![Node kind 5 and 6 switch](../../svg/engine3d/d3-object-highlight-mode.svg)

```mermaid
stateDiagram-v2
    state "Kind 5" as s0
    state "Kind 6" as s1
    [*] --> s0
    s0 --> s1: on [name_r]
    s0 --> s0: on
    s1 --> s0: off
    s1 --> s1: on
    s0 --> s0: off
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Kind 5 | `5` | initial | The r named node is in its kind 5 variant, the one used while the option is off or in editor mode. |  |
| Kind 6 | `6` | normal | The r named node is in its kind 6 variant, the one used while the graphics option is on. What it looks like compared with kind 5 is unknown. gm_GameTicks is stored at +0x40 when the node enters this kind. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Kind 5 | on | `name_r` | Kind 6 | An r named node changes to kind 6 and its subtree is invalidated so the scene is relit with the new variant. |  | `d3_InvalidateSubTreeFlags` `UpdateSceneLighting` | `d3_ToggleObjectHighlightCallback.c:13` |
| 1 | Kind 5 | on |  | Kind 5 | Nodes with other names are not affected; only the scene relighting runs. |  | `UpdateSceneLighting` | `d3_ToggleObjectHighlightCallback.c:12` |
| 2 | Kind 6 | off |  | Kind 5 | Every kind 6 node falls back to kind 5 when the option is turned off. |  | `d3_InvalidateSubTreeFlags` `UpdateSceneLighting` | `d3_ToggleObjectHighlightCallback.c:20` |
| 3 | Kind 6 | on |  | Kind 6 | The node is already kind 6; switching on again changes nothing for it. |  | `UpdateSceneLighting` | `d3_ToggleObjectHighlightCallback.c:12` |
| 4 | Kind 5 | off |  | Kind 5 | The node is already kind 5; switching off changes nothing for it. |  | `UpdateSceneLighting` | `d3_ToggleObjectHighlightCallback.c:19` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `on` | d3_SetHighlightMode(1) | The graphics options (or the intro gate) switch the feature on for the whole scene. |
| `off` | d3_SetHighlightMode(0) | The graphics options switch the feature off for the whole scene. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `name_r` | input | bool | 1 |  | The node name starts with r. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_SetHighlightMode` | C source | RELOC | GOLDTL `0x0043ace0` | [`d3_SetHighlightMode.c`](../../../../src/Develop/Units/d3/d3_SetHighlightMode.c) |
| `d3_ToggleObjectHighlightCallback` | C source | RELOC | GOLDTL `0x0043ac80` | [`d3_ToggleObjectHighlightCallback.c`](../../../../src/Develop/Units/d3/d3_ToggleObjectHighlightCallback.c) |

## Notes

- The function name comes from the reconstruction. The callers pass a graphics option (d3_ApplyGraphicsOptions, d2_RunIntroCutsceneGate), so the two kinds are probably two render variants of the same r object; the code here does not show which.
- GOLD 0x0043e180 and GOLDDETL 0x00433aa0 are RELOC twins of d3_SetHighlightMode.
