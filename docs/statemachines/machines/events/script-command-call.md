# Script engine command call

Generated from [`data/events/script-command-call.json`](../../data/events/script-command-call.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md) / [Event script slot lifecycle](script-slot-lifecycle.md) / [Script statement interpreter](script-statement-dispatch.md)

evt_ExecuteCommand calls a registered engine command from a script. It evaluates one expression per declared parameter, converts each by type, checks the closing parenthesis and calls the C function with pointers to the values. A command that wants to wait stores itself in the script's wait field; the script then repeats the call through evt_InvokeExternalCommand on later steps until the command stops asking.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/script-command-call)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 7 | `script +0xc60 (waiting function) and +0xc5c (waiting command descriptor)` |

Reviewed: a second reader compared every transition with the code.

![Script engine command call](../../svg/events/script-command-call.svg)

```mermaid
stateDiagram-v2
    state "No command in progress" as s0
    state "Command function runs" as s1
    state "Waiting on the command" as s2
    state "Bad argument list" as s3
    [*] --> s0
    s0 --> s3: call [argc ＞ 0 && !paren_ok]
    s0 --> s1: call
    s1 --> s2: [wants_wait && (single_step || is_sleep)]
    s1 --> s2: [wants_wait]
    s1 --> s0
    s2 --> s2: tick [wants_wait]
    s2 --> s0: tick
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No command in progress |  | initial | The script is not inside an engine command. |  |
| Command function runs |  | choice | The command's C function has been called with its arguments and has returned. |  |
| Waiting on the command |  | normal | The command asked to be called again. The script executes no statements until the command stops asking: an actor finishes a walk, a sample ends, a Sleep time passes. |  |
| Bad argument list |  | final | The argument list did not end with a closing parenthesis. The script is asked to end. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No command in progress | call | `argc > 0 && !paren_ok` | Bad argument list | Too many or too few arguments in the script. The log gets Expecting ')' with a hint about the parameter count. | returns `0` | `evt_EvaluateExpression` `evt_LogScriptError` `evt_RequestScriptExit` | `evt_ExecuteCommand.c:80` |
| 1 | No command in progress | call |  | Command function runs | The arguments are ready: integers and floats as 32 bit values, a byte as the low byte of a union whose upper three bytes are not cleared (evt_ExecuteCommand.c:68), strings copied into 0x60 byte buffers. The function is called with one pointer per argument. |  | `evt_EvaluateExpression` | `evt_ExecuteCommand.c:88` |
| 2 | Command function runs | automatic | `wants_wait && (single_step \|\| is_sleep)` | Waiting on the command | The command waits. Its arguments are stored in the script, strings in freshly allocated copies, together with the command descriptor so the call can be repeated. | `args_saved = 1` |  | `evt_ExecuteCommand.c:131` |
| 3 | Command function runs | automatic | `wants_wait` | Waiting on the command | A command set the wait field outside single step mode and is not Sleep. Neither the arguments nor the descriptor are saved, so +0xc5c keeps its old value (0 after a finished or freshly reset call) and evt_InvokeExternalCommand, called by evt_RunGfxScript while +0xc60 is set, reads the descriptor through it. Whether any command sets the wait field in this case was not traced. |  |  | `evt_ExecuteCommand.c:118` |
| 4 | Command function runs | automatic |  | No command in progress | The command finished at once. A command declared with return type 7 (float) returns the bits left in evt_NativeMathResultBits. | returns `result` |  | `evt_ExecuteCommand.c:133` |
| 5 | Waiting on the command | tick | `wants_wait` | Waiting on the command | The repeat call set the wait field again: still busy. The descriptor is kept for the next step. |  |  | `evt_InvokeExternalCommand.c:72` |
| 6 | Waiting on the command | tick |  | No command in progress | The repeat call left the wait field clear: done. Saved string copies are freed, the argument slots zeroed and the script continues. | `args_saved = 0` |  | `evt_InvokeExternalCommand.c:66` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | evt_ExecuteCommand(cmd) | The interpreter meets a command name in a statement or expression. |
| `tick` | evt_InvokeExternalCommand(script) | A later engine step finds the wait field set and calls the command again. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `argc` | input | int | 0 | 0..7 | Declared parameter count of the command (0 to 7). |
| `paren_ok` | input | bool | 1 |  | The token after the last argument was the closing parenthesis (id 0xd). |
| `wants_wait` | input | bool | 0 |  | The command stored a function address in the wait field at +0xc60 during this call. |
| `is_sleep` | input | bool | 0 |  | The command that waits is Sleep, which may wait in every step mode. |
| `single_step` | input | bool | 0 |  | The script runs in #singlestep mode, where actions must finish first. |
| `args_saved` | output | bool | 0 |  | The argument values were copied into the script (+0xc64) for repeat calls. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `evt_ExecuteCommand` | C source | RELOC | GOLDTL `0x00428ef0` | [`evt_ExecuteCommand.c`](../../../../src/Develop/DieGildeAddOn/game/evt_ExecuteCommand.c) |
| `evt_InvokeExternalCommand` | C source | RELOC | GOLDTL `0x00429490` | [`evt_InvokeExternalCommand.c`](../../../../src/Develop/DieGildeAddOn/game/evt_InvokeExternalCommand.c) |
| `ecmd_Sleep` | C source | RELOC | GOLDTL `0x0040c630` | [`ecmd_Sleep.c`](../../../../src/Develop/DieGildeAddOn/game/ecmd_Sleep.c) |

## Notes

- During a repeat call evt_WaitingScriptTask points at the command descriptor. Commands test it to tell the repeat call from the first call (see ecmd_Sleep and PlayAnimation).
- ecmd_Sleep: the first call records gm_GameTicks at +0xc88 and sets the wait field. Repeat calls keep waiting until the tick counter reaches the recorded value plus ticks / 14; a tick count of -1 waits forever.
- The line counter of the script (+0x118) is advanced once on entry and once more for commands without parameters.
- The descriptor layout used here: name 0x20 bytes, parameter count at +0x20, parameter types at +0x24, function at +0x44, return type after it.
