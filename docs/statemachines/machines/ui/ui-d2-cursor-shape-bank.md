# Mouse cursor shape bank

Generated from [`data/ui/ui-d2-cursor-shape-bank.json`](../../data/ui/ui-d2-cursor-shape-bank.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Public places and guild houses](map-ui-places.md)

The mouse cursor is drawn from a shape bank that is fetched once and then kept in d2_CursorShapeBank (GOLD: 0x6ed9cc). d2_InitOverlayState clears the pointer when the display is set up or the client shuts down; the next d2_DrawMouseCursor looks the bank up by name, keeps its data pointer and draws the cursor frame at the mouse position, shifted by one pixel and with another frame while the left button is held.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-cursor-shape-bank)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 5 | `d2_CursorShapeBank != 0` |

Reviewed: a second reader compared every transition with the code.

![Mouse cursor shape bank](../../svg/ui/ui-d2-cursor-shape-bank.svg)

```mermaid
stateDiagram-v2
    state "Bank not fetched" as s0
    state "Bank cached" as s1
    [*] --> s0
    s0 --> s1: draw
    s1 --> s1: draw [!button_held]
    s1 --> s1: draw [button_held]
    s1 --> s0: init
    s0 --> s0: init
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Bank not fetched | `0` | initial | d2_CursorShapeBank is 0. Nothing has asked for the cursor yet since the last overlay reset. |  |
| Bank cached | `1` | normal | d2_CursorShapeBank holds the bank data, and every frame draws the cursor from it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Bank not fetched | draw |  | Bank cached | First draw after a reset: the bank is looked up by its resource name, loaded on demand by the resource cache and kept, then the cursor is drawn: frames 6/6, or 7/5 shifted one pixel when the left button is already held. If the lookup yields 0 the pointer stays 0 and the next draw tries again. | `bank = 1` | `d2_FindResourceByName` `d2_GetResourceData` `d2_DrawCursorAndCounters` | `d2_DrawMouseCursor.c:49` |
| 1 | Bank cached | draw | `!button_held` | Bank cached | The cursor is drawn at the mouse position plus the offsets with frames 6/6. |  | `d2_DrawCursorAndCounters` | `d2_DrawMouseCursor.c:58` |
| 2 | Bank cached | draw | `button_held` | Bank cached | While the left button is held the cursor moves one pixel left and one down and uses frames 7/5, which gives a pressed look. |  | `d2_DrawCursorAndCounters` | `d2_DrawMouseCursor.c:52` |
| 3 | Bank cached | init |  | Bank not fetched | The overlay reset forgets the bank pointer; the next draw fetches it again. | `bank = 0` |  | `d2_InitOverlayState.c:68` |
| 4 | Bank not fetched | init |  | Bank not fetched | The pointer is already 0; the reset recreates the overlay surfaces only. |  |  | `d2_InitOverlayState.c:68` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | d2_InitOverlayState() | Display setup in main_CreateGameWindowAndDevice and client shutdown in main_ShutdownClientSubsystems reset the overlay state, including the bank pointer and the cursor state id. |
| `draw` | d2_DrawMouseCursor(x, y) | Called once per rendered frame from d2_RenderAllElements.c:1014 with the cursor hotspot offsets. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `bank` | internal | bool | 0 |  | Nonzero once d2_CursorShapeBank holds the data pointer of the cursor shape bank. |
| `button_held` | input | bool | 0 |  | io_LeftButtonHeld (GOLD: 0x1467390). Selects the pressed cursor frame pair 7/5 and moves the cursor one pixel left and down. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_DrawMouseCursor` | C source | RELOC | GOLDTL `0x00473a10` | [`d2_DrawMouseCursor.c`](../../../../src/Develop/Units/d2.v1/d2_DrawMouseCursor.c) |
| `d2_InitOverlayState` | C source | RELOC | GOLDTL `0x00473df0` | [`d2_InitOverlayState.c`](../../../../src/Develop/Units/d2.v1/d2_InitOverlayState.c) |
| `d2_DrawCursorAndCounters` | C source | RELOC |  | [`d2_DrawCursorAndCounters.c`](../../../../src/Develop/Units/d2.v1/d2_DrawCursorAndCounters.c) |
| `d2_DrawSpriteGridSlot` | C source | RELOC | GOLD `0x00476ca0` | [`d2_DrawSpriteGridSlot.c`](../../../../src/Develop/Units/d2.v1/d2_DrawSpriteGridSlot.c) |

## Notes

- In GOLD d2_DrawMouseCursor (0x476ef0) reads the bank at 0x6ed9cc and draws through d2_DrawSpriteGridSlot, which blits the cursor frame from that bank, or the cursor animation slot when one is set, and then the 3 by N grid of carried item icons with their counts.
- In GoldTL and GoldDETL the frames are drawn by d2_DrawCursorAndCounters, which uses the cursor animation slot instead of the bank while d2_OverlayAnimSlotId is not -1 (d2_DrawCursorAndCounters.c:84).
- The bank pointer is a raw data pointer from d2_GetResourceData. Whether the resource cache can evict that entry while the pointer is kept was not checked.
