# Quick chat line overlay

Generated from [`data/ui/ui-d2-quick-chat-overlay.json`](../../data/ui/ui-d2-quick-chat-overlay.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

Shows the most recent chat line in a small box for 0x23a ticks after it arrived, unless the full chat console is open.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-quick-chat-overlay)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 4 | `d2_QuickChatFormId` |

Reviewed: a second reader compared every transition with the code.

![Quick chat line overlay](../../svg/ui/ui-d2-quick-chat-overlay.svg)

```mermaid
stateDiagram-v2
    state "No box" as s0
    state "Chat line shown" as s1
    [*] --> s0
    s0 --> s1: update [recent && !console_open]
    s1 --> s1: update [recent && !console_open]
    s1 --> s0: update
    s0 --> s0: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No box |  | initial | d2_QuickChatFormId is -1. |  |
| Chat line shown |  | normal | The form misc\quickchat shows the text of lb_QuickChatBuffer. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No box | update | `recent && !console_open` | Chat line shown | A fresh chat line exists: the box is loaded and filled. |  | `d2_LoadForm` `d2_CenterForm` `d2_SetForm` `io_AppendText` | `d2_UpdateQuickChatOverlay.c:45` |
| 1 | Chat line shown | update | `recent && !console_open` | Chat line shown | The box is refilled with the current buffer. |  | `d2_SetForm` `io_AppendText` | `d2_UpdateQuickChatOverlay.c:51` |
| 2 | Chat line shown | update |  | No box | The line is old or the console was opened: the box is destroyed. |  | `d2_DestroyForm` | `d2_UpdateQuickChatOverlay.c:59` |
| 3 | No box | update |  | No box | No chat line arrived in the last moments or the full chat console is open, so no box appears. |  |  | `d2_UpdateQuickChatOverlay.c:56` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d2_UpdateQuickChatOverlay() | Per frame update. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `recent` | input | bool | 0 |  | A chat line arrived less than 0x23a ticks ago (d2_QuickChatLastTick is set and recent). |
| `console_open` | input | bool | 0 |  | The top frame handler is d2_RunChatConsole. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateQuickChatOverlay` | C source | RELOC | GOLDTL `0x00536b10` | [`d2_UpdateQuickChatOverlay.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateQuickChatOverlay.c) |

## Notes

- GOLD frees the window slot with d2_FreeWindowSlot instead of d2_DestroyForm.
- d2_QuickChatLastTick starts at -1 (never).
- Writers of d2_QuickChatLastTick: cm_ex_handlers.c:67 stamps gm_GameTicks when a chat line arrives, and d2_RunChatConsole.c:71 sets it to 0, so a line read in the console is not shown again in the box afterwards. When d2_LoadForm returns -1 the box stays absent and the load is retried next frame.
