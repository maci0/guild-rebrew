# Deferred save requests in the frame loop

Generated from [`data/app/app-pending-save.json`](../../data/app/app-pending-save.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Frame loop body (main_RunFrameLoop)](app-frame-loop.md)

Two save requests are parked until a frame runs without flag 0x200000 in main_LoopFlags. A nonempty title in cm_SaveRequestTitle with cm_SaveRequestSlot triggers opt_MakeNetworkSave; a positive main_FrameCountdownTicks triggers cm_SaveGameAndWait once per frame.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-pending-save)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Deferred save requests in the frame loop](../../svg/app/app-pending-save.svg)

```mermaid
stateDiagram-v2
    state "Nothing pending" as s0
    state "Save title pending" as s1
    state "Countdown running" as s2
    [*] --> s0
    s0 --> s1: request-save
    s2 --> s1: request-save
    s0 --> s2: request-wait
    s2 --> s2: request-wait
    s1 --> s1: request-wait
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
| 0 | Nothing pending | request-save |  | Save title pending | A command asked for a named save; it will be written at the end of a frame. |  |  | `main_RunFrameLoop:533` |
| 1 | Countdown running | request-save |  | Save title pending | A named save is requested while a countdown already runs. |  |  | `main_RunFrameLoop:533` |
| 2 | Nothing pending | request-wait |  | Countdown running | Another player asked for a save-and-wait; it runs at the next frame end that allows saving. | `countdown++` |  | `cm_ExSysMessage:149` |
| 3 | Countdown running | request-wait |  | Countdown running | A further request while the countdown runs adds one more save-and-wait frame. | `countdown++` |  | `cm_ExSysMessage:149` |
| 4 | Save title pending | request-wait |  | Save title pending | A save-and-wait request arrives while a named save is still waiting. | `countdown++` |  | `cm_ExSysMessage:149` |
| 5 | Save title pending | frame | `!hold && countdown > 1` | Countdown running | Saving is allowed: the named save is written and the countdown continues. | `name_kind = slot == 1 ? 1 : (slot == 0 ? 0 : 2)`<br>`countdown--`<br>`waits++` | `opt_MakeNetworkSave` `cm_SaveGameAndWait` | `main_RunFrameLoop:534` |
| 6 | Save title pending | frame | `!hold` | Nothing pending | The title is copied and cm_SaveRequestTitle[0] is zeroed before the save. | `name_kind = slot == 1 ? 1 : (slot == 0 ? 0 : 2)`<br>`waits += countdown > 0 ? 1 : 0`<br>`countdown = 0` | `opt_MakeNetworkSave` `cm_SaveGameAndWait` | `main_RunFrameLoop:534` |
| 7 | Countdown running | frame | `!hold && countdown > 1` | Countdown running | One more save-and-wait frame; more remain. | `countdown--`<br>`waits++` | `cm_SaveGameAndWait` | `main_RunFrameLoop:551` |
| 8 | Countdown running | frame | `!hold` | Nothing pending | The last save-and-wait frame ran. | `countdown = 0`<br>`waits++` | `cm_SaveGameAndWait` | `main_RunFrameLoop:551` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `request-save` | Title stored in cm_SaveRequestTitle | System message 15 (cm_ExSysMessage:117) stored the save slot in cm_SaveRequestSlot and a save title in cm_SaveRequestTitle; the frame loop saves at the end of a frame. |
| `request-wait` | main_FrameCountdownTicks + 1 | System message 17 (cm_ExSysMessage:149) names a player other than the local one, or -1, and adds one to the frame countdown; the save-and-wait routine runs once more at a frame end. |
| `frame` | End of a frame | A frame ends and the frame loop checks whether a save is waiting. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slot` | input | int | 1 |  | cm_SaveRequestSlot. |
| `hold` | input | bool | 0 |  | main_LoopFlags & 0x200000. |
| `countdown` | internal | int | 0 |  | main_FrameCountdownTicks (unsigned): frames on which cm_SaveGameAndWait still has to run. |
| `name_kind` | output | int | -1 | 0 = AUTOSAVE, 1 = QUICKSAVE, 2 = GILDE_SAVEGAME_<slot>, -1 = none | Save file name used. |
| `waits` | output | int | 0 |  | Number of cm_SaveGameAndWait calls. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_RunFrameLoop` | C source | EXACT | GOLDTL `0x005373e0` | [`hud.c`](../../../../src/Develop/DieGildeAddOn/main/hud.c) |
| `cm_ExSysMessage` | C source | EXACT | GOLDTL `0x004c9550` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- cm_SaveRequestTitle and cm_SaveRequestSlot are written by system message 15 and main_FrameCountdownTicks is incremented by system message 17, both in the command dispatcher in command.c.
- cm_SaveGameAndWait(flags, txt_TextEntries[0x1cb2]) is called on every counted frame, not only when the countdown ends.
