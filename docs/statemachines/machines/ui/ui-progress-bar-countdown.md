# Countdown progress bar

Generated from [`data/ui/ui-progress-bar-countdown.json`](../../data/ui/ui-progress-bar-countdown.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md)

One shared countdown used by timed prompts (court choices, council vote, duel turns, session dialog, auction bids, office candidate election). A reset call stores the start tick and the duration and fills the bar. Every later call returns the remaining share in percent and callers close their prompt when it returns 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-progress-bar-countdown)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 5 | `d2_ProgressBarStartTick, d2_ProgressBarTotalDuration` |

Reviewed: a second reader compared every transition with the code.

![Countdown progress bar](../../svg/ui/ui-progress-bar-countdown.svg)

```mermaid
stateDiagram-v2
    state "Not started" as s0
    state "Counting down" as s1
    state "Expired" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: reset
    s1 --> s2: poll [max(100 - (now - startTick) * 100 / duration, 0…]
    s1 --> s1: poll
    s2 --> s2: poll
    s0 --> s0: poll
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not started |  | initial | The globals hold the values of the previous countdown. |  |
| Counting down |  | normal | The last call returned a value above 0. |  |
| Expired |  | normal | pct is 0. The caller treats this as timeout. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | reset |  | Counting down | A timed prompt starts and the player sees a full time bar. Stores the tick and the duration, disables the bar element for input and shows 100. | `startTick = now`<br>`duration = total`<br>`pct = 100` | `d2_SetElementEnabled` `d2_SetElementValue` | `d2_UpdateProgressBar:7` |
| 1 | Counting down | poll | `max(100 - (now - startTick) * 100 / duration, 0) == 0` | Expired | The elapsed ticks reached the duration: the poll returns 0. | `pct = 0` | `d2_SetElementValue` | `d2_UpdateProgressBar:17` |
| 2 | Counting down | poll |  | Counting down | pct = (1 - elapsed / duration) * 100, truncated, not below 0. | `pct = max(100 - (now - startTick) * 100 / duration, 0)` | `d2_SetElementValue` | `d2_UpdateProgressBar:13` |
| 3 | Expired | poll |  | Expired | Later polls keep returning 0. | `pct = 0` | `d2_SetElementValue` | `d2_UpdateProgressBar:17` |
| 4 | Not started | poll |  | Not started | A poll without a reset computes from the previous countdown's globals. |  | `d2_SetElementValue` | `d2_UpdateProgressBar:13` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `reset` | d2_UpdateProgressBar(h, total, 1) | A timed prompt starts and gives the player a fixed time to decide. |
| `poll` | d2_UpdateProgressBar(h, 0, 0) | The open prompt asks how much time is left. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `now` | input | int | 0 |  | gm_GameTicks. |
| `total` | input | int | 1500 |  | Duration argument of the reset call in ticks. Callers pass 1500 (0x5dc) or cut_TurnDurationTicks * 75. |
| `startTick` | internal | int | 0 |  | d2_ProgressBarStartTick. |
| `duration` | internal | int | 1 |  | d2_ProgressBarTotalDuration. |
| `pct` | output | int | 100 | 0..100 | Return value, also written to the bar element with range 0..100. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateProgressBar` | C source | RELOC | GOLDTL `0x004e6e20` | [`d2_group.c`](../../../../src/Develop/Units/d2.v1/d2_group.c) |

## Notes

- The game computes the percentage in float and truncates. The model uses integer arithmetic, which can differ by one near a step.
- There is one start tick and one duration for the whole client, so two timed prompts cannot count independently.
- Same code in GOLD (0x004e53e0) and GOLDDETL (0x004d35c0).
