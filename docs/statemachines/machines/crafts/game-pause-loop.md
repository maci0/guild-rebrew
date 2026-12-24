# Game pause

Generated from [`data/crafts/game-pause-loop.json`](../../data/crafts/game-pause-loop.json). Do not edit.

[Atlas](../../README.md) / [crafts](README.md) / [All systems of the game](../app/game-systems.md) / [Crafts overview](crafts-overview.md)

d2_PauseGameLoop freezes the game. It stops the game timer, shows the Pause banner, leaves the world HUD state and runs the frame loop with changed flags until the space key (scancode 0x39) is pressed or the frame loop ends.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/game-pause-loop)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 4 | `tb_TimerPaused` |

![Game pause](../../svg/crafts/game-pause-loop.svg)

```mermaid
stateDiagram-v2
    state "Game running" as s0
    state "Paused" as s1
    [*] --> s0
    s0 --> s1: pause
    s1 --> s1: frame [loop_alive]
    s1 --> s0: frame
    s1 --> s0: space
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Game running |  | initial | Time passes and the world HUD is active. |  |
| Paused | `1` | normal | Game time stands still and the word Pause is shown. Frames are still drawn with loop flag 0x100000 set and 0x2000 cleared. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Game running | pause |  | Paused | The player pauses the game. The timer stops and the Pause banner appears. | `timer_paused = 1`<br>`world_hud = 0`<br>`banner = 1` | `d2_ShowStatusBanner` | `d2_PauseGameLoop:6` |
| 1 | Paused | frame | `loop_alive` | Paused | The game stays paused and keeps drawing frames. |  | `main_RunFrameLoop` | `d2_PauseGameLoop:9` |
| 2 | Paused | frame |  | Game running | The frame loop ended (for example the game is being left). The pause is undone on the way out. | `timer_paused = 0`<br>`world_hud = 1`<br>`banner = 0` | `d2_ShowStatusBanner` | `d2_PauseGameLoop:15` |
| 3 | Paused | space |  | Game running | The space bar ends the pause. The banner is cleared and time runs again. | `timer_paused = 0`<br>`world_hud = 1`<br>`banner = 0` | `d2_ShowStatusBanner` | `d2_PauseGameLoop:10` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `pause` | d2_PauseGameLoop() | main_RunFrameLoop calls it when the space bar (0x39) is pressed in the world view while no pause menu is open, client mode flag 4 is clear and no alternate selection mode is active. |
| `frame` | main_RunFrameLoop(0, flags) | One frame while paused, with no key or another key pressed. |
| `space` | io_LastKeyScancode == 0x39 | The player presses the space bar to go on playing. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `loop_alive` | input | bool | 1 |  | main_RunFrameLoop(0, flags) returned nonzero. |
| `timer_paused` | output | bool | 0 |  | Game time stands still (tb_TimerPaused). |
| `world_hud` | output | bool | 1 |  | gm_InWorldHud. While it is 0 the music scheduler and other world HUD logic do nothing. |
| `banner` | output | bool | 0 |  | The word Pause is shown on the screen. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_PauseGameLoop` | C source | RELOC | GOLDTL `0x005e4c50` | [`lc_location.c`](../../../../src/Develop/Units/d2.v1/lc_location.c) |

## Notes

- gm_InWorldHud is set to 1 on exit whatever its value was before the pause.
- Loop flag 0x2000 probably enables keyboard handling in main_RunFrameLoop (an inference, not checked); 0x100000 suppresses picking with the mouse.
- The function stood in one file with d2_RunKerkerplanHotspot, which is why it is filed with this slice.
