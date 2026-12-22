# Message box reentry lock

Generated from [`data/ui/ui-d2-message-box-active-lock.json`](../../data/ui/ui-d2-message-box-active-lock.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Modal message box](ui-d2-message-box.md)

The global d2_RunMsgBoxActiveLock. d2_RunMessageBox sets it after loading its form and clears it when its loop ends. A call made while it is set returns 0 at once.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-message-box-active-lock)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 3 | `d2_RunMsgBoxActiveLock` |

Reviewed: a second reader compared every transition with the code.

![Message box reentry lock](../../svg/ui/ui-d2-message-box-active-lock.svg)

```mermaid
stateDiagram-v2
    state "0 free" as s0
    state "1 held" as s1
    [*] --> s0
    s0 --> s1: call
    s1 --> s1: call
    s1 --> s0: loop-end
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 free | `0` | initial | No message box is on screen. |  |
| 1 held | `1` | normal | A message box is on screen and owns the lock. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 free | call |  | 1 held | A message box opens and takes the lock. |  |  | `d2_RunMessageBox.c:272` |
| 1 | 1 held | call |  | 1 held | A second message box is requested while one is open. It is refused and counted. | `refused++` |  | `d2_RunMessageBox.c:251` |
| 2 | 1 held | loop-end |  | 0 free | The open message box closes and releases the lock. |  |  | `d2_RunMessageBox.c:321` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | d2_RunMessageBox called | Any game code asks for a message box. |
| `loop-end` | Box loop ends | The frame loop of the open box ends. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `refused` | output | int | 0 |  | Calls refused while the lock was held. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunMessageBox` | C source | RELOC | GOLDTL `0x00526660` | [`d2_RunMessageBox.c`](../../../../src/Develop/Units/d2.v1/d2_RunMessageBox.c) |
