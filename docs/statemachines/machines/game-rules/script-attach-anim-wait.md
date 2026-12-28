# Script command ecmd_AttachAnim wait

Generated from [`data/game-rules/script-attach-anim-wait.json`](../../data/game-rules/script-attach-anim-wait.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Missions, scripts and debug keys](map-game-rules-missions.md)

The scene script commands ecmd_AttachAnim and ecmd_AttachAnimLooped start an animation on a character. In blocking script mode the script then sleeps and the same function is polled until none of the character's three animation slots is busy.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/script-attach-anim-wait)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 4 (Micro) | 2 | 4 | `evt_CurrentScript + 0xc60 (wait function pointer)` |

Reviewed: a second reader compared every transition with the code.

![Script command ecmd_AttachAnim wait](../../svg/game-rules/script-attach-anim-wait.svg)

```mermaid
stateDiagram-v2
    state "Script running" as s0
    state "Waiting for animation" as s1
    [*] --> s0
    s0 --> s1: command [blocking]
    s0 --> s0: command
    s1 --> s1: poll [slots_busy]
    s1 --> s0: poll
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Script running |  | initial | The script executes commands. No ecmd_AttachAnim wait is pending. |  |
| Waiting for animation |  | normal | The script sleeps until the character has finished the animation. +0xc60 of the script holds ecmd_AttachAnim as wait function. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Script running | command | `blocking` | Waiting for animation | The .baf animation is loaded if needed and queued on the character. Because the script is in blocking mode it goes to sleep until the animation ends. | `attached = valid` | `d3_FindAnimByName` `d3_LoadAnimStream` `d3_AttachAnimationToContext` | `ecmd_AttachAnim:54` |
| 1 | Script running | command |  | Script running | The animation is queued on the character and the script carries on at once. | `attached = valid` | `d3_FindAnimByName` `d3_LoadAnimStream` `d3_AttachAnimationToContext` | `ecmd_AttachAnim:51` |
| 2 | Waiting for animation | poll | `slots_busy` | Waiting for animation | The character is still animating, so the wait function is registered again and the script stays asleep. |  |  | `ecmd_AttachAnim:24` |
| 3 | Waiting for animation | poll |  | Script running | All three animation slots are empty. The wait is not renewed and the script resumes with its next command. |  |  | `ecmd_AttachAnim:28` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `command` | ecmd_AttachAnim(character, animation, kind) | The script reaches the command. |
| `poll` | script task polls | The script scheduler calls the function again because it is registered as the wait function of the sleeping task. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `blocking` | input | bool | 1 |  | Dword +0xc84 of evt_CurrentScript is 1: script commands wait for their animation. |
| `valid` | input | bool | 1 |  | The animation name is not empty and the character has an animation context (+0x1cc). |
| `slots_busy` | input | bool | 1 |  | One of the 3 animation slot pointers of the character's draw data is set (offset 0x484, 0x178 in Gold, stride 0x7c). |
| `attached` | output | bool | 0 |  | d3_AttachAnimationToContext was called. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ecmd_AttachAnim` | C source | EXACT | GOLDTL `0x0040ed40` | [`commands_d3.c`](../../../../src/Develop/Units/script/commands_d3.c) |
| `ecmd_AttachAnimLooped` | C source | EXACT | GOLDTL `0x0040eff0` | [`commands_d3.c`](../../../../src/Develop/Units/script/commands_d3.c) |

## Notes

- ecmd_AttachAnim sets layer bit 0x10, plus 0x08 when kind is 0, with queue 1 and loop 1. ecmd_AttachAnimLooped sets layer 0x10 only when kind is 1, passes kind as mode, and logs 'ecmd_AttachAnimLooped(): Could not find animation-file...' when the attach fails (ecmd_AttachAnimLooped:54).
- The poll branch is taken when evt_WaitingScriptTask is set and its field +0x44 equals the function itself (ecmd_AttachAnim:18).
- ecmd_AttachAnimLooped also tests the draw data pointer for null in the poll loop (ecmd_AttachAnimLooped:24).
