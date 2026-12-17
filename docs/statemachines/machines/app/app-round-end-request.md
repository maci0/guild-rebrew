# Round end request flag

Generated from [`data/app/app-round-end-request.json`](../../data/app/app-round-end-request.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Frame loop body (main_RunFrameLoop)](app-frame-loop.md)

main_RoundEndRequested (0x774960) latches the end of the playable part of a round. The frame loop sets it when the clock reaches 23:00 offline, when the server announced the round end, or when the player ends the round with the End key or the HUD clock. While set, the world HUD loop is told to close. main_RunGameLoop clears it before the next world HUD loop.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-round-end-request)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Round end request flag](../../svg/app/app-round-end-request.svg)

```mermaid
stateDiagram-v2
    state "Not requested" as s0
    state "Requested" as s1
    [*] --> s0
    s0 --> s1: frame [!suppress && !tutorial && ((!close_req && !insi…]
    s0 --> s1: end-key [!suppress && !advance_open && !network && all_c…]
    s0 --> s0: end-key [!suppress && !advance_open && !network]
    s1 --> s1: frame [!close_req && hud_on_top]
    s1 --> s0: world-hud-start
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not requested | `0` | initial | The round is being played and nobody has asked to end it. |  |
| Requested | `1` | normal | The round is ending. The world HUD is closed so that main_RunGameLoop can show the summary. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not requested | frame | `!suppress && !tutorial && ((!close_req && !inside_building && server_round_end) \|\| (offline && hour >= 0x17))` | Requested | The day is over: the player sees message box g_14a5524 (flags 0xc4) and all windows close so that the round can end. Sets main_LoopFlags \|= 0x100000 and unwinds to main_RunGameLoop. | `clock_paused = 1` | `tb_SetCallbackPaused` `d2_RunMessageBox` `main_ExitToFrameHandler` | `main_RunFrameLoop.c:576` |
| 1 | Not requested | end-key | `!suppress && !advance_open && !network && all_controllable` | Requested | The player ends the round by hand while controlling all characters; no message box is shown. |  | `main_ExitToFrameHandler` | `main_RunFrameLoop.c:510` |
| 2 | Not requested | end-key | `!suppress && !advance_open && !network` | Not requested | Without gm_AllEntitiesControllable the key opens the fast-forward dialog instead. |  | `main_RunAdvanceGameDialog` | `main_RunFrameLoop.c:507` |
| 3 | Requested | frame | `!close_req && hud_on_top` | Requested | The world HUD loop is told to close so the round can end. | `close_world_hud = 1` |  | `main_RunFrameLoop.c:588` |
| 4 | Requested | world-hud-start |  | Not requested | A new round of play begins, so the old end request is forgotten. ai_SysMessageRoundFlag and main_RoundEndRequested are zeroed just before d2_RunWorldHudLoop. | `clock_paused = 0`<br>`close_world_hud = 0` |  | `0x00544403` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | Frame loop check | The frame loop checks once per frame whether the round should end. |
| `end-key` | End key (0xcf) or click on the HUD clock | The player presses the End key (scan code 0xcf) or clicks the HUD clock to end the round early. |
| `world-hud-start` | main_RunGameLoop starts the world HUD | The session code starts the world HUD for a new round and clears an old request. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `suppress` | input | bool | 0 |  | Flag bit 0x10000 of the frame call. |
| `close_req` | input | bool | 0 |  | d2_DialogCloseRequested != 0. |
| `inside_building` | input | bool | 0 |  | d2_InsideBuildingActive. |
| `server_round_end` | input | bool | 0 |  | ai_SysMessageRoundFlag (0xfb5744). |
| `offline` | input | bool | 1 |  | nt_ClientSocket == -1. |
| `hour` | input | int | 8 | 0..23 | gm_GameTimeHour. |
| `tutorial` | input | bool | 0 |  | Mode bit 0x80. |
| `network` | input | bool | 0 |  | Mode bit 0x04. |
| `advance_open` | input | bool | 0 |  | main_AdvanceDialogActive. |
| `all_controllable` | input | bool | 0 |  | gm_AllEntitiesControllable. |
| `hud_on_top` | input | bool | 1 |  | The top frame handler is d2_RunWorldHudLoop. |
| `clock_paused` | output | bool | 0 |  | gm_AdvanceGameClock timer callback paused. |
| `close_world_hud` | output | bool | 0 |  | d2_DialogCloseRequested was set to 1 for the world HUD loop. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_RunFrameLoop` | C source | RELOC | GOLDTL `0x005373e0` | [`main_RunFrameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunFrameLoop.c) |
| `main_RunGameLoop` | native disassembly | NEAR_MATCHING | GOLDTL `0x005438c0` | [`main_RunGameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunGameLoop.c) |

## Notes

- The reset is read from the GoldTL bytes of main_RunGameLoop (SIZE_MISMATCH). The setters are in main_RunFrameLoop, which is RELOC.
- One more writer: d2_ShowEndRoundDialog (GOLDTL 0x538480, RELOC) runs form "Runde beenden" and, when the player picks button 2, sets main_RoundEndRequested to 1 and unwinds to main_RunGameLoop (d2_ShowEndRoundDialog.c:31). Its write is at 0x005384e5. No caller of it was found in the source tree, and a byte scan of GoldTL finds no call, jump or pointer to 0x00538480 outside the function itself, so this writer is probably never reached.
- The clock is resumed by main_RunGameLoop in its round end (tb_SetCallbackPaused(gm_AdvanceGameClock, 0) at 0x5445b1), only on the offline path.
- Direct writes in GoldTL: set to 1 at 0x00537c0f and 0x00537e2a (main_RunFrameLoop) and 0x005384e5 (d2_ShowEndRoundDialog), cleared at 0x00544403 (main_RunGameLoop).
