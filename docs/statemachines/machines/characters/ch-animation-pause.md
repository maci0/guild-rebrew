# Animation pause toggle

Generated from [`data/characters/ch-animation-pause.json`](../../data/characters/ch-animation-pause.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character flag word (+0x8c)](ch-character-flags.md)

ch_SetAnimationPaused deactivates or reactivates the current clip of a character that has an action, and mirrors the state in flag 0x4. ch_Update skips characters with that flag.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-animation-pause)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Animation pause toggle](../../svg/characters/ch-animation-pause.svg)

```mermaid
stateDiagram-v2
    state "Running" as s0
    state "Paused" as s1
    [*] --> s0
    s0 --> s1: pause [has_action && cur_anim]
    s0 --> s0: pause
    s1 --> s1: pause
    s1 --> s0: resume [has_action && cur_anim]
    s1 --> s1: resume
    s0 --> s0: resume
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Running | `flag 0x4 clear` | initial | The character animates and takes part in the per frame update. |  |
| Paused | `flag 0x4 set` | normal | The character is frozen in its current pose and the per frame update skips it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Running | pause | `has_action && cur_anim` | Paused | A character that is busy with an animated action is frozen in place. |  | `d3_DeactivateObjectAnimation` | `ch_animation_camera.c:25` |
| 1 | Running | pause |  | Running | The character has no action or no clip, so there is nothing to freeze. |  |  | `ch_animation_camera.c:17` |
| 2 | Paused | pause |  | Paused | The character is already frozen. |  |  | `ch_animation_camera.c:29` |
| 3 | Paused | resume | `has_action && cur_anim` | Running | The frozen clip plays on from where it stopped. |  | `d3_SetObjectAnimationActive` | `ch_animation_camera.c:32` |
| 4 | Paused | resume |  | Paused | Without an action or a clip the call returns and the flag stays set. |  |  | `ch_animation_camera.c:17` |
| 5 | Running | resume |  | Running | The character was not frozen, so the resume changes nothing. |  |  | `ch_animation_camera.c:37` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `pause` | ch_SetAnimationPaused(obj, 1) | Game code freezes a character's animation, for example while a camera shot holds the scene. |
| `resume` | ch_SetAnimationPaused(obj, 0) | Game code lets a frozen character animate again. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_action` | input | bool | 1 |  | Queue head (+0x128) is not null. |
| `cur_anim` | input | bool | 1 |  | Current clip (+0x70) is not null. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_SetAnimationPaused` | C source | RELOC | GOLDTL `0x00405540` | [`ch_animation_camera.c`](../../../../src/Develop/DieGildeAddOn/game/ch_animation_camera.c) |

## Notes

- ch_GetCameraView in the same file maps a view index 0 to 3 to a fixed camera offset and rotation, lowered by 15 units for a sitting character. It is a lookup and not part of this machine.
- GOLD has the same function under the name ch_SetObjectAnimationPaused (0x00404c20, 94 bytes, RELOC, ch_SetObjectAnimationPaused.c), directly before ch_GetCameraView (0x00404c80); its body is identical to the GOLDTL one.
