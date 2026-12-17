# Right click dismiss loop

Generated from [`data/ui/ui-d2-right-click-dismiss-loop.json`](../../data/ui/ui-d2-right-click-dismiss-loop.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Smallest modal loop of the 2D UI. It runs frames with mask 0x677c7 and requests the close when the right mouse button is released. It is meant to follow a read only form, but no code in GoldTL calls it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-right-click-dismiss-loop)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Right click dismiss loop](../../svg/ui/ui-d2-right-click-dismiss-loop.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Waiting for dismissal" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: right-click
    s1 --> s2: frame [close_requested]
    s1 --> s1: frame
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The loop is not running. A caller has just built a form that only shows information. |  |
| Waiting for dismissal |  | normal | The player reads the form. Nothing can be chosen, only dismissed. |  |
| Closed |  | final | The player dismissed the form. The caller destroys it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Waiting for dismissal | The wait for the player's dismissal begins. The flag is not cleared here, so a close request still pending from earlier code ends the loop after the first frame. |  |  | `d2_RunRightClickDismissLoop.c:10` |
| 1 | Waiting for dismissal | right-click |  | Waiting for dismissal | The player dismisses the form with the right mouse button. Nothing is sent. | `close_requested = 1` |  | `d2_RunRightClickDismissLoop.c:11` |
| 2 | Waiting for dismissal | frame | `close_requested` | Closed | The dismissal took effect and the loop returns to the caller. |  |  | `d2_RunRightClickDismissLoop.c:14` |
| 3 | Waiting for dismissal | frame |  | Waiting for dismissal | Nothing asked for a close, so the dialog stays on screen for another frame. |  |  | `d2_RunRightClickDismissLoop.c:14` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunRightClickDismissLoop() | A read only dialog hands control to this shared wait loop. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the general cancel gesture of the 2D UI. |
| `frame` | main_RunFrameLoop returns | One frame of the game ran (input, rendering, network) and control came back to the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunRightClickDismissLoop` | C source | RELOC | GOLDTL `0x005c8090` | [`d2_RunRightClickDismissLoop.c`](../../../../src/Develop/Units/d2.v1/d2_RunRightClickDismissLoop.c) |

## Notes

- The function does not clear d2_DialogCloseRequested itself. Any other code that sets it during the frame also ends the loop.
- Only a GOLDTL address is recorded for this function.
- d2_RunRightClickDismissLoop (0x005c8090) is referenced only from inside itself (its own address passed to main_RunFrameLoop at 0x005c80a9); no other call, jump or data reference exists in GoldTL, so it is probably unused in the shipped game.
