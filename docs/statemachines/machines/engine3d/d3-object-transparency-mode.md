# Object transparency mode

Generated from [`data/engine3d/d3-object-transparency-mode.json`](../../data/engine3d/d3-object-transparency-mode.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md)

Whether a scene object draws with its original textures or with per-object color keyed copies. d3_ChangeObjectTransparency switches a mesh to the transparent mode the first time it is given an alpha below 0xff or a color key, cloning each texture, and back to opaque when it is given full alpha without a color key, releasing the copies. Used for character fades, cloaked combat units, building placement previews, entity markers and the sun rays.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-object-transparency-mode)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 4 | `a[0x215] & 0x20 (GOLD: a[0x211] & 0x80)` |

Reviewed: a second reader compared every transition with the code.

![Object transparency mode](../../svg/engine3d/d3-object-transparency-mode.svg)

```mermaid
stateDiagram-v2
    state "Opaque" as s0
    state "Transparent" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> any_state: change [!valid]
    any_state --> s0: change [alpha ≥ 0xff && !colorKey]
    s0 --> s1: change
    s1 --> s1: change
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Opaque |  | initial | The mesh uses its original textures and the stored style (TL: b+0x49c, GOLD: b+0x190) is alpha 0xff without color key. |  |
| Transparent |  | normal | The mesh uses color keyed clones of its textures and draws blended with the stored style. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | change | `!valid` | same state | Missing objects or an unloaded mesh are ignored. |  |  | `d3_ChangeObjectTransparency:8` |
| 1 | any state | change | `alpha >= 0xff && !colorKey` | Opaque | Full alpha without a color key restores opacity: the flag is cleared, the style reset to 0xff, and every texture slot (both halves of the table at b+0x31c) gets its original texture back while the clone is released (d3_ChangeObjectTransparency:13-21). GOLD also deduplicates textures across mesh parts and recolors vertices with d3_ApplyMaterialVertexColors. |  | `d3_DetachAndReleaseTexture` `d3_ReleaseTexture` `d3_ApplyMaterialVertexColors` | `d3_ChangeObjectTransparency:12` |
| 2 | Opaque | change |  | Transparent | The first translucent request sets the flag and replaces every texture with a color keyed clone, then stores the style (d3_ChangeObjectTransparency:26-33). |  | `d3_CloneTextureIfOpaque` `d3_ApplyMaterialVertexColors` | `d3_ChangeObjectTransparency:25` |
| 3 | Transparent | change |  | Transparent | Further translucent requests, such as each step of a fade, only store the new style; the clones are kept. |  | `d3_ApplyMaterialVertexColors` | `d3_ChangeObjectTransparency:33` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `change` | d3_ChangeObjectTransparency(a, b, c) | A caller sets the transparency style of a scene object and its mesh. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `alpha` | input | int | 128 | 0..255 | First byte of the requested style c (alpha). |
| `colorKey` | input | bool | 0 |  | Bit 0 of the third byte of the requested style. |
| `valid` | input | bool | 1 |  | Both object pointers are set and the mesh texture count (TL: model +0x1e4, GOLD: +0x1e0) is not negative. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_ChangeObjectTransparency` | C source | RELOC | GOLDTL `0x0043a3f0` | [`d3_ChangeObjectTransparency.c`](../../../../src/Develop/Units/d3/d3_ChangeObjectTransparency.c) |
| `d3_ChangeObjectTransparency` | C source | RELOC | GOLD `0x0043d430` | [`d3_ChangeObjectTransparency.c`](../../../../src/Develop/Units/d3/d3_ChangeObjectTransparency.c) |
| `d3_DetachAndReleaseTexture` | C source | RELOC | GOLDTL `0x0045d320` | [`ts_texture.c`](../../../../src/Develop/Units/d3/ts_texture.c) |

## Notes

- The mode test uses the stored style (alpha 0xff and no color key), not the flag bit.
- A restore request on an object already opaque still runs d3_DetachAndReleaseTexture on each texture; for a texture without a source texture that call returns the texture unchanged.
- GOLD stores the style at b+0x190 and calls d3_ApplyMaterialVertexColors with 0 on restore and 1 after storing a translucent style (GOLD.d3_ChangeObjectTransparency:39,65); TL has no such call.
- d3_ApplyMaterialVertexColors in calls is GOLD only; d3_ReleaseTexture is called inside d3_DetachAndReleaseTexture for each clone.
