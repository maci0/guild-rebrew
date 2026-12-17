# Control animation run flag

Generated from [`data/ui/ui-d2-control-animation-state.json`](../../data/ui/ui-d2-control-animation-state.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

Per animation slot run flag of a control of kind 4. Mode 0 rewinds and stops the animation, mode 1 jumps to the last frame and marks it running.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-control-animation-state)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 2 | `d2_AnimationSlots[control.value_088].running` |

Reviewed: a second reader compared every transition with the code.

![Control animation run flag](../../svg/ui/ui-d2-control-animation-state.svg)

```mermaid
stateDiagram-v2
    state "running = 0" as s0
    state "running = 1" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: mode0 [slotOk]
    any_state --> s1: mode1 [slotOk]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| running = 0 | `0` | initial | The animated control is rewound to its first frame and stands still. |  |
| running = 1 | `1` | normal | The animated control was put on its last frame and is marked as playing. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | mode0 | `slotOk` | running = 0 | A caller resets an animated UI control to its first frame and stops it. No caller of this function is present in the recovered C. | `frame = 0` |  | `d2_SetControlAnimationState.c:33` |
| 1 | any state | mode1 | `slotOk` | running = 1 | A caller puts an animated UI control on its last frame and marks it running. | `frame = lastFrame` |  | `d2_SetControlAnimationState.c:37` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `mode0` | d2_SetControlAnimationState(slot, 0) | A caller asks to stop and rewind the control animation. |
| `mode1` | d2_SetControlAnimationState(slot, 1) | A caller asks to jump the control animation to its end and run it. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slotOk` | input | bool | 1 |  | Control index is at most 0x400 and the control kind is 4. |
| `lastFrame` | input | int | 9 | 0..255 | seq[0x16] - 1 of the animation slot. |
| `frame` | output | int | 0 |  | d2_AnimationSlots[n].frame. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_SetControlAnimationState` | C source | RELOC | GOLDTL `0x00473030` | [`d2_SetControlAnimationState.c`](../../../../src/Develop/Units/d2.v1/d2_SetControlAnimationState.c) |

## Notes

- Other mode values change nothing. Only a GOLDTL address is recorded for this function.
