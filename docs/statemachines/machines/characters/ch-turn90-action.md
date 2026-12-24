# Turn 90 action (kind 7)

Generated from [`data/characters/ch-turn90-action.json`](../../data/characters/ch-turn90-action.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character action dispatch](ch-action-queue.md)

Handler of action kind 7. It waits until the character has no clip or morph playing, then on its first run attaches a quarter turn clip chosen by the sign of the angle and starts a two key transform animation that rotates the character. Later runs remove the entry once the clip or the transform animation has finished; when the clip ends the stored target rotation is applied.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-turn90-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 9 | `task +0xc (zustand) and task +0xf0 (started)` |

Reviewed: a second reader compared every transition with the code.

![Turn 90 action (kind 7)](../../svg/characters/ch-turn90-action.svg)

```mermaid
stateDiagram-v2
    state "Not started (zustand 0)" as s0
    state "Turning" as s1
    state "Entry removed" as s2
    [*] --> s0
    s0 --> s0: tick [owner_busy && !started]
    s0 --> s1: tick [angle_mrad ≥ 200 && attach_ok]
    s0 --> s1: tick [angle_mrad ＜ -200 && attach_ok]
    s0 --> s1: tick
    s1 --> s2: tick [anim && anim_done && !clip]
    s1 --> s2: tick [clip && clip_done]
    s1 --> s1: tick [anim && anim_done && clip]
    s1 --> s2: tick [!clip && !anim]
    s1 --> s1: tick
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not started (zustand 0) | `zustand 0` | initial | The turn was queued and has not started. |  |
| Turning |  | normal | The character rotates, with a quarter turn clip when the angle is at least 0.2 radians either way. |  |
| Entry removed |  | final | The turn is over and the action left the queue. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not started (zustand 0) | tick | `owner_busy && !started` | Not started (zustand 0) | Another clip or morph is still playing, so the run is skipped; the counter goes back to 0 after the queue increments it, and the next run tries again. | `zustand = -1` |  | `0x00407a17` |
| 1 | Not started (zustand 0) | tick | `angle_mrad >= 200 && attach_ok` | Turning | A clearly positive angle attaches bewegung/dreh_90_links; the rotation key time comes from the clip's last frame. | `started = 1`<br>`clip = 1`<br>`anim = 1` | `ch_AttachAni` `d3_CreateObjectAnimation` | `0x00407b14` |
| 2 | Not started (zustand 0) | tick | `angle_mrad < -200 && attach_ok` | Turning | A clearly negative angle attaches bewegung/dreh_90_rechts; the rotation key time comes from the clip's last frame. | `started = 1`<br>`clip = 1`<br>`anim = 1` | `ch_AttachAni` `d3_CreateObjectAnimation` | `0x00407b0c` |
| 3 | Not started (zustand 0) | tick |  | Turning | The angle is below 0.2 radians either way or no clip could be attached, so the character only rotates, with the second key at time 8. | `started = 1`<br>`anim = 1` | `d3_CreateObjectAnimation` | `0x00407cc5` |
| 4 | Turning | tick | `anim && anim_done && !clip` | Entry removed | The rotation without a clip has finished, so the animation is freed and the entry removed. | `anim = 0` | `d3_FreeObjectAnimation` `ch_RemoveQueueEntry` | `0x00407cfe` |
| 5 | Turning | tick | `clip && clip_done` | Entry removed | The turn clip has ended: it is removed from the model, the rotation stored in the entry (+0x18..+0x20) is applied, the transform animation is freed and the entry removed. +0x70 is not cleared and still points at the removed clip. | `anim = 0` | `d3_RemoveObjectAnimation` `d3_SetObjectRotation` `d3_FreeObjectAnimation` `ch_RemoveQueueEntry` | `0x00407d0f` |
| 6 | Turning | tick | `anim && anim_done && clip` | Turning | The rotation finished before the clip; the animation is freed and the action waits for the clip to end. | `anim = 0` | `d3_FreeObjectAnimation` | `0x00407ceb` |
| 7 | Turning | tick | `!clip && !anim` | Entry removed | Neither a clip nor a transform animation is left, so the entry is removed. |  | `ch_RemoveQueueEntry` | `0x00407d71` |
| 8 | Turning | tick |  | Turning | Clip and rotation are still running; nothing changes this frame. |  |  | `0x00407d79` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | ch_ExecuteTurn90() | The per frame run of this action while it is the head of the character's queue. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owner_busy` | input | bool | 0 |  | The character still has a clip (+0x70) or a morph (+0x7c) from an earlier action. |
| `started` | internal | bool | 0 |  | Byte +0xf0 of the entry, set once the turn has been started. |
| `zustand` | internal | int | 0 | -1.. | Call counter of the entry (+0xc); the queue increments it after every run. |
| `angle_mrad` | input | int | 0 |  | Turn angle in thousandths of a radian: parameter +0x30 converted from degrees, made relative to the current heading and wrapped to plus or minus pi when parameter +0x34 is set. |
| `attach_ok` | input | bool | 1 |  | ch_AttachAni returned a clip for the chosen turn animation. |
| `clip` | internal | bool | 0 |  | The character holds a clip in +0x70. |
| `anim` | internal | bool | 0 |  | The character holds a transform animation in +0x78. |
| `clip_done` | input | bool | 0 |  | Bit 0x20 of byte +0x6d of the clip: the clip has played to its end. |
| `anim_done` | input | bool | 0 |  | Bit 0x20 of byte +0x2d of the transform animation: the rotation has finished. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_ExecuteTurn90` | native disassembly | RELOC | GOLDTL `0x004079f0` | [`ch_ExecuteTurn90.c`](../../../../src/Develop/DieGildeAddOn/game/ch_ExecuteTurn90.c) |

## Notes

- The busy test runs on every call before the first-call branch, but once started is set it no longer applies, so it only delays the start.
- Native check: GOLDTL 0x004079f0 sets the counter to -1 at 0x00407a17, pushes dreh_90_links at 0x00407b14 for angles of 0.2 and above and dreh_90_rechts at 0x00407b0c for angles below -0.2, sets the started byte at 0x00407b2a and handles later calls from 0x00407cda (clip end at 0x00407d0f, final remove at 0x00407d71), the same branches as the C body. GOLD 0x00406e60 has the same branches.
- When parameter +0x34 is zero the target rotation stored in the entry is the current rotation plus the angle; when it is set the entry's rotation fields are not written by this handler.
- The direction choice agrees with ch_StartTurn90Animation (see ch-turn90-start).
- After the clip-end removal +0x70 keeps its pointer (no store between 0x00407d0f and 0x00407d51, ch_ExecuteTurn90:108-116), so the next ch_CheckAniMorph pass sees an ended clip there and runs its own delta and removal on it before clearing the slot.
- A NaN angle fails both comparisons, so no clip is attached.
