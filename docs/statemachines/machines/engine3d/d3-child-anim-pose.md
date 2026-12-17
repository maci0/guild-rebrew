# Attach point binding and child pose

Generated from [`data/engine3d/d3-child-anim-pose.json`](../../data/engine3d/d3-child-anim-pose.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md) / [Scene object spawn and node kind](d3-object-spawn.md)

A child object can follow a named attach point of its parent model (for example d3_LeftHand, d3_RightHand, d3_Head). d3_StartChildAnimByName binds the name, and d3_UpdateObjectAnimPose places every bound child from the blended animation tracks or from the rest pose.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-child-anim-pose)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Attach point binding and child pose](../../svg/engine3d/d3-child-anim-pose.svg)

```mermaid
stateDiagram-v2
    state "No attach point" as s0
    state "Bound to attach point" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: start [valid && name_found]
    any_state --> s0: start [valid]
    s0 --> s0: start
    s1 --> s1: start
    s1 --> s1: pose [tracks_active]
    s1 --> s1: pose
    s0 --> s0: pose
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No attach point |  | initial | The name at +0xb4 of the child model data is empty. The pose update skips this child. |  |
| Bound to attach point |  | normal | Name copied to +0xb4. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | start | `valid && name_found` | Bound to attach point | The parent model has an attach point of that name: the child is bound to it and placed at once. | `ret = 1`<br>`pose = tracks_active ? 2 : 1` | `d3_BindAnimTrackNodes` `d3_UpdateObjectAnimPose` | `d3_StartChildAnimByName.c:69` |
| 1 | any state | start | `valid` | No attach point | The old name is cleared before the lookup. | `ret = 0` |  | `d3_StartChildAnimByName.c:58` |
| 2 | No attach point | start |  | No attach point | Missing child, name or model data: nothing is bound. | `ret = 0` |  | `d3_StartChildAnimByName.c:77` |
| 3 | Bound to attach point | start |  | Bound to attach point | Invalid arguments leave the binding untouched. | `ret = 0` |  | `d3_StartChildAnimByName.c:77` |
| 4 | Bound to attach point | pose | `tracks_active` | Bound to attach point | The parent is playing an animation that moves the attach point: the child follows the blended hand or head position. | `pose = 2` | `d3_LerpVec3` `d3_BuildEulerRotationMatrix` `d3_MatrixToEulerAngles` `d3_SetNodePosition` `d3_SetObjectRotation` | `0x00431d2b` |
| 5 | Bound to attach point | pose |  | Bound to attach point | No running animation drives the point: the child sits at the attach point's rest position. | `pose = 1` | `d3_SetNodePosition` `d3_SetObjectRotation` | `0x00431c4b` |
| 6 | No attach point | pose |  | No attach point | The child has no attach point name and is left where it is. |  |  | `0x00431c63` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | d3_StartChildAnimByName(child, name) | Game code attaches an item to a named point of a character, for example a tool to the right hand. |
| `pose` | d3_UpdateObjectAnimPose(parent) | The parent's animation advanced and its attached children must follow. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `valid` | input | bool | 1 |  | Child, name, parent and child model data are all present. |
| `name_found` | input | bool | 1 |  | The parent's attach point list contains the name. |
| `tracks_active` | input | bool | 0 |  | Byte +0x594 of the parent model data is set and a running track drives the attach point. |
| `ret` | output | int | 0 |  | Return value of d3_StartChildAnimByName. |
| `pose` | output | int | 0 | 0 = none, 1 = rest pose, 2 = blended tracks | Source of the last child placement. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_StartChildAnimByName` | C source | RELOC | GOLDTL `0x0043a720` | [`d3_StartChildAnimByName.c`](../../../../src/Develop/Units/d3/d3_StartChildAnimByName.c) |
| `d3_UpdateObjectAnimPose` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004316c0` | [`d3_UpdateObjectAnimPose.c`](../../../../src/Develop/Units/d3/d3_UpdateObjectAnimPose.c) |
| `d3_UpdateObjectTrackPose` | native disassembly | SIZE_MISMATCH | GOLD `0x00431ae0` | [`d3_UpdateObjectTrackPose.c`](../../../../src/Develop/Units/d3/d3_UpdateObjectTrackPose.c) |

## Notes

- d3_UpdateObjectAnimPose is SIZE_MISMATCH (1697 bytes). The GOLDTL bytes 0x004316c0 to 0x00431d60 were compared with d3_UpdateObjectAnimPose.c instruction by instruction and agree: early exits on a missing object, model data or attach list (+0x40c), the test of byte +0x594, three track slots of 0x7c bytes from +0x41c with their block at +0x68, four lanes each with 0xff as empty, up to four attach point records of 0xa4 bytes, the rest position lookup in the attach list (count byte +0x2a0, entries of 0x58 bytes), the blend factor weight / frame length, the lerped and weighted target, the lerped rotation matrices summed per record and divided by the record count (1.0 at 0x006628a0) before d3_MatrixToEulerAngles, and the two child loops over +0x200 / +0x1f4.
- GOLD d3_UpdateObjectTrackPose (0x00431ae0, SIZE_MISMATCH, no ADDRESS annotation in the file) was read: its 1697 bytes have the same instruction sequence as GOLDTL 0x004316c0, differing only in the offsets (attach list +0x104, track flag byte +0x288, track slots from +0x110 with block at +0x178, attach count byte +0x208, child list +0x1fc / +0x1f0) and the address of the 1.0 constant (0x005eb780). It is listed as a native source without transitions of its own.
- GOLD 0x0043d6c0 and GOLDDETL 0x004334e0 are RELOC twins of d3_StartChildAnimByName. The attach list holds 4 entries in GOLD and 6 in GOLDTL.
