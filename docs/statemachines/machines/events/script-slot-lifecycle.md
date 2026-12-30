# Event script slot lifecycle

Generated from [`data/events/script-slot-lifecycle.json`](../../data/events/script-slot-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md)

The event script engine runs the .esc scripts that drive cutscenes, shop greetings and scripted building scenes. It owns 128 script slots of 0xc98 bytes. A slot is free (id -1), loaded, running (flag bit 1 at +0x124), parked on a blocking command (+0xc60 set) or running its exit function (flag bits 1 and 2). evt_ExecuteScripts steps every running slot once per call through evt_ExecuteScript. The client executor saves and restores the current script pointer through the 32-entry script_stack.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/script-slot-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 5 | 18 | `script +0x124 (flags), +0x100 (id), +0xc60 (waiting command)` |

Reviewed: a second reader compared every transition with the code.

![Event script slot lifecycle](../../svg/events/script-slot-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "Free slot" as s0
    state "Loaded, not running" as s1
    state "Running" as s2
    state "Parked on a command" as s3
    state "Running the exit function" as s4
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: load
    s1 --> s2: start [start_ok]
    s1 --> s1: start [!start_ok]
    s2 --> s2: tick
    s2 --> s3: command-blocks
    s3 --> s3: tick [still_blocked]
    s3 --> s2: tick [!still_blocked]
    s2 --> s1: text-end
    s2 --> s4: exit-request [has_exit_def && !exit_started]
    s3 --> s4: exit-request [has_exit_def && !exit_started]
    s1 --> s4: exit-request [has_exit_def && !exit_started]
    s2 --> s0: exit-request [!has_exit_def || exit_started]
    s3 --> s0: exit-request [!has_exit_def || exit_started]
    s1 --> s0: exit-request [!has_exit_def || exit_started]
    s4 --> s4: tick
    s4 --> s0: exit-request
    s4 --> s4: command-blocks
    any_state --> s0: close-all
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Free slot | `-1` | initial | The slot holds no script. Its id field at +0x100 is -1 after engine start; evt_Open writes that value into all 128 slots. |  |
| Loaded, not running | `0` | normal | The script text is in the slot but no statement runs. A script also returns here when its text ends without an exit request. | [Script start line](script-run-line.md) |
| Running | `1` | normal | The interpreter executes statements of the script each time the slot is stepped. | [Script statement interpreter](script-statement-dispatch.md) |
| Parked on a command | `1` | normal | A command is in progress, for example a walk, an animation or a Sleep. Each step repeats it with its saved arguments and no new statement runs. |  |
| Running the exit function | `3` | normal | The script was asked to end and its own exit function runs first, so it can put actors and camera back. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Free slot | load |  | Loaded, not running | A script file is read into the first of the 128 slots whose name is empty. evt_LoadScript copies up to 0xfa00 bytes of the file, normalizes the source, allocates the debug offsets and a 0x400 byte stack, records the current scene context and context id, and gives the slot the next script id. If the file cannot be opened or no slot is free it returns 0 and the slot stays free. |  | `evt_OpenScript` | `evt_StartGfxScript:6` |
| 1 | Loaded, not running | start | `start_ok` | Running | The script starts at main. The step mode is reset to normal and Run script is written to the script log. | `flags = 1`<br>`exit_started = 0` | `evt_PreparseScript` `evt_FindFunction` `evt_EnterFunction` | `evt_RunScript:19` |
| 2 | Loaded, not running | start | `!start_ok` | Loaded, not running | The script has no main function or does not parse, so it never starts. A parse failure in evt_RunScript also frees the slot; that branch is not drawn. |  | `evt_ScriptError` | `evt_RunScript:15` |
| 3 | Running | tick |  | Running | One step of a running script. In multi step mode the statement loop repeats inside this one step. |  | `evt_ParseLine` | `evt_ExecuteScript:34` |
| 4 | Running | command-blocks |  | Parked on a command | A command wants to wait. It stores its own address in the wait field, which stops statement execution until it reports done. |  |  | `ecmd_Sleep:15` |
| 5 | Parked on a command | tick | `still_blocked` | Parked on a command | The parked command is called again and is still busy, so the script keeps waiting. |  | `evt_ReenterCommand` | `evt_ReenterCommand:65` |
| 6 | Parked on a command | tick | `!still_blocked` | Running | The parked command reports done. Its saved arguments are released and the script continues with the next statement in the same step. |  | `evt_ReenterCommand` `evt_ParseLine` | `evt_ReenterCommand:54` |
| 7 | Running | text-end |  | Loaded, not running | The interpreter ran off the end of the script text. The running bit is cleared; nothing frees the slot here. | `flags = 0` |  | `evt_ParseLine:99` |
| 8 | Running | exit-request | `has_exit_def && !exit_started` | Running the exit function | The script should end and has an exit function, which is entered at once in multi step mode so the clean-up runs without delay. | `flags = 3`<br>`exit_started = 1` | `evt_FindFunction` `evt_EnterFunction` `evt_ExecuteScript` | `evt_ExitScript:16` |
| 9 | Parked on a command | exit-request | `has_exit_def && !exit_started` | Running the exit function | An exit request cancels the parked command and then runs the exit function. | `flags = 3`<br>`exit_started = 1` | `evt_FindFunction` `evt_EnterFunction` `evt_ExecuteScript` | `evt_ExitScript:12` |
| 10 | Loaded, not running | exit-request | `has_exit_def && !exit_started` | Running the exit function | A loaded but stopped script still gets its exit function run before removal. | `flags = 3`<br>`exit_started = 1` | `evt_FindFunction` `evt_EnterFunction` `evt_ExecuteScript` | `evt_ExitScript:17` |
| 11 | Running | exit-request | `!has_exit_def \|\| exit_started` | Free slot | The script ends without clean-up code. The log gets the line Script done and the slot is freed. | `flags = 0` | `evt_ScriptError` `evt_FreeScript` | `evt_ExitScript:30` |
| 12 | Parked on a command | exit-request | `!has_exit_def \|\| exit_started` | Free slot | The waiting script is removed without running an exit function. | `flags = 0` | `evt_ScriptError` `evt_FreeScript` | `evt_ExitScript:30` |
| 13 | Loaded, not running | exit-request | `!has_exit_def \|\| exit_started` | Free slot | A stopped script is removed, for example after a wrong parameter count at start. | `flags = 0` | `evt_ScriptError` `evt_FreeScript` | `evt_ExitScript:30` |
| 14 | Running the exit function | tick |  | Running the exit function | The exit function keeps running. A script in this state is stepped even when its scene is not active; the scene context is switched for the step and restored after it. |  | `d3_SelectUniverse` `evt_ParseLine` | `evt_ExecuteScript:25` |
| 15 | Running the exit function | exit-request |  | Free slot | The exit function reached its closing brace, which raises a second exit request. This time the slot is cleared and freed. The linked scene record at +0xc94 gets its script id reset to -1. | `flags = 0` | `evt_ScriptError` `evt_FreeScript` | `evt_ExitScript:25` |
| 16 | Running the exit function | command-blocks |  | Running the exit function | A command inside the exit function may also wait. The same wait field is used; the model keeps the script in the exiting state. |  | `evt_ReenterCommand` | `evt_ExecuteScript:29` |
| 17 | any state | close-all |  | Free slot | All scripts are thrown away at once, for example when the engine shuts a scene down. Every slot with a name or an id other than -1 is freed. | `flags = 0` | `evt_FreeScript` | `evt_FreeAllScripts:9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `load` | evt_LoadScript / evt_OpenScript | Game code loads a script file into a free slot. |
| `start` | evt_RunScript / evt_RunScriptWithCommandline | The loaded script is started at its main function, with or without arguments. |
| `tick` | evt_ExecuteScript(slot) | evt_ExecuteScripts or another driver steps the script once. |
| `command-blocks` | command stores itself at +0xc60 | A script command such as Sleep or PlayCharacterAni asks to be called again later instead of finishing. |
| `text-end` | end token read | The interpreter reaches the end of the script text. |
| `exit-request` | evt_ExitScript(slot) | The script, a script error, the last closing brace of main or game code asks the script to end. |
| `close-all` | evt_FreeAllScripts() | The engine frees every slot that holds a script. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_exit_def` | input | bool | 0 |  | The script text defines a function named exit, the clean-up handler. |
| `start_ok` | input | bool | 1 |  | The script parsed and its main function was found with a matching parameter count. |
| `still_blocked` | input | bool | 0 |  | The blocking command set +0xc60 again when it was called again, so the action it waits for is not finished. |
| `flags` | output | int | 0 | 0 = none, 1 = running, 3 = running, exit requested | Script flags at +0x124: bit 1 running, bit 2 exit requested. |
| `exit_started` | internal | bool | 0 |  | The exit function was already entered once for this script. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `evt_Open` | native disassembly | EXACT | GOLDTL `0x00429920` | [`script.c`](../../../../src/Develop/Units/script/script.c) |
| `evt_RunScript` | C source | EXACT | GOLDTL `0x00428230` | [`script.c`](../../../../src/Develop/Units/script/script.c) |
| `evt_ExitScript` | C source | EXACT | GOLDTL `0x00428720` | [`script.c`](../../../../src/Develop/Units/script/script.c) |
| `evt_ExecuteScript` | C source | EXACT | GOLDTL `0x00429670` | [`script.c`](../../../../src/Develop/Units/script/script.c) |
| `evt_ParseLine` | C source | EXACT | GOLDTL `0x004291c0` | [`script.c`](../../../../src/Develop/Units/script/script.c) |
| `evt_ReenterCommand` | C source | EXACT | GOLDTL `0x00429490` | [`script.c`](../../../../src/Develop/Units/script/script.c) |
| `evt_FreeAllScripts` | C source | EXACT | GOLDTL `0x004298e0` | [`script.c`](../../../../src/Develop/Units/script/script.c) |
| `evt_ExecuteScripts` | C source | EXACT | GOLDTL `0x004297c0` | [`script.c`](../../../../src/Develop/Units/script/script.c) |
| `StopScript` | C source | EXACT | GOLD `0x0040b6f0` | [`command_sc.c`](../../../../src/Develop/Units/script/command_sc.c) |
| `ecmd_Sleep` | C source | EXACT | GOLDTL `0x0040c630` | [`command_sc.c`](../../../../src/Develop/Units/script/command_sc.c) |

## Sub-machines

- [Script start line](script-run-line.md): evt_ParseCommandline starts a loaded script from a text line of arguments. The line is split on spaces into at most the tokens it finds; tokens whose first character is a digit become integers through atoi, all others (also a leading minus sign) stay text. With no argument the script starts through evt_RunScript, with one to seven through evt_RunScriptWithCommandline, which checks the count against the parameters of main.
- [Script statement interpreter](script-statement-dispatch.md): evt_ParseLine is the interpreter loop. It reads tokens from the script text and acts on the token kind until a statement ends with a semicolon, a block closes, the text ends or the script stops running. One call normally executes one statement.
- [Script step mode](script-step-mode.md): Each script has a step mode at +0xc84 that sets its pace. Normal (0) runs one statement per engine step. Single step (1) also makes action commands wait until the action has finished. Multi step (2) runs statements back to back inside one engine step. Scripts switch mode with the directives #singlestep, #normalstep and #multistep.

## Notes

- The engine stores the 0x400-byte console allocation in evt_Console at GOLDTL 0x0042995f, then frees and clears the pointer in evt_Close at 0x00429886 to 0x00429898. The console buffer is shared by the engine.
- Native check of evt_Open (GOLDTL 0x00429920): it allocates 0x64c00 bytes of slots and writes -1 at offset 0x100 of each 0xc98 byte slot (0x00429991 to 0x004299ac). The rest of the function has no branches; it copies the keyword and delimiter spellings into fixed tables.
- evt_ExecuteScript only steps a script when its context id at +0x104 is -1 or equals evt_ActiveContextId, or +0xc8c is set, or the exit flag is set, or the text pointer is 0. Even then it returns without a step when the linked scene record at +0xc94 exists and neither its +0x30 nor its +0x2c equals the script context id (evt_ExecuteScript:16-24); this also holds for a script in the exiting state.
- StopScript is the script command that raises exit_request for a script handle. It exists as a separate function in GOLD (0x0040b6f0).
- Load and free are single steps, read from the C bodies (all RELOC in GOLDTL): evt_OpenScript (0x00426fd0) prefixes the filename with evt_Path and calls evt_LoadScript (0x00426d50), which strips the prefix from the stored name. The 256-byte buffer starts as x:\engine\gfx\scripts\. Client startup can set it to scripts/. evt_LoadScript finds a slot by an empty name, not by id -1; when all 128 are used it formats a message but does not report it. evt_PreparseScript (0x00427f00) builds the variable and function tables and returns 0 on a failed top level variable declaration, a closing brace without an opening one, or an unequal brace count, freeing both tables; evt_RunScript then frees the slot. evt_FreeScript (0x00429d30) frees variable data, up to 8 child scripts at +0xc3c, the tables, the text, the buffers at +0xc30 and +0xc34, clears all 0xc98 bytes and sets the id at +0x100 back to -1.
