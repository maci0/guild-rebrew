# Script start line

Generated from [`data/events/script-run-line.json`](../../data/events/script-run-line.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md) / [Event script slot lifecycle](script-slot-lifecycle.md)

evt_RunScriptLine starts a loaded script from a text line of arguments. The line is split on spaces into at most the tokens it finds; tokens whose first character is a digit become integers through atoi, all others (also a leading minus sign) stay text. With no argument the script starts through evt_RunScript, with one to seven through evt_CallScriptFunction, which checks the count against the parameters of main.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/script-run-line)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 6 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Script start line](../../svg/events/script-run-line.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Count arguments" as s0
    state "Check script and main" as s1
    state "Too many arguments" as s2
    state "Not started" as s3
    state "Wrong parameter count" as s4
    state "Started" as s5
    [*] --> s0
    s0 --> s2: [argc ＞ 7]
    s0 --> s1
    s1 --> s3: [!parse_ok || !has_main]
    s1 --> s4: [argc ＞ 0 && argc != main_argc]
    s1 --> s5
    s2 --> [*]
    s3 --> [*]
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Count arguments |  | initial, choice | The argument line was split on spaces. The number of tokens selects how the script is started. |  |
| Check script and main |  | choice | The script is parsed and its main function looked up before anything runs. |  |
| Too many arguments |  | final | More than seven tokens: the switch has no case, so nothing happens and the script stays loaded. |  |
| Not started |  | final | The script did not parse or has no main. Missing main is logged as No entrypoint(main) found. A parse failure frees the script on the evt_RunScript path (evt_RunScript.c:37) but not on the evt_CallScriptFunction path (0x0042835e returns 0 with no free). |  |
| Wrong parameter count |  | final | main expects a different number of arguments than the line gave. The error is logged and the script is asked to exit. |  |
| Started |  | final | main was entered with its arguments bound and the script is flagged running. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Count arguments | automatic | `argc > 7` | Too many arguments | Lines with eight or more tokens are dropped without a message. |  |  | `evt_RunScriptLine.c:90` |
| 1 | Count arguments | automatic |  | Check script and main | Zero tokens start main without arguments; one to seven pass the converted values on. |  | `evt_RunScript` `evt_CallScriptFunction` | `evt_RunScriptLine.c:65` |
| 2 | Check script and main | automatic | `!parse_ok \|\| !has_main` | Not started | A broken script or one without main cannot start. | returns `0` | `evt_ParseScript` `evt_FindDefinition` `evt_LogScriptError` | `0x00428375` |
| 3 | Check script and main | automatic | `argc > 0 && argc != main_argc` | Wrong parameter count | The caller passed the wrong number of arguments. The log gets Wrong parameter count and the script is ended, which runs its exit function if it has one. | returns `0` | `evt_LogScriptError` `evt_RequestScriptExit` | `0x00428395` |
| 4 | Check script and main | automatic |  | Started | Arguments are copied to the argument buffers by parameter type (1 integer, 2 byte, 6 string), main is entered, the running bit is set and Run script is logged. | `started = 1`<br>returns `1` | `evt_EnterFunction` | `0x00428457` |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `argc` | input | int | 0 | 0..8 | Number of space separated tokens on the argument line. |
| `parse_ok` | input | bool | 1 |  | evt_ParseScript accepted the script text. |
| `has_main` | input | bool | 1 |  | The script defines a function named main. |
| `main_argc` | input | int | 0 | 0..8 | Parameter count declared by main (byte at +0x24 of the definition). |
| `started` | output | bool | 0 |  | The script was started (return value 1). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `evt_RunScriptLine` | C source | RELOC | GOLDTL `0x004284d0` | [`evt_RunScriptLine.c`](../../../../src/Develop/DieGildeAddOn/game/evt_RunScriptLine.c) |
| `evt_RunScript` | C source | RELOC | GOLDTL `0x00428230` | [`evt_RunScript.c`](../../../../src/Develop/DieGildeAddOn/game/evt_RunScript.c) |
| `evt_CallScriptFunction` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00428340` | [`evt_CallScriptFunction.c`](../../../../src/Develop/DieGildeAddOn/game/evt_CallScriptFunction.c) |
| `evt_StartGfxScript` | C source | RELOC | GOLDTL `0x004e44b0` | [`evt_StartGfxScript.c`](../../../../src/Develop/DieGildeAddOn/game/evt_StartGfxScript.c) |
| `ecmd_RunScriptInt` | C source | RELOC | GOLDTL `0x0040c4c0` | [`ecmd_RunScriptInt.c`](../../../../src/Develop/DieGildeAddOn/game/ecmd_RunScriptInt.c) |
| `evt_RunScriptCommandLine` | C source | RELOC | GOLD `0x00429c40` | [`evt_RunScriptCommandLine.c`](../../../../src/Develop/DieGildeAddOn/game/evt_RunScriptCommandLine.c) |
| `ecmd_RunScriptWithArgument` | C source | RELOC | GOLD `0x0040b680` | [`ecmd_RunScriptWithArgument.c`](../../../../src/Develop/DieGildeAddOn/game/ecmd_RunScriptWithArgument.c) |

## Notes

- Native check of evt_CallScriptFunction (GOLDTL 0x00428340, SIZE_MISMATCH in C): the branch order is null script, parse failure, missing main, count mismatch, argument copy loop with type tests 6, 1 and 2, evt_EnterFunction, or al,1 on the flags. It agrees with the C body.
- evt_RunScript (no arguments) does not compare a parameter count; the guard argc > 0 on the rejected branch reflects that. evt_RunScript also resets the step mode at +0xc84 to 0, evt_CallScriptFunction does not.
- The script log is a ring of 31 entries (evt_ScriptErrorCount wraps to 0 above 0x1e).
- GOLD uses the twins evt_RunScriptCommandLine (same body) and ecmd_RunScriptWithArgument (same body as ecmd_RunScriptInt). They were compared in C only.
- ecmd_RunScriptInt is the script command that loads another script, copies the caller's context fields +0x104, +0xc8c and +0xc90 into it and starts it with one integer argument. evt_StartGfxScript loads a script and runs it through this line parser unless cutscene skip mode is on.
