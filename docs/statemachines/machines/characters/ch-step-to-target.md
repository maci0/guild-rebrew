# Step to target position counter

Generated from [`data/characters/ch-step-to-target.json`](../../data/characters/ch-step-to-target.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md)

Byte +0x110 of a character counts the remaining steps of a short glide to the target position at +0x114. Each ch_StepToTargetPosition call moves the node offset 0.4 units toward the target and decrements the counter.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-step-to-target)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 5 |  |

Not yet reviewed by a second reader.

![Step to target position counter](../../svg/characters/ch-step-to-target.svg)

```mermaid
stateDiagram-v2
    state "No glide" as s0
    state "Gliding" as s1
    [*] --> s0
    s0 --> s1: arm
    s0 --> s0: step
    s1 --> s0: step [reached]
    s1 --> s0: step [steps ≤ 1]
    s1 --> s1: step
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No glide | `0` | initial | The character is not gliding. |  |
| Gliding | `1..255` | normal | The character slides a short distance to a target position without a walk animation. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No glide | arm |  | Gliding | External write; the source line is the gate that reads it. | `steps = arm_steps`<br>`snapped = 0` |  | `ch_StepToTargetPosition.c:20` |
| 1 | No glide | step |  | No glide | No glide is active, so the step does nothing. |  |  | `ch_StepToTargetPosition.c:20` |
| 2 | Gliding | step | `reached` | No glide | The target vector is reset to d3_ZeroVec4. | `steps = 0`<br>`snapped = 1` | `d3_SetObjectPosition` `d3_SetNodePosition` | `ch_StepToTargetPosition.c:52` |
| 3 | Gliding | step | `steps <= 1` | No glide | The budget ran out before the target was reached. The offset stays as it is. | `steps = 0`<br>`snapped = 0` | `d3_SetObjectPosition` | `ch_StepToTargetPosition.c:47` |
| 4 | Gliding | step |  | Gliding | The character slides one step closer and one step of its budget is used up. | `steps--` | `d3_NormalizeVector` `d3_SetObjectPosition` | `ch_StepToTargetPosition.c:47` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `arm` | counter set | The writer of +0x110 and +0x114 was not found in the reconstructed C. |
| `step` | ch_StepToTargetPosition() | The per frame update moves a gliding character one small step toward its target. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `steps` | internal | int | 0 | 0..255 | Counter byte (+0x110). |
| `arm_steps` | input | int | 10 | 1..255 | Step budget written by the caller that starts a glide. |
| `reached` | input | bool | 0 |  | Position plus offset is within 0.4 units of the target. |
| `snapped` | output | bool | 0 |  | Offset cleared and node position set to the reached point. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_StepToTargetPosition` | C source | RELOC | GOLDTL `0x00405760` | [`ch_StepToTargetPosition.c`](../../../../src/Develop/DieGildeAddOn/game/ch_StepToTargetPosition.c) |

## Notes

- ch_StepToTargetPosition exists as a separate function only in GOLDTL. No caller was found in the reconstructed C, and gm_EquipDuelist.c:20 writes an int to +0x110 of a different object type.
