# Shape draw with forced mode 2

Generated from [`data/ui/ui-shp-mode2-override.json`](../../data/ui/ui-shp-mode2-override.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

Draws one shape of a bank with its mode byte temporarily forced to 2. The original mode byte is saved before the blit and written back after it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-shp-mode2-override)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 2 | 4 | `shape->mode (shape +0x0d)` |

Reviewed: a second reader compared every transition with the code.

![Shape draw with forced mode 2](../../svg/ui/ui-shp-mode2-override.svg)

```mermaid
stateDiagram-v2
    state "Shape has its own mode" as s0
    state "2 Mode forced" as s1
    [*] --> s0
    s0 --> s0: show [!hasBank]
    s0 --> s0: show [!indexValid]
    s0 --> s1: show
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Shape has its own mode |  | initial | The shape's mode byte holds its own value. |  |
| 2 Mode forced | `2` | choice | d2_BlitShape runs with mode byte 2. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Shape has its own mode | show | `!hasBank` | Shape has its own mode | There is no shape bank, so nothing is drawn. Returns 0. | `ret = 0`<br>`mode = origMode` |  | `shp_ShowShapeFromBankMode2.c:43` |
| 1 | Shape has its own mode | show | `!indexValid` | Shape has its own mode | An error text with the bank name is formatted and dropped. | `ret = 0`<br>`mode = origMode` | `sprintf` | `shp_ShowShapeFromBankMode2.c:46` |
| 2 | Shape has its own mode | show |  | 2 Mode forced | The shape is found through the offset table at bank +0x45 + idx * 4. | `saved = origMode`<br>`mode = 2` | `d2_BlitShape` | `shp_ShowShapeFromBankMode2.c:60` |
| 3 | 2 Mode forced | automatic |  | Shape has its own mode | The shape is drawn and gets its own mode back, so later draws look normal. The saved mode byte is written back and the call returns 1. | `mode = saved`<br>`ret = 1` |  | `shp_ShowShapeFromBankMode2.c:64` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `show` | shp_ShowShapeFromBankMode2(x, y, surface, bank, idx) | The game draws a sprite that must use draw mode 2 this one time. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hasBank` | input | bool | 1 |  | The bank pointer is not null. |
| `indexValid` | input | bool | 1 |  | idx <= bank shape count (word at bank +0x2a). |
| `origMode` | input | int | 0 | 0..255 | Mode byte of the shape before the call. |
| `saved` | internal | int | 0 |  | Local copy of the mode byte. |
| `mode` | output | int | 0 |  | Mode byte at shape +0x0d. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `shp_ShowShapeFromBankMode2` | C source | RELOC | GOLDTL `0x00479d70` | [`shp_ShowShapeFromBankMode2.c`](../../../../src/Develop/Units/d2.v1/shp_ShowShapeFromBankMode2.c) |

## Notes

- The override does not persist between calls. It writes shape byte +0xd (0x00479dc7), but d2_BlitShape (0x00478fc0, RELOC) switches on byte +0xc (0x00479011, cases 0, 1 and 2), and of its callees only d2_BlitRleSprite (0x0047a320, EXACT) reads +0xd: it loads it into al at 0x0047a407 and overwrites eax before any use. In GOLDTL the forced value therefore has no visible effect on the blit.
- GOLD (0x0047c960) truncates the index to one byte for both the range check and the table lookup.
