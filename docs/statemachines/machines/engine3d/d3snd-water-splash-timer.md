# Water splash one-shot timer

Generated from [`data/engine3d/d3snd-water-splash-timer.json`](../../data/engine3d/d3snd-water-splash-timer.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Sounds in the 3D world](map-engine3d-sound.md) / [Ambient water sound sources](d3snd-ambient-water-sources.md)

Water ids of 4 and above are not looped. When such a water is found at a shore, a single sound is played at most once per window: only if between 60 and 120 seconds (in the unit gm_GameTicks * 13) have passed since the last one. A longer gap only restarts the timer.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3snd-water-splash-timer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 3 | `d3snd_AmbientLastUpdateTick` |

Reviewed: a second reader compared every transition with the code.

![Water splash one-shot timer](../../svg/engine3d/d3snd-water-splash-timer.svg)

```mermaid
stateDiagram-v2
    state "Waiting" as s0
    state "One-shot played" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: shore-hit [elapsed ＞ 0xea60 && elapsed ＜ 0x1d4c0]
    any_state --> s0: shore-hit [elapsed ＞ 0x1d4c0]
    any_state --> s0: shore-hit
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting |  | initial | No one-shot was played on the last hit. |  |
| One-shot played |  | normal | A single water sound was started with volume and pan of the shore, and the timer restarted. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | shore-hit | `elapsed > 0xea60 && elapsed < 0x1d4c0` | One-shot played | Long enough since the last one and not too long: the sound is heard once. | `played = 1`<br>`elapsed = 0` | `sb_PlayVoice` | `0x0041a07b` |
| 1 | any state | shore-hit | `elapsed > 0x1d4c0` | Waiting | The player was away from this water for more than the window, so the timer only restarts and the sound comes a minute later at the earliest. | `played = 0`<br>`elapsed = 0` |  | `0x0041a0b0` |
| 2 | any state | shore-hit |  | Waiting | Too soon after the last one. Nothing is played. | `played = 0` |  | `0x00419fd3` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `shore-hit` | shore with water id >= 4 in range | The ring probe found such a water within its hearing range. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `elapsed` | input | int | 0 | 0.. | gm_GameTicks * 13 minus d3snd_AmbientLastUpdateTick. |
| `played` | output | bool | 0 |  | A one-shot was started on the last shore hit. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3snd_UpdateAmbientSources` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00419990` | [`d3snd_UpdateAmbientSources.c`](../../../../src/Develop/Units/d3/d3snd_UpdateAmbientSources.c) |

## Findings

Native code differs from the recovered C source here.

- d3snd_UpdateAmbientSources.c:291 divides the sine sum by the just computed volume when it builds the one-shot pan; native GoldTL 0x0041a052 divides by the merged direction count (stack slot written at 0x00419f02, the same divisor the looped path uses at 0x00419f81).

## Notes

- 0xea60 is 60000 and 0x1d4c0 is 120000. An elapsed value of exactly 120000 does nothing.
- Which waters have ids of 4 and above (for example wells or fountains) is not known from this code.
- Pan of the one-shot = (sum of the merged directions' sines / number of merged directions + 1) * 63, as for looped sources; sb_PlayVoice gets (0, name, 1, pan, volume, 0, 0) (pushes at 0x0041a037 to 0x0041a078).
