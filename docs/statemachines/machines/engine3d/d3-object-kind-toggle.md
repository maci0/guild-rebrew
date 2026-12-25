# Scene object hide and light kind toggle

Generated from [`data/engine3d/d3-object-kind-toggle.json`](../../data/engine3d/d3-object-kind-toggle.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md)

A scene object is hidden by replacing its kind word at +0x218 with d3_OBJECT_HIDDEN (1) after saving the real kind at +0x21c; showing it copies the saved kind back. Showing a hidden light (kind 5 or 6) relights the scene. In Gold, d3_ToggleObjectHighlightCallback also switches a visible light object whose name starts with 'r' between kind 5 and kind 6.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-object-kind-toggle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 7 | `*(int*) (o + 0x218)` |

Reviewed: a second reader compared every transition with the code.

![Scene object hide and light kind toggle](../../svg/engine3d/d3-object-kind-toggle.svg)

```mermaid
stateDiagram-v2
    state "Visible (kind != 1)" as s0
    state "Hidden (kind 1)" as s1
    [*] --> s0
    s0 --> s1: hide
    s1 --> s1: hide
    s1 --> s0: show [saved == 5 || (single && saved == 6)]
    s1 --> s0: show
    s0 --> s0: show
    s0 --> s0: light-on [kind == 5 && name_r]
    s0 --> s0: light-off [kind == 6]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Visible (kind != 1) |  | initial | The object is drawn or lit according to its own kind. |  |
| Hidden (kind 1) | `1` | normal | The object keeps its place in the scene tree but is skipped as kind 1 until it is shown again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Visible (kind != 1) | hide |  | Hidden (kind 1) | The real kind is parked at +0x21c and the object becomes hidden. | `saved = kind`<br>`kind = 1` |  | `d3_SetObjectVisible.c:28` |
| 1 | Hidden (kind 1) | hide |  | Hidden (kind 1) | Hiding a hidden object changes nothing, so the saved kind is not overwritten with 1. |  |  | `d3_SetObjectVisible.c:27` |
| 2 | Hidden (kind 1) | show | `saved == 5 \|\| (single && saved == 6)` | Visible (kind != 1) | A hidden light comes back: a leading '!' is stripped from its name, the scene is relit and the saved kind is restored. The subtree callback relights only for kind 5. | `kind = saved` | `UpdateSceneLighting(0)` | `d3_SetObjectVisible.c:21` |
| 3 | Hidden (kind 1) | show |  | Visible (kind != 1) | Any other hidden object comes back with its saved kind after a leading '!' is stripped from its name. | `kind = saved` |  | `d3_SetObjectVisible.c:24` |
| 4 | Visible (kind != 1) | show |  | Visible (kind != 1) | Showing a visible object changes nothing. |  |  | `d3_SetObjectVisible.c:16` |
| 5 | Visible (kind != 1) | light-on | `kind == 5 && name_r` | Visible (kind != 1) | Gold: an 'r' light is switched to kind 6, the flickering kind; the current game tick is stored at +0x40 and the subtree is marked dirty. | `kind = 6` | `d3_InvalidateSubTreeFlags` | `d3_ToggleObjectHighlightCallback.c:18` |
| 6 | Visible (kind != 1) | light-off | `kind == 6` | Visible (kind != 1) | Gold: a kind 6 light goes back to kind 5, its light nodes are freed and the subtree is marked dirty. | `kind = 5` | `d3_FreeObjectLightNodes` `d3_InvalidateSubTreeFlags` | `d3_ToggleObjectHighlightCallback.c:25` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `hide` | d3_SetObjectVisible(o, 0) | Script or game code hides the object, or a subtree walk hides it. |
| `show` | d3_SetObjectVisible(o, 1) | Script or game code shows the object again, or a subtree walk shows it. |
| `light-on` | d3_ToggleObjectHighlightCallback(o, 1) | Gold: switch a kind 5 'r' light to kind 6. |
| `light-off` | d3_ToggleObjectHighlightCallback(o, 0) | Gold: switch a kind 6 light back to kind 5. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | internal | int | 4 | 1 = hidden, 3 = camera, 4 = model, 5 = light, 6 = flickering light (d3_UpdateSceneLightFlickers animates kind 6), 7 = directional light | Object kind word at +0x218 that the renderer dispatches on. |
| `saved` | internal | int | 0 |  | Saved kind at +0x21c, written when the object is hidden and copied back when it is shown. |
| `single` | input | bool | 1 |  | 1 for d3_SetObjectVisible on one object, 0 for d3_SetSubObjectVisibleCallback during a d3_SetSubtreeVisible walk. Only the single-object path relights for a saved kind 6. |
| `name_r` | input | bool | 0 |  | First character of the object name is 'r' (0x72). Only such light objects take the Gold kind 5 to 6 toggle. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_SetObjectVisible` | C source | RELOC | GOLDDETL `0x0043b050` | [`d3_SetObjectVisible.c`](../../../../src/Develop/Units/d3/d3_SetObjectVisible.c) |
| `d3_SetSubObjectVisibleCallback` | C source | RELOC | GOLDDETL `0x0043b100` | [`d3_SetSubObjectVisibleCallback.c`](../../../../src/Develop/Units/d3/d3_SetSubObjectVisibleCallback.c) |
| `d3_SetSubtreeVisible` | C source | RELOC | GOLDDETL `0x0043b1a0` | [`d3_SetSubtreeVisible.c`](../../../../src/Develop/Units/d3/d3_SetSubtreeVisible.c) |
| `d3_ToggleObjectHighlightCallback` | C source | RELOC | GOLD `0x0043e110` | [`d3_ToggleObjectHighlightCallback.c`](../../../../src/Develop/Units/d3/d3_ToggleObjectHighlightCallback.c) |

## Notes

- d3_SetSubtreeVisible applies d3_SetSubObjectVisibleCallback to every object below the given node with visit mask 0x3ff (d3_SetSubtreeVisible.c:14).
- d3_ToggleObjectHighlightCallback is the GOLD callback of d3_SetHighlightMode; the GOLDTL and GOLDDETL counterpart is d3_ToggleObjectHighlightCallback (GOLDTL 0x0043ac80), the same toggle without the d3_FreeObjectLightNodes call (see d3-object-highlight-mode).
- The '!' prefix is stripped on show but never added on hide in these functions; where it is added was not traced.
