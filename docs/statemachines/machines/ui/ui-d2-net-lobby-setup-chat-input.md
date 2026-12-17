# Lobby chat input toggle

Generated from [`data/ui/ui-d2-net-lobby-setup-chat-input.json`](../../data/ui/ui-d2-net-lobby-setup-chat-input.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Network lobby setup screen](ui-d2-net-lobby-setup.md)

Flag in the lobby loop that tracks whether the chat edit control is active. Selecting the control or pressing Enter starts typing. Deselecting it or pressing Enter again reads the text, clears the control and sends a non-empty line to the selected player or to everyone.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-net-lobby-setup-chat-input)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 6 | `flag (ebp-4)` |

Reviewed: a second reader compared every transition with the code.

![Lobby chat input toggle](../../svg/ui/ui-d2-net-lobby-setup-chat-input.svg)

```mermaid
stateDiagram-v2
    state "0 Not typing" as s0
    state "1 Typing" as s1
    [*] --> s0
    s0 --> s1: control-selected
    s0 --> s1: key-enter
    s1 --> s0: control-deselected [text_len != 0]
    s1 --> s0: control-deselected
    s1 --> s0: key-enter [text_len != 0]
    s1 --> s0: key-enter
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Not typing | `0` | initial | The chat line is not being edited. |  |
| 1 Typing | `1` | normal | The player is typing a chat line. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Not typing | control-selected |  | 1 Typing | The player clicks into the chat line and starts typing. |  |  | `0x00592b5b` |
| 1 | 0 Not typing | key-enter |  | 1 Typing | The player presses Enter to start a chat line; the chat control gets the keyboard focus. |  | `d2_SelectControl` | `0x00592b6a` |
| 2 | 1 Typing | control-deselected | `text_len != 0` | 0 Not typing | The player clicks away from the chat line. The typed text is sent to the chosen player, or to everyone when nobody is chosen. | `sent_to = target != -1 ? target : 0` | `d2_GetControlValue` `d2_SetElementValue` `cm_SendChatMessage` | `0x00592bd5` |
| 3 | 1 Typing | control-deselected |  | 0 Not typing | The player clicks away from an empty chat line; nothing is sent. |  | `d2_GetControlValue` `d2_SetElementValue` | `0x00592ba7` |
| 4 | 1 Typing | key-enter | `text_len != 0` | 0 Not typing | The player presses Enter to send the line to the chosen player, or to everyone when nobody is chosen. | `sent_to = target != -1 ? target : 0` | `d2_GetControlValue` `d2_SetElementValue` `cm_SendChatMessage` | `0x00592bd5` |
| 5 | 1 Typing | key-enter |  | 0 Not typing | The player presses Enter on an empty chat line; nothing is sent. |  | `d2_GetControlValue` `d2_SetElementValue` | `0x00592ba7` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `control-selected` | tp_d2_SelectedControl (0x7725d0) is nonzero | The chat edit control has the keyboard focus. |
| `key-enter` | Key scancode 0x1c | The player presses the Enter key. |
| `control-deselected` | tp_d2_SelectedControl is 0 | The chat edit control lost the keyboard focus. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `text_len` | input | int | 5 | 0..71 | Length of the text in the chat control. |
| `target` | input | int | -1 | -1..8 | d2_NetLobbySelectedPlayerId (0x779c40). |
| `sent_to` | output | int | -2 | 0 = everyone, -2 = nothing sent | First argument of the last cm_SendChatMessage call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunNetLobbySetup` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005926f0` | [`d2_RunNetLobbySetup.c`](../../../../src/Develop/Units/d2.v1/d2_RunNetLobbySetup.c) |

## Notes

- The text is copied into a 0x48 byte stack buffer with strcpy before the control is cleared.
- In the inactive state a selected control is tested before the Enter key (0x00592b59).
