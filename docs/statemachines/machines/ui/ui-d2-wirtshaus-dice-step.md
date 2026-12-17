# Tavern dice game display step

Generated from [`data/ui/ui-d2-wirtshaus-dice-step.json`](../../data/ui/ui-d2-wirtshaus-dice-step.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Public places and guild houses](map-ui-places.md)

Shows one step of the dice game in the Wirtshaus (tavern) for a fixed time. The mode picks the text and how the dice are drawn: rolling animations that slow down for modes 1 and 2, a still result for modes 3 and 4. The fast flag skips the animation.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-wirtshaus-dice-step)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 5 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Tavern dice game display step](../../svg/ui/ui-d2-wirtshaus-dice-step.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not displaying" as s0
    state "Pick display" as s1
    state "Mode 1 text animation" as s2
    state "Mode 2 dice animation" as s3
    state "Still dice" as s4
    [*] --> s0
    s0 --> s1: show
    s1 --> s4: [fast || mode == 3 || mode == 4]
    s1 --> s2: [mode == 1]
    s1 --> s3: [mode == 2]
    s1 --> s0
    s2 --> s0: frame [time_up || player_gone]
    s2 --> s2: frame
    s3 --> s0: frame [time_up || player_gone]
    s3 --> s3: frame
    s4 --> s0: frame [time_up || player_gone]
    s4 --> s4: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not displaying |  | initial | The dice game logic is running between display steps. |  |
| Pick display |  | choice | The step kind and the fast flag choose the presentation. |  |
| Mode 1 text animation |  | normal | The announcement with the roller's name is redrawn at growing intervals, which reads as a roll that slows down. |  |
| Mode 2 dice animation |  | normal | Dice icons are redrawn with new faces at growing intervals. |  |
| Still dice |  | normal | The final dice of the player are shown and held. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not displaying | show |  | Pick display | A step is requested with a duration in game ticks. |  |  | `d2_ShowWirtshausDiceStep.c:29` |
| 1 | Pick display | automatic | `fast \|\| mode == 3 \|\| mode == 4` | Still dice | Fast display, or mode 3 or 4: the result dice are drawn once. |  | `io_FormatTextBuffer` `d2_SetForm` `d2_RenderPlayerDiceIcons` | `d2_ShowWirtshausDiceStep.c:66` |
| 2 | Pick display | automatic | `mode == 1` | Mode 1 text animation | The game announces who rolls the dice. Mode 1, text 0x1883. |  | `io_FormatTextBuffer` | `d2_ShowWirtshausDiceStep.c:33` |
| 3 | Pick display | automatic | `mode == 2` | Mode 2 dice animation | The dice roll on the table. Mode 2, text 0x1884. |  | `io_FormatTextBuffer` | `d2_ShowWirtshausDiceStep.c:50` |
| 4 | Pick display | automatic |  | Not displaying | Any other mode shows nothing. |  |  | `d2_ShowWirtshausDiceStep.c:31` |
| 5 | Mode 1 text animation | frame | `time_up \|\| player_gone` | Not displaying | The time is over or the player left the game. |  |  | `d2_ShowWirtshausDiceStep.c:36` |
| 6 | Mode 1 text animation | frame |  | Mode 1 text animation | When the current interval has passed the text is redrawn and the interval grows by half. |  | `main_RunFrameLoop` `d2_SetForm` `d2_RenderDialogIconsAndText` | `d2_ShowWirtshausDiceStep.c:41` |
| 7 | Mode 2 dice animation | frame | `time_up \|\| player_gone` | Not displaying | The time is over or the player left the game. |  |  | `d2_ShowWirtshausDiceStep.c:53` |
| 8 | Mode 2 dice animation | frame |  | Mode 2 dice animation | When the current interval has passed the dice are redrawn and the interval grows by half. |  | `main_RunFrameLoop` `d2_SetForm` `d2_RenderDiceRollIcons` | `d2_ShowWirtshausDiceStep.c:58` |
| 9 | Still dice | frame | `time_up \|\| player_gone` | Not displaying | The time is over or the player left the game. |  |  | `d2_ShowWirtshausDiceStep.c:72` |
| 10 | Still dice | frame |  | Still dice | The result stays on screen while frames run. |  | `main_RunFrameLoop` | `d2_ShowWirtshausDiceStep.c:76` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `show` | d2_ShowWirtshausDiceStep(...) | The dice game asks for one step to be displayed. |
| `frame` | frame | One frame of the wait loop. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `mode` | input | int | 1 | 1..4 | Step kind 1 to 4. Text ids 0x1883 to 0x1886. |
| `fast` | input | bool | 0 |  | Seventh argument: nonzero shows the still dice for every mode. |
| `time_up` | input | bool | 0 |  | gm_GameTicks reached start + duration. |
| `player_gone` | input | bool | 0 |  | The local player's entity byte +4 is 0 (the player slot is no longer active). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowWirtshausDiceStep` | C source | RELOC | GOLDTL `0x005a0cd0` | [`d2_ShowWirtshausDiceStep.c`](../../../../src/Develop/Units/d2.v1/d2_ShowWirtshausDiceStep.c) |

## Notes

- The redraw interval starts at 2 ticks and is multiplied by 1.5 after every redraw.
- The wait loops call main_RunFrameLoop(0, 0x777c7) with no handler, so this is not a dialog of its own; it runs inside the dice game dialog.
- Modes 3 and 4 differ only in the text id. In Text_M08_Wirtshaus_Wuerfelspiel.res, 0x1885 (_WS_GAME_EVT_ENOUGH) is "%s raises the stake by %T and grins..." and 0x1886 (_WS_GAME_EVT_RETREAT) is "%s gives up with a shake of the head...", so mode 3 shows the named player raising the stake without throwing and mode 4 the named player giving up. Modes 1 and 2 use 0x1883 (_WS_GAME_EVT_FIRST, "%s throws...") and 0x1884 (_WS_GAME_EVT_PLAY_AND_PAY, raises the stake and throws).
