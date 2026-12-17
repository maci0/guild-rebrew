# Event script slot lifecycle

Generated from [`data/events/script-slot-lifecycle.json`](../../data/events/script-slot-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md)

The event script engine runs the .esc scripts that drive cutscenes, shop greetings and scripted building scenes. It owns 128 script slots of 0xc98 bytes. A slot is free (id -1), loaded, running (flag bit 1 at +0x124), parked on a blocking command (+0xc60 set) or running its exit function (flag bits 1 and 2). ProcessActiveContexts steps every running slot once per call through evt_RunGfxScript.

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
| Free slot | `-1` | initial | The slot holds no script. Its id field at +0x100 is -1 after engine start; evt_AllocScriptEngineBuffers writes that value into all 128 slots. |  |
| Loaded, not running | `0` | normal | The script text is in the slot but no statement runs. A script also returns here when its text ends without an exit request. | [Script start line](script-run-line.md) |
| Running | `1` | normal | The interpreter executes statements of the script each time the slot is stepped. | [Script statement interpreter](script-statement-dispatch.md) |
| Parked on a command | `1` | normal | A command is in progress, for example a walk, an animation or a Sleep. Each step calls that command again with its saved arguments and no new statement runs. |  |
| Running the exit function | `3` | normal | The script was asked to end and its own exit function runs first, so it can put actors and camera back. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Free slot | load |  | Loaded, not running | A script file is read into the first of the 128 slots whose name is empty. evt_LoadScript copies up to 0xfa00 bytes of the file, normalizes the source, allocates the debug offsets and a 0x400 byte stack, records the current scene context and context id, and gives the slot the next script id. If the file cannot be opened or no slot is free it returns 0 and the slot stays free. |  | `evt_LoadGfxScript` | `evt_StartGfxScript.c:12` |
| 1 | Loaded, not running | start | `start_ok` | Running | The script starts at main. The step mode is reset to normal and the start is written to the script log as Run script. | `flags = 1`<br>`exit_started = 0` | `evt_ParseScript` `evt_FindDefinition` `evt_EnterFunction` | `evt_RunScript.c:46` |
| 2 | Loaded, not running | start | `!start_ok` | Loaded, not running | The script has no main function or does not parse, so it never starts. A parse failure in evt_RunScript also frees the slot; that branch is not drawn. |  | `evt_LogScriptError` | `evt_RunScript.c:42` |
| 3 | Running | tick |  | Running | One step of a running script. In multi step mode the statement loop repeats inside this one step. |  | `evt_ExecuteStatements` | `evt_RunGfxScript.c:45` |
| 4 | Running | command-blocks |  | Parked on a command | A command wants to wait. It stores its own address in the wait field, which stops statement execution until it reports done. |  |  | `ecmd_Sleep.c:32` |
| 5 | Parked on a command | tick | `still_blocked` | Parked on a command | The parked command is called again and is still busy, so the script keeps waiting. |  | `evt_InvokeExternalCommand` | `evt_InvokeExternalCommand.c:72` |
| 6 | Parked on a command | tick | `!still_blocked` | Running | The parked command reports done. Its saved arguments are released and the script continues with the next statement in the same step. |  | `evt_InvokeExternalCommand` `evt_ExecuteStatements` | `evt_InvokeExternalCommand.c:61` |
| 7 | Running | text-end |  | Loaded, not running | The interpreter ran off the end of the script text. The running bit is cleared; nothing frees the slot here. | `flags = 0` |  | `evt_ExecuteStatements.c:144` |
| 8 | Running | exit-request | `has_exit_def && !exit_started` | Running the exit function | The script should end and it has an exit function. That function is entered at once in multi step mode so the clean-up runs without delay. | `flags = 3`<br>`exit_started = 1` | `evt_FindDefinition` `evt_EnterFunction` `evt_RunGfxScript` | `evt_RequestScriptExit.c:23` |
| 9 | Parked on a command | exit-request | `has_exit_def && !exit_started` | Running the exit function | An exit request cancels the parked command and then runs the exit function. | `flags = 3`<br>`exit_started = 1` | `evt_FindDefinition` `evt_EnterFunction` `evt_RunGfxScript` | `evt_RequestScriptExit.c:19` |
| 10 | Loaded, not running | exit-request | `has_exit_def && !exit_started` | Running the exit function | A script that is loaded but stopped still gets its exit function run before it is removed. | `flags = 3`<br>`exit_started = 1` | `evt_FindDefinition` `evt_EnterFunction` `evt_RunGfxScript` | `evt_RequestScriptExit.c:24` |
| 11 | Running | exit-request | `!has_exit_def \|\| exit_started` | Free slot | The script ends without clean-up code. The log gets the line Script done and the slot is freed. | `flags = 0` | `evt_LogScriptError` `evt_FreeScript` | `evt_RequestScriptExit.c:37` |
| 12 | Parked on a command | exit-request | `!has_exit_def \|\| exit_started` | Free slot | The waiting script is removed without running an exit function. | `flags = 0` | `evt_LogScriptError` `evt_FreeScript` | `evt_RequestScriptExit.c:37` |
| 13 | Loaded, not running | exit-request | `!has_exit_def \|\| exit_started` | Free slot | A stopped script is removed, for example after a wrong parameter count at start. | `flags = 0` | `evt_LogScriptError` `evt_FreeScript` | `evt_RequestScriptExit.c:37` |
| 14 | Running the exit function | tick |  | Running the exit function | The exit function keeps running. A script in this state is stepped even when its scene is not the active one; the scene context is switched for the step and restored after it. |  | `d3_SelectSceneContext` `evt_ExecuteStatements` | `evt_RunGfxScript.c:36` |
| 15 | Running the exit function | exit-request |  | Free slot | The exit function reached its closing brace, which raises a second exit request. This time the slot is cleared and freed. The linked scene record at +0xc94 gets its script id reset to -1. | `flags = 0` | `evt_LogScriptError` `evt_FreeScript` | `evt_RequestScriptExit.c:32` |
| 16 | Running the exit function | command-blocks |  | Running the exit function | A command inside the exit function may also wait. The same wait field is used; the model keeps the script in the exiting state. |  | `evt_InvokeExternalCommand` | `evt_RunGfxScript.c:40` |
| 17 | any state | close-all |  | Free slot | All scripts are thrown away at once, for example when the engine shuts a scene down. Every slot with a name or an id other than -1 is freed. | `flags = 0` | `evt_FreeScript` | `evt_CloseAllScripts.c:15` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `load` | evt_LoadScript / evt_LoadGfxScript | Game code loads a script file into a free slot. |
| `start` | evt_RunScript / evt_CallScriptFunction | The loaded script is started at its main function, with or without arguments. |
| `tick` | evt_RunGfxScript(slot) | ProcessActiveContexts or another driver steps the script once. |
| `command-blocks` | command stores itself at +0xc60 | A script command such as Sleep or PlayAnimation asks to be called again later instead of finishing. |
| `text-end` | end token read | The interpreter reaches the end of the script text. |
| `exit-request` | evt_RequestScriptExit(slot) | The script, a script error, the last closing brace of main or game code asks the script to end. |
| `close-all` | evt_CloseAllScripts() | The engine frees every slot that holds a script. |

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
| `evt_AllocScriptEngineBuffers` | native disassembly | NEAR_MATCHING | GOLDTL `0x00429920` | [`evt_AllocScriptEngineBuffers.c`](../../../../src/Develop/DieGildeAddOn/game/evt_AllocScriptEngineBuffers.c) |
| `evt_RunScript` | C source | RELOC | GOLDTL `0x00428230` | [`evt_RunScript.c`](../../../../src/Develop/DieGildeAddOn/game/evt_RunScript.c) |
| `evt_RequestScriptExit` | C source | RELOC | GOLDTL `0x00428720` | [`evt_RequestScriptExit.c`](../../../../src/Develop/DieGildeAddOn/game/evt_RequestScriptExit.c) |
| `evt_RunGfxScript` | C source | RELOC | GOLDTL `0x00429670` | [`evt_RunGfxScript.c`](../../../../src/Develop/DieGildeAddOn/game/evt_RunGfxScript.c) |
| `evt_ExecuteStatements` | C source | RELOC | GOLDTL `0x004291c0` | [`evt_ExecuteStatements.c`](../../../../src/Develop/DieGildeAddOn/game/evt_ExecuteStatements.c) |
| `evt_InvokeExternalCommand` | C source | RELOC | GOLDTL `0x00429490` | [`evt_InvokeExternalCommand.c`](../../../../src/Develop/DieGildeAddOn/game/evt_InvokeExternalCommand.c) |
| `evt_CloseAllScripts` | C source | RELOC | GOLDTL `0x004298e0` | [`evt_CloseAllScripts.c`](../../../../src/Develop/DieGildeAddOn/game/evt_CloseAllScripts.c) |
| `ProcessActiveContexts` | C source | RELOC | GOLDTL `0x004297c0` | [`ProcessActiveContexts.c`](../../../../src/Develop/DieGildeAddOn/game/ProcessActiveContexts.c) |
| `ecmd_ExitScript` | C source | RELOC | GOLD `0x0040b6f0` | [`ecmd_ExitScript.c`](../../../../src/Develop/DieGildeAddOn/game/ecmd_ExitScript.c) |

## Sub-machines

- [Script start line](script-run-line.md): evt_RunScriptLine starts a loaded script from a text line of arguments. The line is split on spaces into at most the tokens it finds; tokens whose first character is a digit become integers through atoi, all others (also a leading minus sign) stay text. With no argument the script starts through evt_RunScript, with one to seven through evt_CallScriptFunction, which checks the count against the parameters of main.
- [Script statement interpreter](script-statement-dispatch.md): evt_ExecuteStatements is the interpreter loop. It reads tokens from the script text and acts on the token kind until a statement ends with a semicolon, a block closes, the text ends or the script stops running. One call normally executes one statement.
- [Script step mode](script-step-mode.md): Each script has a step mode at +0xc84 that sets its pace. Normal (0) runs one statement per engine step. Single step (1) also makes action commands wait until the action has finished. Multi step (2) runs statements back to back inside one engine step. Scripts switch mode with the directives #singlestep, #normalstep and #multistep.

## Notes

- Native check of evt_AllocScriptEngineBuffers (GOLDTL 0x00429920, SIZE_MISMATCH in C): it allocates 0x64c00 bytes of slots and writes -1 at offset 0x100 of each 0xc98 byte slot (0x00429991 to 0x004299ac). The rest of the function has no branches; it copies the keyword and delimiter spellings into fixed tables.
- evt_RunGfxScript only steps a script when its context id at +0x104 is -1 or equals evt_ActiveContextId, or +0xc8c is set, or the exit flag is set, or the text pointer is 0. Even then it returns without a step when the linked scene record at +0xc94 exists and neither its +0x30 nor its +0x2c equals the script context id (evt_RunGfxScript.c:28-35); this also holds for a script in the exiting state.
- ecmd_ExitScript is the script command that raises exit_request for a script handle. It exists as a separate function in GOLD (0x0040b6f0).
- Load and free are single steps, read from the C bodies (all RELOC in GOLDTL): evt_LoadGfxScript (0x00426fd0) prefixes x:\engine\gfx\scripts\ and calls evt_LoadScript (0x00426d50). evt_LoadScript finds a slot by an empty name, not by id -1; when all 128 are used it formats a message but does not report it. evt_ParseScript (0x00427f00) builds the variable and function tables and returns 0 on a failed top level variable declaration, a closing brace without an opening one, or an unequal brace count, freeing both tables; evt_RunScript then frees the slot. evt_FreeScript (0x00429d30) frees variable data, up to 8 child scripts at +0xc3c, the tables, the text, the buffers at +0xc30 and +0xc34, clears all 0xc98 bytes and sets the id at +0x100 back to -1.
