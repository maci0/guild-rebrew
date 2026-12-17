# Window content drag with the right mouse button

Generated from [`data/ui/ui-window-drag.json`](../../data/ui/ui-window-drag.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Pans a window's scroll offsets while the right mouse button is held. On the press it records the cursor and the window offsets and narrows the mouse bounds so the offsets cannot leave the map. Each held frame writes start offset plus cursor delta. On release it restores the bounds and puts the cursor back. Used by the city scroll map and two debug windows.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-window-drag)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 4 | `d2_WindowDragActive` |

Reviewed: a second reader compared every transition with the code.

![Window content drag with the right mouse button](../../svg/ui/ui-window-drag.svg)

```mermaid
stateDiagram-v2
    state "0 Not dragging" as s0
    state "1 Dragging" as s1
    [*] --> s0
    s0 --> s1: frame [middleHeld]
    s0 --> s0: frame
    s1 --> s0: frame [!middleHeld]
    s1 --> s1: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Not dragging | `0` | initial | d2_WindowDragActive is 0. |  |
| 1 Dragging | `1` | normal | The saved bounds are in d2_WindowDragSavedLeftBound, RightBound, TopBound and BottomBound. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Not dragging | frame | `middleHeld` | 1 Dragging | The player grabs the map. The cursor is limited so that the map cannot be pulled past its edges. The press call does not return early: it falls through to the offset update, so the map already follows the polled cursor in this frame. | `osBypass = 0`<br>`startCursorX = cursorX`<br>`startCursorY = cursorY`<br>`startOffX = offX`<br>`startOffY = offY`<br>`boundLeft = startCursorX - startOffX`<br>`boundRight = mapWidth - startOffX - 0x200 + startCursorX`<br>`boundTop = startCursorY - startOffY`<br>`boundBottom = mapHeight - startOffY - 0x168 + startCursorY`<br>`ret = (offX != startOffX + cursorX - startCursorX) \|\| (offY != startOffY + cursorY - startCursorY)`<br>`offX = startOffX + cursorX - startCursorX`<br>`offY = startOffY + cursorY - startCursorY` |  | `d2_UpdateWindowDrag.c:111` |
| 1 | 0 Not dragging | frame |  | 0 Not dragging | The player is not dragging, so the view stays where it is. | `ret = 0` |  | `d2_UpdateWindowDrag.c:140` |
| 2 | 1 Dragging | frame | `!middleHeld` | 0 Not dragging | The player lets go. The map stays where it is and the cursor returns to a stored position. | `boundLeft = 0`<br>`boundRight = 799`<br>`boundTop = 0`<br>`boundBottom = 599`<br>`startCursorX = 0`<br>`startCursorY = 0`<br>`osBypass = 1`<br>`ret = 0` | `io_SetMouseCursorPos` | `d2_UpdateWindowDrag.c:128` |
| 3 | 1 Dragging | frame |  | 1 Dragging | The map moves with the mouse. | `ret = (offX != startOffX + cursorX - startCursorX) \|\| (offY != startOffY + cursorY - startCursorY)`<br>`offX = startOffX + cursorX - startCursorX`<br>`offY = startOffY + cursorY - startCursorY` |  | `d2_UpdateWindowDrag.c:142` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d2_UpdateWindowDrag(window) | One call per frame of the owning window loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `middleHeld` | input | bool | 0 |  | The player is holding the right mouse button (code name io_MiddleButtonHeld, 0x14ce8e8). |
| `cursorX` | input | int | 400 |  | Cursor X. The start is read from io_ActiveCursorX (g_14ce8c0), later frames read io_PolledCursorState (g_14cf900). |
| `cursorY` | input | int | 300 |  | Cursor Y (g_14ce8c2 at the start, g_14cf902 afterwards). |
| `mapWidth` | input | int | 2048 |  | d2_CityMapWidth (g_778d24). |
| `mapHeight` | input | int | 1440 |  | d2_CityMapHeight (g_778d20). |
| `startCursorX` | internal | int | 0 |  | d2_WindowDragStartMouseX. |
| `startCursorY` | internal | int | 0 |  | d2_WindowDragStartMouseY. |
| `startOffX` | internal | int | 0 |  | d2_WindowDragStartWindowX, copied from window +0x268. |
| `startOffY` | internal | int | 0 |  | d2_WindowDragStartWindowY, copied from window +0x258. |
| `offX` | output | int | 0 |  | Window field +0x268 (horizontal scroll offset). |
| `offY` | output | int | 0 |  | Window field +0x258 (vertical scroll offset). |
| `boundLeft` | output | int | 0 |  | io_MouseLeftBound (g_6b5c80). |
| `boundRight` | output | int | 799 |  | io_MouseRightBound (g_6772bc). |
| `boundTop` | output | int | 0 |  | io_MouseTopBound (g_6b5c84). |
| `boundBottom` | output | int | 599 |  | io_MouseBottomBound (g_6772c0). |
| `osBypass` | output | bool | 1 |  | CursorOsBypass (g_6772c4). 0 during the drag, 1 after it. |
| `ret` | output | bool | 0 |  | Return value. 1 when this call changed an offset. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateWindowDrag` | C source | RELOC | GOLDTL `0x005b0f00` | [`d2_UpdateWindowDrag.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateWindowDrag.c) |

## Notes

- The drag state is one set of globals, not per window. Only one window can be dragged at a time.
- On the release call the model restores the bounds to fixed numbers. The game restores whatever was saved on the press.
- GOLD (0x005a7b30): same logic with window offsets +0x258 (X) and +0x248 (Y) and GOLD globals (d2_GoldWindowDragActive and others).
- g_100f1e8 is the x position of the mouse cursor in pixels, read by the cursor drawing; g_100f1ec is taken to be its y (inference). The release call writes the saved cursor back to them.
- The code name io_MiddleButtonHeld is misleading: io_UpdateMouseClickState sets it when the right button stays down for more than 0xf ticks or moves more than 3 pixels.
