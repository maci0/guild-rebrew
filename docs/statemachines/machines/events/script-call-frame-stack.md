# Script call frame stack

Generated from [`data/events/script-call-frame-stack.json`](../../data/events/script-call-frame-stack.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md) / [Event script slot lifecycle](script-slot-lifecycle.md) / [Script statement interpreter](script-statement-dispatch.md)

A script has 16 call frames of 0xb0 bytes at +0x128. evt_EnterFunction opens the first free frame for a script function and binds the arguments to new local variables; evt_PopCallFrame closes the top frame at the function's closing brace or at return. The first frame belongs to main (or to exit) and takes its arguments from the start line instead of from expressions.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/script-call-frame-stack)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 11 | `script +0xc28 (current frame) and the 16 frame slots at +0x128` |

Reviewed: a second reader compared every transition with the code.

![Script call frame stack](../../svg/events/script-call-frame-stack.svg)

```mermaid
stateDiagram-v2
    state "No frame" as s0
    state "In a function" as s1
    state "Out of memory" as s2
    [*] --> s0
    s0 --> s0: enter [!fn_known]
    s1 --> s1: enter [!fn_known]
    s0 --> s1: enter [alloc_ok]
    s1 --> s1: enter [depth ＜ 16 && alloc_ok]
    s1 --> s1: enter [depth ≥ 16]
    s0 --> s2: enter
    s1 --> s2: enter
    s1 --> s0: leave [in_exit]
    s1 --> s1: leave [depth ＞ 1]
    s1 --> s0: leave
    s0 --> s0: leave
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No frame | `0` | initial | No script function is active. This is the state before main is entered and after main has returned. |  |
| In a function |  | normal | At least one frame is in use. The frame pointer at +0xc28 names the function whose statements run. |  |
| Out of memory |  | final | A parameter variable could not be allocated. The script is asked to end. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No frame | enter | `!fn_known` | No frame | A call to a function that does not exist is logged as Unknown function and ignored. |  | `evt_LogScriptError` | `evt_EnterFunction.c:64` |
| 1 | In a function | enter | `!fn_known` | In a function | A call to a function that does not exist is logged as Unknown function and ignored. |  | `evt_LogScriptError` | `evt_EnterFunction.c:64` |
| 2 | No frame | enter | `alloc_ok` | In a function | main or exit is entered. Its parameters take the values the starter placed in the command line argument buffers (integers) and the string argument buffer (strings). | `depth = 1` | `evt_AllocateLocalVariable` | `evt_EnterFunction.c:100` |
| 3 | In a function | enter | `depth < 16 && alloc_ok` | In a function | A nested call. One expression per parameter is evaluated from the script text, a new frame is opened and the values are stored into the callee's parameter variables by type: 1 integer, 2 byte, 7 float, 6 string. | `depth = depth + 1` | `evt_EvaluateExpression` `evt_AllocateLocalVariable` | `evt_EnterFunction.c:81` |
| 4 | In a function | enter | `depth >= 16` | In a function | All 16 frames are taken. The call is logged as Callstack overflow and not made. |  | `evt_LogScriptError` | `evt_EnterFunction.c:74` |
| 5 | No frame | enter |  | Out of memory | No room for a parameter variable. The error is logged and the script ends. |  | `evt_LogScriptError` `evt_RequestScriptExit` | `evt_EnterFunction.c:114` |
| 6 | In a function | enter |  | Out of memory | No room for a parameter variable. The error is logged and the script ends. |  | `evt_LogScriptError` `evt_RequestScriptExit` | `evt_EnterFunction.c:114` |
| 7 | In a function | leave | `in_exit` | No frame | The exit function is finished. evt_PopCallFrame reports 0 without touching the frame, and the caller raises the exit request that frees the script. | `depth = 0`<br>`running = 0`<br>returns `0` |  | `evt_PopCallFrame.c:41` |
| 8 | In a function | leave | `depth > 1` | In a function | A called function returns. Its eight loop entries are cleared, its result is copied to the script, and the caller's frame and read position become current again. | `depth = depth - 1`<br>returns `1` |  | `evt_PopCallFrame.c:57` |
| 9 | In a function | leave |  | No frame | main returns. The last frame is released and the running flag cleared; the caller then asks the script to exit, which runs the exit function if there is one. | `depth = 0`<br>`running = 0`<br>returns `0` |  | `evt_PopCallFrame.c:68` |
| 10 | No frame | leave |  | No frame | No frame is in use, so nothing is popped; the caller treats the 0 as the end of the script and requests its exit. | returns `0` |  | `evt_PopCallFrame.c:49` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | evt_EnterFunction(script, fn) | The interpreter calls a script function, or a start routine enters main or exit. |
| `leave` | evt_PopCallFrame(script) | The closing brace of a function or a return statement is executed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `fn_known` | input | bool | 1 |  | The function descriptor passed to evt_EnterFunction is not null. |
| `alloc_ok` | input | bool | 1 |  | A local variable could be allocated for every parameter. |
| `in_exit` | input | bool | 0 |  | The current frame belongs to the function named exit. |
| `depth` | internal | int | 0 | 0..16 | How deep script functions are nested at the moment; at most 16. |
| `running` | output | bool | 0 |  | The script's running flag (mask evt_SCRIPT_RUNNING of +0x124) as far as this stack controls it. The start routine sets it, evt_EnterFunction does not; evt_PopCallFrame clears it when main returns. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `evt_EnterFunction` | C source | RELOC | GOLDTL `0x00427c40` | [`evt_EnterFunction.c`](../../../../src/Develop/DieGildeAddOn/game/evt_EnterFunction.c) |
| `evt_PopCallFrame` | C source | RELOC | GOLDTL `0x00427b40` | [`evt_PopCallFrame.c`](../../../../src/Develop/DieGildeAddOn/game/evt_PopCallFrame.c) |
| `evt_ReturnFromFunction` | C source | RELOC | GOLDTL `0x00427530` | [`evt_ReturnFromFunction.c`](../../../../src/Develop/DieGildeAddOn/game/evt_ReturnFromFunction.c) |
| `evt_BindScriptCallArguments` | C source | RELOC | GOLD `0x004293b0` | [`evt_BindScriptCallArguments.c`](../../../../src/Develop/DieGildeAddOn/game/evt_BindScriptCallArguments.c) |

## Notes

- evt_EnterFunction ends by setting the script position (+0x118) and the frame position to the function's start offset (+0x20 of the descriptor) and clearing the frame flags.
- evt_ReturnFromFunction evaluates the return expression first, then pops the frame and stores the value in evt_ReturnValue.
- GOLD compiles the same routine as evt_BindScriptCallArguments (0x004293b0); it differs only in calling evt_EvaluateScriptExpression, the GOLD name of the expression evaluator.
- On an allocation failure the new frame is already claimed (function pointer, +0xc28 and splice set at evt_EnterFunction.c:104-106) and the parameters allocated before stay in place; only the exit request ends the script.
- evt_PopCallFrame finds the top frame by scanning from slot 15 down for a non null function pointer.
