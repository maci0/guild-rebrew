# Create character at scene object

Generated from [`data/characters/ch-create-at-scene-object.json`](../../data/characters/ch-create-at-scene-object.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md)

ch_CreateCharacterAtSceneObject spawns a character at a named scene object, turns it to the object's heading, places it on the ground and initializes its walk fields.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-create-at-scene-object)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Create character at scene object](../../svg/characters/ch-create-at-scene-object.svg)

```mermaid
stateDiagram-v2
    state "No character" as s0
    state "Character created and placed" as s1
    [*] --> s0
    s0 --> s0: create [!object_found]
    s0 --> s0: create [!create_ok]
    s0 --> s1: create
    s1 --> s1: create [object_found && create_ok]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No character |  | initial | No character has been created by this call. |  |
| Character created and placed |  | normal | The character stands on the ground at the marker and faces the marker's direction. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No character | create | `!object_found` | No character | The scene has no marker of that name, so no character is created. |  |  | `ch_CreateCharacterAtSceneObject.c:51` |
| 1 | No character | create | `!create_ok` | No character | The marker exists but the character could not be created. |  | `d3_TransformPoint` `ch_CreateAtPosition` | `ch_CreateCharacterAtSceneObject.c:55` |
| 2 | No character | create |  | Character created and placed | The character is turned to the marker's heading, put on the ground and gets its status text. Preloads bewegung/gehen, clears model +0x48, sets speed (+0x1a0) to 0.7 and the target field (+0x23c) to -1. | `walker_class = 4`<br>`active = 1` | `d3_FindSceneObject` `d3_TransformPoint` `ch_CreateAtPosition` `d3_TransformDirection` `d3_SignedPlanarAngle` `d3_SetObjectRotation` `ch_PlaceOnGround` `d3_InvalidateSubTreeFlags` `ch_PreloadCharacterMotions` `RegisterStatusText` | `ch_CreateCharacterAtSceneObject.c:64` |
| 3 | Character created and placed | create | `object_found && create_ok` | Character created and placed | Each successful call creates another character. | `walker_class = 4`<br>`active = 1` |  | `ch_CreateCharacterAtSceneObject.c:54` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `create` | ch_CreateCharacterAtSceneObject() | Game code spawns a character at a named marker of the scene, for example at a door. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `object_found` | input | bool | 1 |  | d3_FindSceneObject found the named object (flags 0x100). |
| `create_ok` | input | bool | 1 |  | ch_CreateAtPosition returned a character. |
| `walker_class` | output | int | 0 |  | Byte +0x240, passed to FindPath by the walk code. |
| `active` | output | bool | 0 |  | Field +0x2c. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_CreateCharacterAtSceneObject` | C source | RELOC | GOLDTL `0x0053b090` | [`ch_CreateCharacterAtSceneObject.c`](../../../../src/Develop/DieGildeAddOn/game/ch_CreateCharacterAtSceneObject.c) |

## Notes

- GOLD stores the owner pointer at model +0x200, GOLDTL and GOLDDETL at +0x204.
- ch_PreloadCharacterMotions loads each named motion that is not loaded yet, attaches it once and removes it again; walking and cart pulling are loaded as looping (ch_character_motions.c:104).
