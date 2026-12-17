# Deferred save requests in the frame loop

Generated from [`data/app/app-pending-save.json`](../../data/app/app-pending-save.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Frame loop body (main_RunFrameLoop)](app-frame-loop.md)

Two save requests are parked until a frame runs without flag 0x200000 in main_LoopFlags. A nonempty title in g_774988 with cm_SaveRequestSlot triggers ls_SaveNetworkGame; a positive main_FrameCountdownTicks triggers cm_SaveGameAndWait once per frame.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-pending-save)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 8 |  |

Not yet reviewed by a second reader.

![Deferred save requests in the frame loop](../../svg/app/app-pending-save.svg)

```mermaid
stateDiagram-v2
    state "Nothing pending" as s0
    state "Save title pending" as s1
    state "Countdown running" as s2
    [*] --> s0
    s0 --> s1: request-save
    s2 --> s1: request-save
    s0 --> s2: request-wait [ticks ＞ 0]
    s1 --> s1: request-wait [ticks ＞ 0]
    s1 --> s2: frame [!hold && countdown ＞ 1]
    s1 --> s0: frame [!hold]
    s2 --> s2: frame [!hold && countdown ＞ 1]
    s2 --> s0: frame [!hold]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Nothing pending |  | initial | No save is waiting. |  |
| Save title pending |  | normal | A save was requested with a title and waits for a frame that allows saving. |  |
| Countdown running |  | normal | A save-and-wait is repeated for a few frames; the count says how many remain. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Nothing pending | request-save |  | Save title pending | A command asked for a named save; it will be written at the end of a frame. |  |  | `main_RunFrameLoop.c:600` |
| 1 | Countdown running | request-save |  | Save title pending | A named save is requested while a countdown already runs. |  |  | `main_RunFrameLoop.c:600` |
| 2 | Nothing pending | request-wait | `ticks > 0` | Countdown running | A command asked for a save-and-wait that lasts the given number of frames. | `countdown = ticks` |  | `main_RunFrameLoop.c:617` |
| 3 | Save title pending | request-wait | `ticks > 0` | Save title pending | A countdown is started while a named save is still waiting. | `countdown = ticks` |  | `main_RunFrameLoop.c:617` |
| 4 | Save title pending | frame | `!hold && countdown > 1` | Countdown running | Saving is allowed: the named save is written and the countdown continues. | `name_kind = slot == 1 ? 1 : (slot == 0 ? 0 : 2)`<br>`countdown--`<br>`waits++` | `ls_SaveNetworkGame` `cm_SaveGameAndWait` | `main_RunFrameLoop.c:601` |
| 5 | Save title pending | frame | `!hold` | Nothing pending | The title is copied and g_774988[0] is zeroed before the save. | `name_kind = slot == 1 ? 1 : (slot == 0 ? 0 : 2)`<br>`waits += countdown > 0 ? 1 : 0`<br>`countdown = 0` | `ls_SaveNetworkGame` `cm_SaveGameAndWait` | `main_RunFrameLoop.c:601` |
| 6 | Countdown running | frame | `!hold && countdown > 1` | Countdown running | One more save-and-wait frame; more remain. | `countdown--`<br>`waits++` | `cm_SaveGameAndWait` | `main_RunFrameLoop.c:618` |
| 7 | Countdown running | frame | `!hold` | Nothing pending | The last save-and-wait frame ran. | `countdown = 0`<br>`waits++` | `cm_SaveGameAndWait` | `main_RunFrameLoop.c:618` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `request-save` | Title stored in g_774988 | Code outside this slice stored a save title in g_774988; the frame loop saves at the end of a frame. |
| `request-wait` | main_FrameCountdownTicks set | Code outside this slice set a positive frame countdown; the save-and-wait routine then runs on that many frame ends. |
| `frame` | End of a frame | A frame ends and the frame loop checks whether a save is waiting. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slot` | input | int | 1 |  | cm_SaveRequestSlot. |
| `hold` | input | bool | 0 |  | main_LoopFlags & 0x200000. |
| `ticks` | input | int | 0 | 0..8 | Value written to main_FrameCountdownTicks by the requester. |
| `countdown` | internal | int | 0 |  | main_FrameCountdownTicks. |
| `name_kind` | output | int | -1 | 0 = AUTOSAVE, 1 = QUICKSAVE, 2 = GILDE_SAVEGAME_<slot>, -1 = none | Save file name used. |
| `waits` | output | int | 0 |  | Number of cm_SaveGameAndWait calls. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_RunFrameLoop` | C source | RELOC | GOLDTL `0x005373e0` | [`main_RunFrameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunFrameLoop.c) |

## Notes

- Who writes g_774988, cm_SaveRequestSlot and main_FrameCountdownTicks is outside this slice (command handlers).
- cm_SaveGameAndWait(flags, g_14ac5e8) is called on every counted frame, not only when the countdown ends.
