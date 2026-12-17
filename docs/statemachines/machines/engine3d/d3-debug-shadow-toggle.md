# Debug shadow switch cycle

Generated from [`data/engine3d/d3-debug-shadow-toggle.json`](../../data/engine3d/d3-debug-shadow-toggle.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [Debug render hotkeys](d3-debug-camera-hotkeys.md)

The S hotkey steps through three combinations of d3_ShadowRenderEnabled and the 3 bit field 0x1c of the render quality flags.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-debug-shadow-toggle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 3 | `d3_ShadowRenderEnabled, quality flags & 0x1c` |

Reviewed: a second reader compared every transition with the code.

![Debug shadow switch cycle](../../svg/engine3d/d3-debug-shadow-toggle.svg)

```mermaid
stateDiagram-v2
    state "Field set, shadows enabled" as s0
    state "Field cleared, enabled flag still set" as s1
    state "Field 1, shadows disabled" as s2
    [*] --> s0
    s0 --> s1: press-s
    s1 --> s2: press-s
    s2 --> s0: press-s
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Field set, shadows enabled |  | initial | Shadows are drawn with the quality field nonzero. Assumed start state after graphics options were applied. |  |
| Field cleared, enabled flag still set |  | normal | The quality field is 0 while d3_ShadowRenderEnabled stays 1. What is drawn in this combination was not established. |  |
| Field 1, shadows disabled |  | normal | d3_ShadowRenderEnabled is 0 and the field holds 1 (bit 0x04), so no object shadows are drawn. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Field set, shadows enabled | press-s |  | Field cleared, enabled flag still set | First press of S: the shadow quality is set to nothing while shadows stay switched on. What the picture then shows was not established. The field bits are cleared (and with 0xe3). | `field = 0` |  | `0x00448c04` |
| 1 | Field cleared, enabled flag still set | press-s |  | Field 1, shadows disabled | Second press of S: object shadows are switched off. The quality field was zero and is set to bit 0x04. | `enabled = 0`<br>`field = 1` |  | `0x00448c04` |
| 2 | Field 1, shadows disabled | press-s |  | Field set, shadows enabled | Third press of S: object shadows are drawn again. The quality field is nonzero and only the switch changes. | `enabled = 1` |  | `0x00448c04` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `press-s` | scancode 0x1f handled | The developer pressed the S hotkey once. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `field` | internal | int | 1 | 0..7 | Bits 0x1c of the quality flag byte, shifted down. |
| `enabled` | internal | bool | 1 |  | d3_ShadowRenderEnabled (0x1040600). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_HandleDebugCameraHotkeys` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00448b10` | [`d3_HandleDebugCameraHotkeys.c`](../../../../src/Develop/Units/d3/d3_HandleDebugCameraHotkeys.c) |

## Notes

- The three branches lie between 0x00448c04 and 0x00448c4e; their individual addresses were not recorded, so all transitions cite the case entry.
- The start combination depends on d3_ConfigureSceneRenderQuality and on the initial value of d3_ShadowRenderEnabled, neither of which was read.
