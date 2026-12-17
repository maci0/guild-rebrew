# Attached model follow (cart)

Generated from [`data/characters/ch-attached-model-follow.json`](../../data/characters/ch-attached-model-follow.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character update pass (ch_Update)](ch-update-frame.md)

A character can pull an attached model, referenced by the record at +0x124. The record caches the character's last position. ch_UpdateAttachedModelPosition moves the model behind the character at a distance of 70 units whenever the character left the cached position, and eases its height to the ground.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-attached-model-follow)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Attached model follow (cart)](../../svg/characters/ch-attached-model-follow.svg)

```mermaid
stateDiagram-v2
    state "Cache equals character position" as s0
    state "Character moved since the last update" as s1
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: owner-moved
    s1 --> s1: owner-moved
    s0 --> s0: update [!has_record || !force]
    s1 --> s1: update [!has_record]
    any_state --> s0: update [cell_found && plain_cell]
    any_state --> s0: update [cell_found && force]
    any_state --> s0: update [cell_found]
    any_state --> s0: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Cache equals character position |  | initial | The pulled model is where it belongs behind the character. |  |
| Character moved since the last update |  | normal | The character has moved and the pulled model has not followed yet. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Cache equals character position | owner-moved |  | Character moved since the last update | The character moved away from the position the model was last placed for. |  |  | `character_c/ch_UpdateAttachedModelPosition.c:101` |
| 1 | Character moved since the last update | owner-moved |  | Character moved since the last update | The character moved again before the model caught up. |  |  | `character_c/ch_UpdateAttachedModelPosition.c:101` |
| 2 | Cache equals character position | update | `!has_record \|\| !force` | Cache equals character position | The character did not move and no forced update was asked for, so the model stays. | `height_mode = 0` |  | `character_c/ch_UpdateAttachedModelPosition.c:103` |
| 3 | Character moved since the last update | update | `!has_record` | Character moved since the last update | The character pulls nothing, so there is no model to move. | `height_mode = 0` |  | `character_c/ch_UpdateAttachedModelPosition.c:98` |
| 4 | any state | update | `cell_found && plain_cell` | Cache equals character position | The model is placed behind the character on flat ground and keeps its height. | `height_mode = 0` | `d3_SetNodePosition` `d3_ComputeYawToTarget` `d3_SetObjectRotation` `d3sm_3D2SuperMap` | `character_c/ch_UpdateAttachedModelPosition.c:141` |
| 5 | any state | update | `cell_found && force` | Cache equals character position | A forced update places the model and snaps it to the floor height at once. | `height_mode = 1` | `d3_SetNodePosition` `d3_ComputeYawToTarget` `d3_SetObjectRotation` `d3sm_3D2SuperMap` `d3_GetFloorHeight` | `character_c/ch_UpdateAttachedModelPosition.c:160` |
| 6 | any state | update | `cell_found` | Cache equals character position | The model is placed behind the character and its height eases toward the floor. | `height_mode = 2` | `d3_SetNodePosition` `d3_ComputeYawToTarget` `d3_SetObjectRotation` `d3sm_3D2SuperMap` `d3_GetFloorHeight` | `character_c/ch_UpdateAttachedModelPosition.c:163` |
| 7 | any state | update |  | Cache equals character position | The model's place is outside the map grid, so it is moved without a height correction. | `height_mode = 0` | `d3_SetNodePosition` `d3_ComputeYawToTarget` `d3_SetObjectRotation` `d3sm_3D2SuperMap` | `character_c/ch_UpdateAttachedModelPosition.c:166` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `owner-moved` | character moved | Position differs from the cache by more than 0.01. |
| `update` | ch_UpdateAttachedModelPosition() | The per frame character update moves the pulled model, for example a cart, to follow its owner. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_record` | input | bool | 1 |  | Record pointer (+0x124) is not null. |
| `force` | input | bool | 0 |  | Second argument: update even without movement and snap the height. |
| `cell_found` | input | bool | 1 |  | d3sm_3D2SuperMap mapped the model position. |
| `plain_cell` | input | bool | 0 |  | Cell type is 0 or 13 and the scene has no floor object (+0xac). |
| `height_mode` | output | int | 0 | 0 = unchanged, 1 = snapped, 2 = eased by 25 percent | How the model height was set. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_UpdateAttachedModelPosition` | C source | RELOC | GOLDTL `0x00403e20` | [`ch_UpdateAttachedModelPosition.c`](../../../../src/Develop/DieGildeAddOn/game/character_c/ch_UpdateAttachedModelPosition.c) |

## Notes

- The model is turned to face the character.
- On an overlay scene the floor height replaces the grid height unless it is more than 5 units lower; scenes with context index 0 add 3 units (ch_UpdateAttachedModelPosition.c:153).
- The floor height variable is read uninitialized when the scene has no floor object and the cell type is neither 0 nor 13 (ch_UpdateAttachedModelPosition.c:153); the code is modeled as written.
