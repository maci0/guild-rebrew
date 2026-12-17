# Animation slot node follow window

Generated from [`data/engine3d/d3-anim-slot-node-follow.json`](../../data/engine3d/d3-anim-slot-node-follow.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Frame and scene rendering](map-engine3d-frame.md) / [Scene update cycle (d3_UpdateScene)](d3-scene-update-cycle.md) / [Model animation slot playback](d3-anim-slot-playback.md)

While the frame cursor is inside the window slot+0x14 (start) to slot+0x18 (end), the node at slot+0x30 is moved along animation track slot+0x1c: its new position is the position it had on entering the window plus the track point's offset since the start frame, turned by the animated object's and the node's matrices. Entering the window stores the node position in slot+0x20..0x28 and sets mask 0x40 of slot+0x74. Reaching the end frame clears the mask, the node and all three indexes.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-anim-slot-node-follow)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 7 | `slot+0x74 mask 0x40` |

Reviewed: a second reader compared every transition with the code.

![Animation slot node follow window](../../svg/engine3d/d3-anim-slot-node-follow.svg)

```mermaid
stateDiagram-v2
    state "Unarmed" as s0
    state "Armed" as s1
    state "Following" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: attach
    s0 --> s1: arm
    s1 --> s2: update [frame ≥ start && frame ＜ end]
    s2 --> s2: update [frame ≥ start && frame ＜ end]
    s2 --> s0: update [frame ≥ end]
    s1 --> s1: update
    s2 --> s2: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Unarmed |  | initial | The animation carries no node along a track. One of the three indexes is -1 or the node is null. |  |
| Armed |  | normal | A stretch of the animation is marked during which a node will be carried along. Playback has not reached it yet. Window set, mask 0x40 clear. |  |
| Following | `0x40` | normal | The node at slot+0x30 is being moved with a point of the animated model, starting from where it stood on entry. Mask 0x40 of slot+0x74 set. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | attach |  | Unarmed | A newly attached animation has no follow window. | `start = -1`<br>`end = -1`<br>`track = -1`<br>`node = 0`<br>`moved = 0` |  | `d3_anim_frames.c:186` |
| 1 | Unarmed | arm |  | Armed | Code marks a frame range, a track and a node that the animation will carry, for example an item held in a hand. What uses this in the game is unknown. Values are examples. Native evidence is only the four tests against -1 and null. | `start = 2`<br>`end = 4`<br>`track = 0`<br>`node = 1` |  | `0x00432a24` |
| 2 | Armed | update | `frame >= start && frame < end` | Following | Playback entered the marked range. The node's current position (node+0x4c..0x54) is stored in slot+0x20..0x28 and the node is moved by the track point's offset from the start frame. | `moved = 1` | `d3_LerpVec3` `d3_TransformDirection` `d3_SetNodePosition` | `0x00432a86` |
| 3 | Following | update | `frame >= start && frame < end` | Following | Playback went back before the marked range, so the node is left alone for now. | `moved = 1` | `d3_LerpVec3` `d3_TransformDirection` `d3_SetNodePosition` | `0x00432aa1` |
| 4 | Following | update | `frame >= end` | Unarmed | The window is over. The node is let go where it stands and the window is cleared so it cannot fire again. | `start = -1`<br>`end = -1`<br>`track = -1`<br>`node = 0`<br>`moved = 0` |  | `0x00432a61` |
| 5 | Armed | update |  | Armed | Playback is outside the marked range, so the node is left alone. Before the start frame nothing happens. At or past the end frame with mask 0x40 clear nothing happens either, so the window stays armed. | `moved = 0` |  | `0x00432a52` |
| 6 | Following | update |  | Following | Playback went back before the marked range, so the object is left alone for now. Cursor moved back before the start frame. | `moved = 0` |  | `0x00432a52` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `attach` | d3_AttachAnimationToContext | A new animation is bound to the slot. |
| `arm` | window armed | The writer of slot+0x14, +0x18, +0x1c and +0x30 is not covered by this machine. Sample values are used. |
| `update` | scene update | One scene update for the owning object. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `frame` | input | int | 0 | 0.. | Frame cursor at slot+0x00. |
| `start` | internal | int | -1 |  | First animation frame of the window in which the object follows the node (slot+0x14), -1 when no window is set. |
| `end` | internal | int | -1 |  | Animation frame at which following ends (slot+0x18), -1 when no window is set. |
| `track` | internal | int | -1 |  | Index of the animation track that supplies the offset from the node (slot+0x1c), -1 when unset. |
| `node` | internal | bool | 0 |  | slot+0x30 is not null: the scene node that is carried by the track. |
| `moved` | output | bool | 0 |  | d3_SetNodePosition was called on the node at slot+0x30 in this update. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateSceneObjectAnimCallback` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00432480` | [`d3_UpdateSceneObjectAnimCallback.c`](../../../../src/Develop/Units/d3/d3_UpdateSceneObjectAnimCallback.c) |
| `d3_AttachAnimationToContext` | C source | RELOC | GOLDTL `0x00434970` | [`d3_anim_frames.c`](../../../../src/Develop/Units/d3/d3_anim_frames.c) |
