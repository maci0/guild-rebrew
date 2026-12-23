# Texture scroll offsets

Generated from [`data/engine3d/d3-texture-scroll-offsets.json`](../../data/engine3d/d3-texture-scroll-offsets.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md) / [Scene update cycle (d3_UpdateScene)](d3-scene-update-cycle.md)

Fifteen scroll speeds drive four offset tables. On each update with a new tick, two tables grow by dt * speed and wrap by subtracting 1.0 once above 1.0, and two tables shrink by the same amount and wrap by adding 1.0 once below 0.0. A call with an unchanged tick does nothing.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-texture-scroll-offsets)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 2 | `d3_TextureScrollLastTick` |

Reviewed: a second reader compared every transition with the code.

![Texture scroll offsets](../../svg/engine3d/d3-texture-scroll-offsets.svg)

```mermaid
stateDiagram-v2
    state "Scrolling" as s0
    state "Wrapped" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: update [dt != 0 && (up + dt * speed ＞ 1000 || down - dt…]
    any_state --> s0: update [dt != 0]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Scrolling |  | initial | The moving textures drift steadily. No offset left its 0..1 range on the last update. |  |
| Wrapped |  | normal | A scrolling texture just started its next repeat. An offset left the 0..1 range on this update and was corrected by one unit. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | update | `dt != 0 && (up + dt * speed > 1000 \|\| down - dt * speed < 0)` | Wrapped | A texture has scrolled across its whole width, so its offset jumps back by one full repeat. The picture does not jump because the texture tiles. | `up = up + dt * speed`<br>`up = up > 1000 ? up - 1000 : up`<br>`down = down - dt * speed`<br>`down = down < 0 ? down + 1000 : down` |  | `d3_UpdateTextureScrollOffsets.c:25` |
| 1 | any state | update | `dt != 0` | Scrolling | Time passed, so every moving texture is shifted a little further. | `up = up + dt * speed`<br>`down = down - dt * speed` |  | `d3_UpdateTextureScrollOffsets.c:22` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateTextureScrollOffsets(now) | Called once per scene update with the current game tick. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `dt` | input | int | 1 | 0.. | now minus d3_TextureScrollLastTick. |
| `speed` | input | int | 10 | 0.. | One d3_TextureScrollSpeeds entry in thousandths per tick. |
| `up` | internal | int | 0 |  | One rising offset (g_1040544, g_10404c4) in thousandths. |
| `down` | internal | int | 0 |  | One falling offset (g_1040584, g_1040504) in thousandths. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateTextureScrollOffsets` | C source | RELOC | GOLDTL `0x0045ccf0` | [`d3_UpdateTextureScrollOffsets.c`](../../../../src/Develop/Units/d3/d3_UpdateTextureScrollOffsets.c) |

## Notes

- The wrap is one subtraction or addition, not a modulo. A step larger than 1.0 leaves the offset outside the range.
- With dt == 0 the function returns at line 17 and the tick is not rewritten.
- Other writers: d3_InitTextures (d3_InitTextures.c:18-21, RELOC) zeroes both offset arrays at 0x10404c0 and 0x1040540, which hold all four tables, and sets d3_TextureScrollLastTick to gm_GameTicks. d3_ShutdownTextures (native 0x0045c186-0x0045c1c2) sets the tick to gm_GameTicks again and clears only a few words of the first array.
