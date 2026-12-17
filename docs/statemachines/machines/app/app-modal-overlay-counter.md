# Scene overlay modal counter

Generated from [`data/app/app-modal-overlay-counter.json`](../../data/app/app-modal-overlay-counter.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Frame loop body (main_RunFrameLoop)](app-frame-loop.md)

d2_SceneOverlayModalCount (0x774670) blocks 3D rendering and the 2D present while it is positive. Each frame adds one when the handler result is 0 or the player is inside a building, and subtracts one at the end, so a frame that would show a half-built scene is skipped. Loaders set it higher to skip several frames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-modal-overlay-counter)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Scene overlay modal counter](../../svg/app/app-modal-overlay-counter.svg)

```mermaid
stateDiagram-v2
    state "Rendering allowed" as s0
    state "Rendering blocked" as s1
    state "After frame end" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: frame-begin [minimized || blocked || count ＞ 0]
    any_state --> s0: frame-begin
    any_state --> s2: frame-end
    s2 --> s0: [count == 0]
    s2 --> s1
    any_state --> s1: restore-building
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Rendering allowed | `0` | initial | Nothing blocks drawing; the player sees the scene and the HUD. |  |
| Rendering blocked |  | normal | Drawing is skipped. The screen keeps its last picture or stays black behind a fade. |  |
| After frame end |  | choice | The frame is over and the counter was lowered by one. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | frame-begin | `minimized \|\| blocked \|\| count > 0` | Rendering blocked | This frame must not draw: the window is minimized, a loop is closing, the player is entering a building, or frames are still being skipped. | `count = minimized ? 1 : count`<br>`count += blocked ? 1 : 0`<br>`render = count == 0` |  | `main_RunFrameLoop.c:312` |
| 1 | any state | frame-begin |  | Rendering allowed | Nothing blocks this frame; it is drawn. | `render = 1` |  | `main_RunFrameLoop.c:318` |
| 2 | any state | frame-end |  | After frame end | End of frame: one skipped frame is used up. | `count = count > 0 ? count - 1 : 0` |  | `main_RunFrameLoop.c:621` |
| 3 | After frame end | automatic | `count == 0` | Rendering allowed | No skipped frames remain; drawing resumes. |  |  | `main_RunFrameLoop.c:621` |
| 4 | After frame end | automatic |  | Rendering blocked | More frames are still to be skipped. |  |  | `main_RunFrameLoop.c:621` |
| 5 | any state | restore-building |  | Rendering blocked | A loaded game continues inside a building, and drawing is held back so the half-built room is not seen. main_RunGameLoop sets the counter to 2 before it loads the interior scene. | `count = 2` |  | `0x00543f53` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame-begin` | Frame start (lines 249 and 312) | A frame loop call starts and decides whether this frame may draw. |
| `frame-end` | Frame end (line 621) | The frame loop call ends and one skipped frame is used up. |
| `restore-building` | Savegame re-enters a building | A loaded savegame puts the player back inside a building; the session code skips two frames while the interior loads. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `minimized` | input | bool | 0 |  | main_WindowMinimized. |
| `blocked` | input | bool | 0 |  | Handler result is 0 or d2_InsideBuildingActive is set. |
| `count` | internal | int | 0 |  | d2_SceneOverlayModalCount. |
| `render` | output | bool | 1 |  | Scene and 2D layer may be drawn this frame. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_RunFrameLoop` | C source | RELOC | GOLDTL `0x005373e0` | [`main_RunFrameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunFrameLoop.c) |
| `main_RunGameLoop` | native disassembly | NEAR_MATCHING | GOLDTL `0x005438c0` | [`main_RunGameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunGameLoop.c) |

## Notes

- A minimized window sets the counter to 1 at the start of every frame, so nothing is drawn while minimized.
- init_LoadGebaeudeScene and init_LoadObjektScene read the counter to decide whether to fade the screen.
- Other writers, not modelled as events: gm_RunGebaeudeVisit.c:373 and d2_UpdateProgressOverlay.c:90 and 133 set 1, d2_RestoreHudAfterPause.c:33 and 35 set 3 or 6, d2_RunTownViewReturn.c:27 sets 6, and d2_EnterBuildingObjekt.c:89 to 101 saves the count, sets it to 0 for a load and restores it.
