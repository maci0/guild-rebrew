# Scroll parchment loop

Generated from [`data/ui/ui-d2-scroll-perga.json`](../../data/ui/ui-d2-scroll-perga.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal loop around the scrolling parchment (Perga). It creates the parchment, updates it every frame and destroys it after a right click ends the frame loop.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-scroll-perga)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Scroll parchment loop](../../svg/ui/ui-d2-scroll-perga.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Scrolling" as s1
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
| Not running |  | initial | The function has not been called yet, so nothing of this dialog is on screen. |  |
| Scrolling |  | normal | The parchment is on screen and its text scrolls. Frame mask 0x657c7. d2_UpdateScrollPerga runs every frame. |  |
| Closed |  | final | The parchment is removed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Scrolling | The parchment is created and starts scrolling. | `alive = 1`<br>`close_requested = 0` | `d2_CreateScrollPerga` | `d2_RunScrollPerga.c:11` |
| 1 | Scrolling | right-click |  | Scrolling | The player ends the scroll with the right mouse button. | `close_requested = 1` |  | `d2_RunScrollPerga.c:14` |
| 2 | Scrolling | frame | `close_requested` | Closed | The parchment is taken off the screen. | `alive = 0` | `d2_DestroyScrollPerga` | `d2_RunScrollPerga.c:18` |
| 3 | Scrolling | frame |  | Scrolling | The text moves on by one frame. |  | `d2_UpdateScrollPerga` | `d2_RunScrollPerga.c:13` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunScrollPerga() | The game shows a scrolling parchment text. Which text it carries is set up in d2_CreateScrollPerga and is not visible here. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the standard way to dismiss a dialog. |
| `frame` | main_RunFrameLoop returns | One pass of the shared frame loop ends. It returns 0 once a close was requested, which ends the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `alive` | output | bool | 0 |  | The parchment exists (between d2_CreateScrollPerga and d2_DestroyScrollPerga). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunScrollPerga` | C source | RELOC | GOLDTL `0x005b4460` | [`d2_RunScrollPerga.c`](../../../../src/Develop/Units/d2.v1/d2_RunScrollPerga.c) |

## Notes

- Only a GOLDTL address (0x005b4460, RELOC) is recorded for this function.
