# Drag selection box

Generated from [`data/engine3d/d3-selection-box.json`](../../data/engine3d/d3-selection-box.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md)

The rubber band rectangle the player drags in the 3D view to select characters. d3_BeginSelectionBox anchors it at the cursor, the per-frame update moves the free corner, and clearing the flag ends the drag.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-selection-box)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 4 | `d3_SelectionBoxActive` |

Reviewed: a second reader compared every transition with the code.

![Drag selection box](../../svg/engine3d/d3-selection-box.svg)

```mermaid
stateDiagram-v2
    state "No box" as s0
    state "Box being dragged" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: begin
    s1 --> s1: update
    s0 --> s0: update
    any_state --> s0: clear
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No box | `0` | initial | No drag is in progress; world clicks and camera scrolling work normally. |  |
| Box being dragged | `1` | normal | A white outline is drawn from the anchor to the cursor. Callers skip hover picking and world click handling while it is up. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | begin |  | Box being dragged | The player pressed the mouse button in the 3D view: both corners are set to the cursor position clamped into the viewport. | `moves = 0` |  | `d3_BeginSelectionBox.c:19` |
| 1 | Box being dragged | update |  | Box being dragged | The free corner follows the clamped cursor. Each of the 32 scene characters that is active has its box highlight byte (+0x188) cleared, then set again when it is selectable (UI flag mask 0x800), in the active scene, has a mesh and its projected bounding box centre lies inside the rectangle. | `moves += 1` | `gm_GetEntityUiFlags` | `0x0052efed` |
| 2 | No box | update |  | No box | Without a drag the update does nothing. |  |  | `0x0052ef1a` |
| 3 | any state | clear |  | No box | The drag ends (button released or mode left); the outline disappears. |  |  | `d3_ClearSelectionBox.c:7` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `begin` | d3_BeginSelectionBox() | The player pressed the mouse button on the 3D view to start dragging a box. |
| `update` | per-frame highlight update | Each frame the box follows the cursor and the characters inside are marked. |
| `clear` | d3_ClearSelectionBox() or d3_ResetSelectionBox() | The drag is over: the button was released or the view changed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `moves` | output | int | 0 |  | Number of corner updates during the drag. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_BeginSelectionBox` | C source | RELOC | GOLDTL `0x00534520` | [`d3_BeginSelectionBox.c`](../../../../src/Develop/Units/d3/d3_BeginSelectionBox.c) |
| `d3_ClearSelectionBox` | C source | RELOC | GOLDTL `0x005345a0` | [`d3_ClearSelectionBox.c`](../../../../src/Develop/Units/d3/d3_ClearSelectionBox.c) |
| `d3_ResetSelectionBox` | C source | RELOC | GOLD `0x0052ef00` | [`d3_ResetSelectionBox.c`](../../../../src/Develop/Units/d3/d3_ResetSelectionBox.c) |
| `d3_UpdateSelectionBoxHighlights` | native disassembly | NEAR_MATCHING | GOLD `0x0052ef10` | [`d3_ResetSelectionBox.c`](../../../../src/Develop/Units/d3/d3_ResetSelectionBox.c) |
| `d3_DrawDragSelectionBox` | C source | RELOC | GOLD `0x0052f2f0` | [`d3_ResetSelectionBox.c`](../../../../src/Develop/Units/d3/d3_ResetSelectionBox.c) |

## Notes

- d3_ClearSelectionBox has GOLDTL and GOLDDETL addresses; GOLD has the identical d3_ResetSelectionBox (d3_ResetSelectionBox.c:8).
- The update and draw functions cited are the GOLD ones in d3_ResetSelectionBox.c. d3_UpdateSelectionBoxHighlights (NEAR_MATCHING) was checked in GOLD native code up to the mesh test (0x0052ef10-0x0052f02a: flag test, cursor clamp, character loop, UI flag mask 0x800, scene and mesh checks); the projection arithmetic was read in C only. d3_UpdateControllableBoxHighlights (NEAR_MATCHING) was not checked natively.
- The code that applies the selection when the drag ends is not covered by this machine (cut_UpdateCombatSelectionBox.c and sv_UpdateObjectSelection.c read the flag).
