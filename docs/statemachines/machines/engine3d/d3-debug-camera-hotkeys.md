# Debug render hotkeys

Generated from [`data/engine3d/d3-debug-camera-hotkeys.json`](../../data/engine3d/d3-debug-camera-hotkeys.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md)

d3_HandleDebugCameraHotkeys reacts once per key press (the last scancode is remembered) and toggles developer render switches: textures, fog, shadows, a quality bit and a debug node selection.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-debug-camera-hotkeys)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 2 | 7 | `d3_DebugHotkeyLastScancode` |

Reviewed: a second reader compared every transition with the code.

![Debug render hotkeys](../../svg/engine3d/d3-debug-camera-hotkeys.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No key remembered" as s0
    state "Scancode remembered" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: frame [scancode == last]
    any_state --> s1: frame [scancode == 0x14]
    any_state --> s1: frame [scancode == 0x15]
    any_state --> s1: frame [scancode == 0x1f]
    any_state --> s1: frame [scancode == 0x2e]
    any_state --> s1: frame [scancode == 0x30]
    any_state --> s1: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No key remembered |  | initial | Start state: no scancode has been handled yet. |  |
| Scancode remembered |  | normal | The current scancode was handled. Holding the key does nothing more; the next different scancode is handled again. | [Debug shadow switch cycle](d3-debug-shadow-toggle.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | frame | `scancode == last` | Scancode remembered | Same scancode as last frame: the key is still held, so no toggle repeats. |  |  | `0x00448b10` |
| 1 | any state | frame | `scancode == 0x14` | Scancode remembered | T switches texturing off or on, which shows the scene with plain shaded polygons. | `last = scancode`<br>`no_textures = !no_textures` |  | `0x00448c4f` |
| 2 | any state | frame | `scancode == 0x15` | Scancode remembered | The key with scancode 0x15 turns distance fog off or on. | `last = scancode`<br>`fog = !fog` | `d3_SetFogEnabled` | `0x00448c66` |
| 3 | any state | frame | `scancode == 0x1f` | Scancode remembered | S steps the shadow switch one position (see the child machine), then every scene object is visited with mask 0x1ff, the render cache is invalidated and render states are reset. | `last = scancode` | `d3_TraverseSceneObjects` `d3_InvalidateSceneRenderCache` `d3_ResetRenderStates` | `0x00448c04` |
| 4 | any state | frame | `scancode == 0x2e` | Scancode remembered | C switches the debug node selection between the active camera and the first node of kind 4 (a model) in the scene. When the camera is selected and no kind 4 node exists, the selection stays on the camera (0x00448bdc). | `last = scancode`<br>`node_selected = !node_selected` |  | `0x00448bb6` |
| 5 | any state | frame | `scancode == 0x30` | Scancode remembered | B toggles anisotropic texture filtering: mask 0x02 is flipped in a copy of the render quality flags, which d3_ResetRenderStates applies to texture stage 0 and stores back (d3_ResetRenderStates.c:41-54, 90). | `last = scancode`<br>`quality_bit2 = !quality_bit2` | `d3_InvalidateSceneRenderCache` `d3_ResetRenderStates` | `0x00448b87` |
| 6 | any state | frame |  | Scancode remembered | Any other scancode, including key release, is only remembered. | `last = scancode` |  | `0x00448b10` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d3_HandleDebugCameraHotkeys() | The debug key check runs with the last keyboard scancode. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `scancode` | input | int | 0 | 0 = no key, 20 = 0x14 (T), 21 = 0x15 (Y on US layout), 31 = 0x1f (S), 46 = 0x2e (C), 48 = 0x30 (B) | io_LastKeyScancode. |
| `last` | internal | int | -1 |  | d3_DebugHotkeyLastScancode. |
| `no_textures` | output | bool | 0 |  | d3_NoTextures. |
| `fog` | output | bool | 1 |  | Fog enable flag at 0x6b7ff9. |
| `quality_bit2` | output | bool | 0 |  | Mask 0x02 of the first render quality flag byte (d3_RenderQualityFlags): anisotropic texture filtering. d3_ResetRenderStates copies the edited flags back and sets d3_AnisotropicFilterEnabled from this mask. |
| `node_selected` | output | bool | 0 |  | d3_DebugSelectedNode points at a model node instead of the camera. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_HandleDebugCameraHotkeys` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00448b10` | [`d3_HandleDebugCameraHotkeys.c`](../../../../src/Develop/Units/d3/d3_HandleDebugCameraHotkeys.c) |

## Sub-machines

- [Debug shadow switch cycle](d3-debug-shadow-toggle.md): The S hotkey steps through three combinations of d3_ShadowRenderEnabled and the 3 bit field 0x1c of the render quality flags.

## Notes

- Read from GOLDTL 0x00448b10 (SIZE_MISMATCH). Only GOLDTL has an address for this function.
- The key letters are the standard PC set 1 scancodes; the game does not name them.
- Callers: d3_UpdateFreeCameraInput (call at 0x004495cf) and d3_HandleDebugObjectInput (call at 0x00449a77). Neither of those two (0x00449130, 0x00449630) has a call reference or a stored pointer anywhere in the GOLDTL image, so the shipped game never reaches these hotkeys.
