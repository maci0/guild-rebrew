# Cannon aim input

Generated from [`data/game-rules/cannon-aim-input.json`](../../data/game-rules/cannon-aim-input.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Fights and movement](map-game-rules-combat.md)

Per-call aim handler (GOLDTL 0x00536740) with no caller: no call and no stored pointer to it exists in the GOLDTL program, so the game never runs it. When called, it updates active bombs; while Right Shift is held it sets the aiming cursor, a left click fires at the character under the mouse and a right click drops a bomb on the ground point under the mouse.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cannon-aim-input)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 10 | `io_RightShiftKeyDown` |

Reviewed: a second reader compared every transition with the code.

![Cannon aim input](../../svg/game-rules/cannon-aim-input.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Normal cursor" as s0
    state "Aiming" as s1
    state "Left click?" as s2
    state "Right click?" as s3
    [*] --> s0
    s0 --> s2: frame [shift]
    s0 --> s0: frame
    s1 --> s2: frame [shift]
    s1 --> s0: frame
    s2 --> s3: [left_pressed && character_hovered]
    s2 --> s3: [left_pressed]
    s2 --> s3
    s3 --> s1: [right_released && ground_hit]
    s3 --> s1: [right_released]
    s3 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Normal cursor | `0` | initial | Right Shift is up. Only bombs already placed keep running. |  |
| Aiming | `1` | normal | Right Shift is held. The aim cursor 0x21 is shown and mouse buttons fire or place bombs. |  |
| Left click? |  | choice | Decides whether the left click fires a shot this frame. |  |
| Right click? |  | choice | Decides whether the right click places a bomb this frame. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Normal cursor | frame | `shift` | Left click? | The player presses Right Shift and the aiming cursor appears. |  | `cut_UpdateActiveBombs` | `gm_HandleCannonAimInput.c:24` |
| 1 | Normal cursor | frame |  | Normal cursor | Nothing to aim. Running bombs are still updated. |  | `cut_UpdateActiveBombs` | `gm_HandleCannonAimInput.c:23` |
| 2 | Aiming | frame | `shift` | Left click? | The player keeps aiming; this frame's mouse buttons are checked. |  | `cut_UpdateActiveBombs` | `gm_HandleCannonAimInput.c:24` |
| 3 | Aiming | frame |  | Normal cursor | The player let go of Right Shift. The function stops setting cursor 0x21 and ignores the mouse buttons; it does not reset the cursor itself. |  | `cut_UpdateActiveBombs` | `gm_HandleCannonAimInput.c:24` |
| 4 | Left click? | automatic | `left_pressed && character_hovered` | Right click? | The shot is heard and the character under the mouse reacts to being hit. The selected person is cleared. | `shots++`<br>`hits++` | `sb_PlayVoice` `cut_PlayHitReaction` | `gm_HandleCannonAimInput.c:26` |
| 5 | Left click? | automatic | `left_pressed` | Right click? | The shot is heard but nobody is under the mouse. The selected person is cleared. | `shots++` | `sb_PlayVoice` | `gm_HandleCannonAimInput.c:26` |
| 6 | Left click? | automatic |  | Right click? | The left button was not pressed, so no shot is fired. |  |  | `gm_HandleCannonAimInput.c:26` |
| 7 | Right click? | automatic | `right_released && ground_hit` | Aiming | A bomb appears on the ground where the player pointed, and the click is consumed. | `bombs++` | `d3sm_RaycastScreenPoint` `d3_GridPointToWorld` `d3_SpawnBombObject` `io_ClearInputButtonFlags` | `gm_HandleCannonAimInput.c:33` |
| 8 | Right click? | automatic | `right_released` | Aiming | The ray met no ground, or the hit point has no grid position. The click is consumed without effect. |  | `d3sm_RaycastScreenPoint` `d3_GridPointToWorld` `io_ClearInputButtonFlags` | `gm_HandleCannonAimInput.c:33` |
| 9 | Right click? | automatic |  | Aiming | The right button was not released, so no bomb is placed. |  |  | `gm_HandleCannonAimInput.c:33` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | gm_HandleCannonAimInput() | One frame passes. Active bombs are updated first, whatever the player does. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `shift` | input | bool | 0 |  | Whether the player holds Right Shift this frame. It arms the aiming mode. |
| `left_pressed` | input | bool | 0 |  | Whether the left mouse button was pressed this frame, which fires a shot. |
| `character_hovered` | input | bool | 0 |  | Whether a character is under the mouse and can be hit. |
| `right_released` | input | bool | 0 |  | Whether the right mouse button was released this frame, which places a bomb. |
| `ground_hit` | input | bool | 1 |  | Whether the mouse ray meets the ground at a valid grid point. |
| `shots` | output | int | 0 |  | Shots fired so far, each with the schuss_s (shot) sound. |
| `hits` | output | int | 0 |  | Characters that played their hit reaction. |
| `bombs` | output | int | 0 |  | Bomb objects placed on the ground. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleCannonAimInput` | C source | RELOC | GOLDTL `0x00536740` | [`gm_HandleCannonAimInput.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleCannonAimInput.c) |

## Notes

- The state is the key itself: the function keeps nothing between frames except the cursor id and the cleared selection.
- Dead code: rebrew binary xrefs finds no caller of 0x00536740 and the 32-bit value 0x00536740 occurs nowhere in Europa1400Gold_TL.exe, so no table points to it either. functions.tsv lists the function only for GOLDTL. The machine describes what the function would do if called.
