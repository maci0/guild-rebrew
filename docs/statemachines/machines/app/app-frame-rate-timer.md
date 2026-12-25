# Frame rate sampling timer

Generated from [`data/app/app-frame-rate-timer.json`](../../data/app/app-frame-rate-timer.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Client program flow (WinMain)](app-winmain-program-flow.md) / [Engine open sequence (main_OpenEngine)](app-engine-open.md)

A timer callback, main_SampleFrameCounter, copies the number of frames counted by main_RunFrameLoop into main_FrameRate and resets the counter. The callback is registered when the engine opens and removed at shutdown.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-frame-rate-timer)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Frame rate sampling timer](../../svg/app/app-frame-rate-timer.svg)

```mermaid
stateDiagram-v2
    state "Not registered" as s0
    state "Sampling" as s1
    [*] --> s0
    s0 --> s1: open
    s1 --> s1: frame
    s1 --> s1: sample
    s1 --> s0: close
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not registered |  | initial | No frame rate is measured. |  |
| Sampling |  | normal | Frames are counted and the timer turns the count into the frame rate value at a fixed interval. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not registered | open |  | Sampling | The engine registers the callback with period argument 0x47. The same function also clears the per-entity tint flags and the active bomb table. |  | `tb_OpenFunction` | `main_InitFrameProfile:3` |
| 1 | Sampling | frame |  | Sampling | One more frame was drawn and counts towards the frame rate. | `frames++` |  | `main_RunFrameLoop:487` |
| 2 | Sampling | sample |  | Sampling | The count since the last sample becomes the current frame rate. | `rate = frames`<br>`frames = 0` |  | `main_SampleFrameCounter:5` |
| 3 | Sampling | close |  | Not registered | The callback is removed during shutdown (called from main_ShutdownGameModules). |  | `tb_CloseFunction` | `main_CloseFrameRateTimer:3` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | main_InitFrameProfile() | The engine start-up registers the frame rate sampler with the timer module. |
| `frame` | main_RunFrameLoop counts a frame | The frame loop finished drawing one frame and counts it. |
| `sample` | Timer fires | The timer module calls the sampler after its fixed interval. |
| `close` | main_CloseFrameRateTimer() | Shutdown removes the sampler from the timer module. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `frames` | internal | int | 0 |  | main_FrameCounter. |
| `rate` | output | int | 0 |  | main_FrameRate (stored as float). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_InitFrameProfile` | C source | RELOC | GOLDTL `0x00525eb0` | [`main_InitFrameProfile.c`](../../../../src/Develop/DieGildeAddOn/game/main_InitFrameProfile.c) |
| `main_CloseFrameRateTimer` | C source | RELOC | GOLDTL `0x00525ee0` | [`main_CloseFrameRateTimer.c`](../../../../src/Develop/DieGildeAddOn/game/main_CloseFrameRateTimer.c) |
| `main_SampleFrameCounter` | C source | RELOC | GOLDTL `0x00525e90` | [`main_SampleFrameCounter.c`](../../../../src/Develop/DieGildeAddOn/game/main_SampleFrameCounter.c) |
| `main_InitFrameRateTimer` | C source | RELOC | GOLD `0x00520f10` | [`main_InitFrameRateTimer.c`](../../../../src/Develop/DieGildeAddOn/game/main_InitFrameRateTimer.c) |
| `main_RunFrameLoop` | C source | RELOC | GOLDTL `0x005373e0` | [`main_RunFrameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunFrameLoop.c) |

## Notes

- Gold calls the open function main_InitFrameRateTimer (0x520f10); it clears the same two tables at Gold addresses 0x75e920 and 0x935c00.
- The unit of the 0x47 argument of tb_OpenFunction is defined in the timer module, outside this slice.
