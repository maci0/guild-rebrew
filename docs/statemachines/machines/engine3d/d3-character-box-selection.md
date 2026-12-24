# Rubber band character selection mark

Generated from [`data/engine3d/d3-character-box-selection.json`](../../data/engine3d/d3-character-box-selection.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [World and building view setup](d3-scene-view-context.md)

While the player drags a selection box, d3_UpdateCharacterBoxSelection follows the cursor with the box corner and marks every selectable character whose projected reference point lies inside the box. The mark is the byte at +0x188 of the character.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-character-box-selection)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![Rubber band character selection mark](../../svg/engine3d/d3-character-box-selection.svg)

```mermaid
stateDiagram-v2
    state "Not in box" as s0
    state "In box" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: update [box_active && selectable && inside]
    any_state --> s0: update [box_active]
    any_state --> any_state: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not in box | `0` | initial | The character is outside the selection box or cannot be selected by this player. |  |
| In box | `1` | normal | The character would be selected if the player released the button now. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | update | `box_active && selectable && inside` | In box | The box covers the character on screen, so it is marked. |  | `gm_GetEntityUiFlags` `d3_UpdateObjectCameraTransform` `D3DXVec3Project` | `d3_UpdateCharacterBoxSelection:69` |
| 1 | any state | update | `box_active` | Not in box | The mark is cleared for every live character in the list and stays cleared when the box does not cover it or it is not the player's to command. Empty list entries and entries whose byte +8 is 0 are skipped and keep their old mark. |  | `gm_GetEntityUiFlags` | `d3_UpdateCharacterBoxSelection:31` |
| 2 | any state | update |  | same state | No drag is in progress: the marks keep their last values for the code that applies the selection. |  |  | `d3_UpdateCharacterBoxSelection:18` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateCharacterBoxSelection() | Per frame for each of the 32 context characters. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `box_active` | input | bool | 1 |  | d3_SelectionBoxActive: a drag is in progress. |
| `selectable` | input | bool | 1 |  | The character is alive in the list, the player's UI flags for it contain 0x800, it is in the active scene and has a mesh. |
| `inside` | input | bool | 0 |  | The reference point of its bounds is in front of the camera and projects inside the box. The code means to average the eight bound corners but adds the first corner eight times (d3_UpdateCharacterBoxSelection:55-62, the pointer is never advanced), so the point is the first corner, not the centre. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateCharacterBoxSelection` | C source | RELOC | GOLDTL `0x005345b0` | [`d3_UpdateCharacterBoxSelection.c`](../../../../src/Develop/Units/d3/d3_UpdateCharacterBoxSelection.c) |

## Notes

- The box end corner is the cursor position clamped to the viewport (d3_UpdateCharacterBoxSelection:19,20).
- d3_SelectionBoxActive also pauses camera control in d3-camera-controller.
- GOLDDETL twin at 0x0051cea0. No GOLD address is listed. The code that starts the box and applies the marks is not covered by this machine.
