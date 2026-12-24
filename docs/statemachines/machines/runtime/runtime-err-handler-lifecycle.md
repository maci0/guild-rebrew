# Log and error handler lifecycle

Generated from [`data/runtime/runtime-err-handler-lifecycle.json`](../../data/runtime/runtime-err-handler-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md)

Start and stop of the Error unit. The handler counts as started while the panic callback pointer is nonzero. The output flag word given at start selects log file, message box, debugger and console output for every later report.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-err-handler-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 5 | `err_PanicCallback` |

Reviewed: a second reader compared every transition with the code.

![Log and error handler lifecycle](../../svg/runtime/runtime-err-handler-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "Not started" as s0
    state "Started" as s1
    state "Crash filter running" as s2
    [*] --> s0
    s1 --> s2: crash
    s0 --> s1: initialize
    s1 --> s1: initialize
    s1 --> s0: shutdown
    s0 --> s0: shutdown
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not started | `err_PanicCallback == 0` | initial | Every report function shows the box "ERROR-Handler has not been started..." and returns. |  |
| Started | `err_PanicCallback != 0` | normal | Reports are routed by runtime-err-report-dispatch. The unhandled exception filter is installed. | [Error report dispatch](runtime-err-report-dispatch.md) |
| Crash filter running |  | final | The game has crashed. The filter writes the crash log and the process ends. | [Unhandled exception crash dump](runtime-err-crash-dump.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Started | crash |  | Crash filter running | The crash filter installed at client start takes over instead of the plain Windows crash handling. |  | `CrashDumpClientUnhandledExceptionFilter` | `InitializeLogAndErrorHandler:14` |
| 1 | Not started | initialize |  | Started | From now on errors are logged and a crash leaves a report. Stores both callbacks, the owner window and the flags, installs CrashDumpClientUnhandledExceptionFilter, derives the log directory from the module path and sends the banner line to every log level. | `log_flags = flags_arg`<br>`dump_all_frames = (flags_arg >> 4) & 1`<br>`logs_checked = (flags_arg & 1) != 0`<br>`console = (flags_arg & 8) != 0` | `SetUnhandledExceptionFilter` `GetWindowTextA` `GetModuleFileNameA` `AllocConsole` `DispatchLogOutput` | `InitializeLogAndErrorHandler:9` |
| 2 | Started | initialize |  | Started | The function has no started check. A second call overwrites the stored values. | `log_flags = flags_arg`<br>`dump_all_frames = (flags_arg >> 4) & 1`<br>`logs_checked = (flags_arg & 1) != 0`<br>`console = (flags_arg & 8) != 0` |  | `InitializeLogAndErrorHandler:9` |
| 3 | Started | shutdown |  | Not started | The program ends and errors are no longer logged. Writes "Error-Handler closed." to all 12 log levels, frees the console if flag 8 was set, then clears the panic callback, the owner window and the flags. | `log_flags = 0`<br>`console = 0` | `DispatchLogOutput` `FreeConsole` | `ShutdownClientLogAndErrorHandler:5` |
| 4 | Not started | shutdown |  | Not started | No started check. The closing line is dispatched with whatever flags are stored. | `log_flags = 0`<br>`console = 0` |  | `ShutdownClientLogAndErrorHandler:5` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `initialize` | InitializeLogAndErrorHandler(panic, crash, hwnd, flags) | Called by main_InitRuntime at client start with the engine shutdown routine as panic callback. |
| `shutdown` | ShutdownClientLogAndErrorHandler() | Called at client exit, and by the window setup code when no Direct3D device could be created. |
| `crash` | Unhandled exception | The game hits an exception that no code handles and Windows calls the installed filter. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flags_arg` | input | int | 16 | 1 = log files, 2 = message boxes, 4 = OutputDebugString, 8 = console, 16 = crash dump lists all frames, 32 = timestamp in log lines | Fourth argument of InitializeLogAndErrorHandler. The client passes 0x10 (main_InitRuntime:9). |
| `log_flags` | internal | int | 0 |  | err_LogOutputFlags (g_log_mode_flags). |
| `dump_all_frames` | output | bool | 0 |  | g_crash_dump_all_frames = (flags >> 4) & 1. |
| `console` | output | bool | 0 |  | A console was allocated and its output handle stored. |
| `logs_checked` | output | bool | 0 |  | Each log file was opened and truncated if larger than 0x10000 bytes. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `InitializeLogAndErrorHandler` | C source | RELOC | GOLDTL `0x0041d6b0` | [`Error.c`](../../../../src/Develop/Units/Error/Error.c) |
| `ShutdownClientLogAndErrorHandler` | C source | RELOC | GOLDTL `0x0041d850` | [`Error.c`](../../../../src/Develop/Units/Error/Error.c) |

## Sub-machines

- [Error report dispatch](runtime-err-report-dispatch.md): Routes a report call to its outputs. Each of the five entry points first checks that the handler is started, then tests bits of the output flag word to decide whether to format the text, hand it to the log sinks and show a message box. Only the fatal report can end the process.
- [Log output sink selection](runtime-err-log-output-sinks.md): DispatchLogOutput sends one text line to up to three sinks chosen by flag bits: a log file picked by severity level, the debugger and the console. The file sink falls back to the default log when the level is unknown or its file cannot be opened.
- [Unhandled exception crash dump](runtime-err-crash-dump.md): Top level exception filter of the client. It loads the encrypted .dbg symbol file that sits next to the executable, appends an entry to __crashdump.log with date, exception name and a symbolized stack walk, calls the crash callback and then chains to the default filter. Each resource that fails to open skips the remaining dump steps.

## Notes

- Log file table (client, 32 bytes per name, indexed by level bit): 1 _error.log, 2 _ai.log, 4 _sim.log, 8 _dbg.log, 0x10 _script.log, 0x20 _cutscene.log, 0x40 _meister.log, 0x80 _d3.log, 0x100 _stats.log, 0x200 _msx.log, 0x400 ___tracker.log, 0x800 _meister2.log (g_log_level_table:1, g_log_format_table:1).
- SERVER and SERVERDE: three levels 1, 2, 8 with files __server.log, gilde_server.log, __dbg.log, and the functions are named InitializeLogAndErrorHandler and ShutdownLogAndErrorHandler (SERVER.InitializeLogAndErrorHandler:1, ShutdownLogAndErrorHandler:1).
- With the client value 0x10 no report produces output: bits 1, 2, 4 and 8 are clear. Only the crash dump frame option is on.
- The crash callback pointer is not cleared by the shutdown function.
