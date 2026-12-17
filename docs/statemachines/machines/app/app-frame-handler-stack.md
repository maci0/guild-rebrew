# Frame handler stack and loop unwinding

Generated from [`data/app/app-frame-handler-stack.json`](../../data/app/app-frame-handler-stack.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Frame loop body (main_RunFrameLoop)](app-frame-loop.md)

Every modal loop passes its own function address to main_RunFrameLoop. The addresses are kept on a stack (main_FrameHandlerStack, 8 bytes per level, depth main_FrameLoopDepth). d2_DialogCloseRequested holds the number of levels that must still unwind: while it is positive each frame call from the top handler pops one level and returns 0, so that loop ends.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-frame-handler-stack)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 19 |  |

Reviewed: a second reader compared every transition with the code.

![Frame handler stack and loop unwinding](../../svg/app/app-frame-handler-stack.svg)

```mermaid
stateDiagram-v2
    state "Running" as s0
    state "Unwinding" as s1
    state "Level popped" as s2
    state "any state" as any_state
    [*] --> s0
    s0 --> s0: frame-top
    s0 --> s0: frame-new [duplicate]
    s0 --> s0: frame-new
    any_state --> s0: frame-none [close_req == 0]
    any_state --> s1: frame-none
    s0 --> s1: exit-to-handler [levels ＞ 0 && levels ≤ depth]
    s0 --> s0: exit-to-handler
    s1 --> s1: exit-to-handler [levels ＞ 0 && levels ≤ depth]
    s1 --> s0: exit-to-handler [levels == 0]
    any_state --> s1: exit-to-game-loop [depth ＞ 1]
    s0 --> s0: exit-to-game-loop
    s1 --> s0: exit-to-game-loop [depth == 1]
    s1 --> s1: exit-to-game-loop
    s0 --> s1: close-one
    s1 --> s1: close-one
    s1 --> s2: frame-top
    s1 --> s1: frame-new
    s2 --> s0: [close_req == 0]
    s2 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Running | `0` | initial | d2_DialogCloseRequested == 0. |  |
| Unwinding |  | normal | d2_DialogCloseRequested > 0. |  |
| Level popped |  | choice | One loop level was just closed. Checks whether more levels still have to close. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Running | frame-top |  | Running | The loop that is already on top asks for another frame and may go on. | `result = 1` |  | `main_RunFrameLoop.c:258` |
| 1 | Running | frame-new | `duplicate` | Running | Reports "MASTER: Function already registrated". | `result = 0` | `ReportClientMessage` | `main_RunFrameLoop.c:269` |
| 2 | Running | frame-new |  | Running | A dialog or other modal loop opens on top of the current one. | `depth++`<br>`result = 1` |  | `main_RunFrameLoop.c:275` |
| 3 | any state | frame-none | `close_req == 0` | Running | A fade or loading loop without handler runs a frame; it is never closed through the stack. | `result = 1` |  | `main_RunFrameLoop.c:289` |
| 4 | any state | frame-none |  | Unwinding | A handler-less frame never pops. | `result = 1` |  | `main_RunFrameLoop.c:289` |
| 5 | Running | exit-to-handler | `levels > 0 && levels <= depth` | Unwinding | Searches the stack from the top down for fn and requests that many pops. An fn that is not on the stack changes nothing. | `close_req = levels` |  | `main_ExitToFrameHandler.c:13` |
| 6 | Running | exit-to-handler |  | Running | The named loop is already on top or is not on the stack, so nothing has to close. |  |  | `main_ExitToFrameHandler.c:11` |
| 7 | Unwinding | exit-to-handler | `levels > 0 && levels <= depth` | Unwinding | A new exit request replaces the pending one with its own level count. | `close_req = levels` |  | `main_ExitToFrameHandler.c:13` |
| 8 | Unwinding | exit-to-handler | `levels == 0` | Running | The named loop is already on top, so the count is set to 0 and the pending close is cancelled. A handler that is not on the stack leaves the count unchanged. | `close_req = 0` |  | `main_ExitToFrameHandler.c:13` |
| 9 | any state | exit-to-game-loop | `depth > 1` | Unwinding | The player leaves the running game, so every open window and dialog above the game loop closes. main_RunGameLoop sits at level 1, so everything above it unwinds. | `exit_game_loop = 1`<br>`close_req = depth - 1` | `main_ExitToFrameHandler` | `main_ExitToGameLoop.c:10` |
| 10 | Running | exit-to-game-loop |  | Running | Only the game loop is on the stack; it will end by its own check of the exit flag. | `exit_game_loop = 1` |  | `main_ExitToGameLoop.c:10` |
| 11 | Unwinding | exit-to-game-loop | `depth == 1` | Running | The game loop is on top while a close is pending; main_ExitToFrameHandler sets the count to 0, so nothing more closes and the game loop ends by its exit flag. | `exit_game_loop = 1`<br>`close_req = 0` |  | `main_ExitToGameLoop.c:10` |
| 12 | Unwinding | exit-to-game-loop |  | Unwinding | The game loop is not on the stack while loops are already closing; the pending count is kept. | `exit_game_loop = 1` |  | `main_ExitToGameLoop.c:10` |
| 13 | Running | close-one |  | Unwinding | The top loop is asked to end, for example a dialog after its button was pressed. | `close_req = 1` |  | `main_RunFrameLoop.c:590` |
| 14 | Unwinding | close-one |  | Unwinding | Another close request arrives while unwinding; the pending count becomes 1. | `close_req = 1` |  | `main_RunFrameLoop.c:590` |
| 15 | Unwinding | frame-top |  | Level popped | The stack slot is zeroed before the depth drops. | `close_req--`<br>`depth = depth > 0 ? depth - 1 : 0`<br>`result = 0` |  | `main_RunFrameLoop.c:279` |
| 16 | Unwinding | frame-new |  | Unwinding | A new handler is refused while a close is pending and nothing is popped. | `result = 0` |  | `main_RunFrameLoop.c:261` |
| 17 | Level popped | automatic | `close_req == 0` | Running | All requested loops are closed; the loop now on top continues normally. |  |  | `main_RunFrameLoop.c:280` |
| 18 | Level popped | automatic |  | Unwinding | More loops must close; the next one ends on its next frame. |  |  | `main_RunFrameLoop.c:280` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame-top` | Frame call from the top handler | The frame loop is entered by the handler that is on top of the stack, the screen or dialog the player currently uses. |
| `frame-new` | Frame call from a new handler | A nested modal loop makes its first call. |
| `frame-none` | Frame call without handler | handler_fn == 0, used by fades and loading. |
| `exit-to-handler` | main_ExitToFrameHandler(fn) | Code asks to close nested dialogs until the named handler is on top again. |
| `exit-to-game-loop` | main_ExitToGameLoop() | Code asks to close every nested screen and return to the round loop. |
| `close-one` | Close the top loop | d2_DialogCloseRequested = 1, written by dialogs and by main_RunFrameLoop itself. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `levels` | input | int | 1 | 0..8 | Levels between the stack top and the handler named in main_ExitToFrameHandler. |
| `duplicate` | input | bool | 0 |  | A new handler address is already somewhere on the stack. |
| `depth` | internal | int | 0 | 0..127 | main_FrameLoopDepth (0x774650). |
| `close_req` | internal | int | 0 |  | d2_DialogCloseRequested (0x774654). |
| `exit_game_loop` | output | bool | 0 |  | main_ExitGameLoopFlag. |
| `result` | output | int | 1 |  | Return value of main_RunFrameLoop. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `main_RunFrameLoop` | C source | RELOC | GOLDTL `0x005373e0` | [`main_RunFrameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_RunFrameLoop.c) |
| `main_ExitToFrameHandler` | C source | RELOC | GOLDTL `0x005356b0` | [`main_ExitToFrameHandler.c`](../../../../src/Develop/DieGildeAddOn/game/main_ExitToFrameHandler.c) |
| `main_ExitToGameLoop` | C source | RELOC | GOLDTL `0x004b5b20` | [`main_ExitToGameLoop.c`](../../../../src/Develop/DieGildeAddOn/game/main_ExitToGameLoop.c) |

## Notes

- The stack has room for 0x400 bytes, 128 entries of 8 bytes. Only the first 4 bytes of an entry (the handler address) are used in these functions.
- main_RunFrameLoop sets d2_DialogCloseRequested itself in three places: line 240 (dead local player during a kind 8 cutscene, value depth - base depth), line 301 (a cutscene started while the fast-forward dialog is open) and line 590 (round end requested while d2_RunWorldHudLoop is on top).
- WinMain zeroes both the depth and the close request after every session (0x545349).
- main_ExitToFrameHandler (GOLDTL 0x005356b0, RELOC) searches the stack from the top for main_RunGameLoop and sets d2_DialogCloseRequested to the depth minus that level; when the handler is not on the stack nothing changes. main_RunFrameLoop refuses a handler that is already on the stack (MASTER Function already registrated), so main_RunGameLoop holds at most one level. Its only direct caller is WinMain (0x00545318), which does not call main_RunFrameLoop itself and zeroes the depth and the close request after every session (0x00545349, 0x00545350). main_RunGameLoop registers itself through main_RunFrameLoop (0x0054405a), so with the empty stack it takes level 1, which the guard depth > 1 and close_req = depth - 1 encode.
