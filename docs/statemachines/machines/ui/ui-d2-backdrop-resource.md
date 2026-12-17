# Full screen backdrop picture

Generated from [`data/ui/ui-d2-backdrop-resource.json`](../../data/ui/ui-d2-backdrop-resource.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md) / [UI control drawing by kind](ui-d2-render-element-kinds.md)

One full screen backdrop picture (main menu, loading screen, credits, lobby, round summary) drawn behind all GUI elements. Setting a backdrop releases the previous one and takes a reference on the new resource; clearing the screen drops it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-backdrop-resource)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 6 | `d2_BackdropSurface` |

Reviewed: a second reader compared every transition with the code.

![Full screen backdrop picture](../../svg/ui/ui-d2-backdrop-resource.svg)

```mermaid
stateDiagram-v2
    state "No backdrop" as s0
    state "Backdrop set" as s1
    [*] --> s0
    s0 --> s1: set
    s1 --> s1: set
    s1 --> s0: clear
    s0 --> s0: clear
    s1 --> s1: render
    s0 --> s0: render
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No backdrop |  | initial | No full screen picture is drawn behind the GUI; the 3D view or the cleared screen shows through. |  |
| Backdrop set |  | normal | The picture is drawn over the whole screen before the GUI elements every frame, and its resource stays referenced. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No backdrop | set |  | Backdrop set | The resource is resolved into the backdrop surface and its reference count is raised so it stays loaded. | `has_backdrop = 1`<br>`res_id = idx` | `d2_ResolveResourceEntry` `d2_AddRefcount` | `d2_SetBackdropResource.c:15` |
| 1 | Backdrop set | set |  | Backdrop set | Switching pictures first releases the old one, then resolves and references the new one. | `res_id = idx` | `d2_ClearBackdropResource` `d2_ResolveResourceEntry` `d2_AddRefcount` | `d2_SetBackdropResource.c:12` |
| 2 | Backdrop set | clear |  | No backdrop | The reference on the resource is given back and the surface pointer is cleared, so the next frame has no backdrop. | `has_backdrop = 0`<br>`res_id = -1` | `d2_SubRefcount` | `d2_ClearBackdropResource.c:11` |
| 3 | No backdrop | clear |  | No backdrop | Clearing without a backdrop changes nothing; d2_ClearScreen does not even call the release then. | `res_id = -1` |  | `d2_ClearScreen.c:15` |
| 4 | Backdrop set | render |  | Backdrop set | The frame starts by drawing the backdrop over the full screen. |  | `d2_SetClipRect` `d2_DrawSpriteFromSet` | `0x0046a1f2` |
| 5 | No backdrop | render |  | No backdrop | The frame is drawn without a backdrop. |  |  | `0x0046a1f2` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set` | d2_SetBackdropResource(idx) | A full screen menu or overlay chooses its background picture. |
| `clear` | d2_ClearBackdropResource() | The backdrop is dropped, directly or from d2_ClearScreen when a picture is present. |
| `render` | d2_RenderAllElements() | One frame of the 2D layer is drawn. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_backdrop` | internal | bool | 0 |  | 1 while d2_BackdropSurface points at a picture, 0 when it is null. |
| `res_id` | output | int | -1 |  | d2_BackdropResourceId: resource index whose reference count the backdrop holds, -1 when none. Ids seen at the call sites: 0x797 menu screens, 0x78e or 0x791 loading screen (random), 0x7ad credits, 0x7d6 network lobby, 0x79d round summary. |
| `idx` | input | int | 1943 |  | Resource index passed to d2_SetBackdropResource. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_SetBackdropResource` | C source | RELOC | GOLDTL `0x00469e30` | [`d2_SetBackdropResource.c`](../../../../src/Develop/Units/d2.v1/d2_SetBackdropResource.c) |
| `d2_ClearBackdropResource` | C source | RELOC | GOLDTL `0x00469e70` | [`d2_ClearBackdropResource.c`](../../../../src/Develop/Units/d2.v1/d2_ClearBackdropResource.c) |
| `d2_ClearScreen` | C source | RELOC | GOLDDETL `0x0045eb70` | [`d2_ClearScreen.c`](../../../../src/Develop/Units/d2.v1/d2_ClearScreen.c) |
| `d2_RenderAllElements` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0046a110` | [`d2_RenderAllElements.c`](../../../../src/Develop/Units/d2.v1/d2_RenderAllElements.c) |

## Notes

- d2_ClearBackdropResource releases the reference only when d2_BackdropResourceId is not -1, and always resets both globals.
