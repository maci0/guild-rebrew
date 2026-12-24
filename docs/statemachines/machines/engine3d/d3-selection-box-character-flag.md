# Selection box character flag

Generated from [`data/engine3d/d3-selection-box-character-flag.json`](../../data/engine3d/d3-selection-box-character-flag.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md)

While the player drags a selection rectangle in the 3D view, each of up to 32 characters in the current context gets a flag at +0x188 that says whether it lies inside the rectangle. A character counts when the local player may control it, its object is in the active scene, and the reference point of its bounds (meant as the box centre, in fact the first corner, see notes) projects into the rectangle in front of the camera.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-selection-box-character-flag)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 2 | `character[0x188]` |

Reviewed: a second reader compared every transition with the code.

![Selection box character flag](../../svg/engine3d/d3-selection-box-character-flag.svg)

```mermaid
stateDiagram-v2
    state "Not in box" as s0
    state "In box" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: update [box_active && alive && controllable && in_scene…]
    any_state --> s0: update [box_active && alive]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not in box | `obj[0x188] == 0` | initial | The character is not caught by the selection rectangle. |  |
| In box | `obj[0x188] == 1` | normal | The character lies inside the rectangle and will be part of the selection. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | update | `box_active && alive && controllable && in_scene && inside` | In box | The player's rectangle covers this character, so it is marked. |  | `gm_GetEntityControlMask` `d3_UpdateObjectCameraTransform` `D3DXVec3Project` | `d3_UpdateSelectionBoxCharacters:71` |
| 1 | any state | update | `box_active && alive` | Not in box | The mark is cleared first on every pass. It stays cleared for characters of other players, in other scenes or outside the rectangle. |  | `gm_GetEntityControlMask` | `d3_UpdateSelectionBoxCharacters:32` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateSelectionBoxCharacters() | Per frame pass over ch_ContextCharacters. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `box_active` | input | bool | 0 |  | d3_SelectionBoxActive: a drag rectangle is open. |
| `alive` | input | bool | 1 |  | The slot holds a character and its byte +8 is nonzero. |
| `controllable` | input | bool | 1 |  | gm_GetEntityControlMask for the local player has mask 0x800. |
| `in_scene` | input | bool | 1 |  | The character has a 3D object with model data in d3_ActiveScene and a bounding box. |
| `inside` | input | bool | 0 |  | The projected reference point (the first bound corner) has depth 0 to 1 and lies within the rectangle. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateSelectionBoxCharacters` | C source | RELOC | GOLDTL `0x005348a0` | [`d3_UpdateSelectionBoxCharacters.c`](../../../../src/Develop/Units/d3/d3_UpdateSelectionBoxCharacters.c) |

## Notes

- The rectangle end point follows the cursor, clamped to the viewport (d3_UpdateSelectionBoxCharacters:20,21).
- The box centre is computed by adding the first corner eight times and dividing by 8, so the first corner is used, not the true centre (comment at d3_UpdateSelectionBoxCharacters:56).
- Without an open rectangle the flags keep their last values (d3_UpdateSelectionBoxCharacters:17).
- Who reads +0x188 to build the selection is not covered by this machine.
- GOLDDETL 0x0051d190 shares the C text.
