# Chat console

Generated from [`data/ui/ui-d2-chat-console.json`](../../data/ui/ui-d2-chat-console.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Multiplayer chat input. Shows one receiver checkbox per player house, an edit field and a send button. Sending or cancelling closes the console and stores the checkbox states.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-chat-console)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 3 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Chat console](../../svg/ui/ui-d2-chat-console.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Typing" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-send
    s1 --> s2: key-enter
    s1 --> s2: key-esc
    s1 --> s2: right-click
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Typing |  | normal | Form misc\chatconsole. Each frame redraws lb_QuickChatBuffer and selects the edit control. |  |
| Closed |  | final | d2_ChatFilterChannelFlags[i] takes each checkbox value, the form is destroyed and io_LastKeyScancode is cleared. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Typing | d2_QuickChatLastTick is reset. A checkbox is added for every entity slot of kind 7, preset from d2_ChatFilterChannelFlags. | `sent = 0` | `d2_LoadForm` `d2_AddElementToWindow` `d2_AddWindowTextButton` | `d2_RunChatConsole:20` |
| 1 | Typing | click-send |  | Closed | The player sends the typed line to the ticked receivers. | `sent = 1` | `d2_GetControlValue` `cm_RequestSendChat` | `d2_RunChatConsole:47` |
| 2 | Typing | key-enter |  | Closed | The player sends the typed line with Enter. | `sent = 1` | `d2_GetControlValue` `cm_RequestSendChat` | `d2_RunChatConsole:47` |
| 3 | Typing | key-esc |  | Closed | The player presses Esc to leave the dialog. |  |  | `d2_RunChatConsole:43` |
| 4 | Typing | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  |  | `d2_RunChatConsole:43` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunChatConsole() | The game calls this function. |
| `click-send` | Send button | The player clicks this control of the dialog. |
| `key-enter` | Enter (scancode 0x1c) | The player presses Enter. |
| `key-esc` | Esc (scancode 1) | The player presses Esc. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `sent` | output | bool | 0 |  | cm_RequestSendChat was called. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunChatConsole` | C source | RELOC | GOLDTL `0x00536810` | [`d2_RunChatConsole.c`](../../../../src/Develop/Units/d2.v1/d2_RunChatConsole.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The text is prefixed with a colour code built from the sender's field +0x54 minus 0x59a (d2_RunChatConsole:54).
- Loop flags 0x657c7.
- The receiver array chat.names[8] is a stack local that is never cleared: only entries of ticked checkboxes are written (d2_RunChatConsole:49-53), the others keep whatever the stack held. How the server treats those entries was not traced.
- The checkbox loop scans all 768 entity slots and has no limit of 8 on n, so more than eight slots of kind 7 would write past ids[8] (d2_RunChatConsole:24-32).
