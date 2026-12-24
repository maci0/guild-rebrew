# Log output sink selection

Generated from [`data/runtime/runtime-err-log-output-sinks.json`](../../data/runtime/runtime-err-log-output-sinks.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) / [Log and error handler lifecycle](runtime-err-handler-lifecycle.md)

DispatchLogOutput sends one text line to up to three sinks chosen by flag bits: a log file picked by severity level, the debugger and the console. The file sink falls back to the default log when the level is unknown or its file cannot be opened.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-err-log-output-sinks)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 4 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Log output sink selection](../../svg/runtime/runtime-err-log-output-sinks.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "File sink" as s1
    state "Debugger sink" as s2
    state "Console sink" as s3
    [*] --> s0
    s0 --> s1: dispatch
    s1 --> s2: [(flags & 1) == 0]
    s1 --> s2: [level_index ≥ 0 && file_opens]
    s1 --> s2: [default_opens]
    s1 --> s2
    s2 --> s3: [flags & 4]
    s2 --> s3
    s3 --> s0: [flags & 8]
    s3 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No text is being written. The next report or log line starts a pass over the three outputs. |  |
| File sink |  | choice | Decides whether the line goes to a log file on disk and which one. |  |
| Debugger sink |  | choice | Decides whether the line is also sent to an attached debugger. |  |
| Console sink |  | choice | Decides whether the line is also printed in the text console window. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | dispatch |  | File sink | A report function hands over one finished text line together with the enabled outputs and the topic of the line. | `file_index = -1`<br>`wrote_file = 0`<br>`wrote_debugger = 0`<br>`wrote_console = 0` |  | `DispatchLogOutput:9` |
| 1 | File sink | automatic | `(flags & 1) == 0` | Debugger sink | Log files are disabled for this line, so nothing is written to disk. |  |  | `DispatchLogOutput:11` |
| 2 | File sink | automatic | `level_index >= 0 && file_opens` | Debugger sink | Path is "<log dir>\<name>", name taken from g_log_format_table + index * 32. The line and a newline are appended. | `file_index = level_index`<br>`wrote_file = 1` | `sprintf` `fopen` `fputs` `fclose` | `DispatchLogOutput:22` |
| 3 | File sink | automatic | `default_opens` | Debugger sink | Fallback to g_log_default_name (_error.log). | `file_index = 0`<br>`wrote_file = 1` | `fopen` `fputs` `fclose` | `DispatchLogOutput:29` |
| 4 | File sink | automatic |  | Debugger sink | Neither file opens. The file sink is skipped. |  |  | `DispatchLogOutput:31` |
| 5 | Debugger sink | automatic | `flags & 4` | Console sink | Debugger output is enabled: the line appears in the debugger's output window. | `wrote_debugger = 1` | `OutputDebugStringA` | `DispatchLogOutput:42` |
| 6 | Debugger sink | automatic |  | Console sink | Debugger output is disabled for this line. |  |  | `DispatchLogOutput:42` |
| 7 | Console sink | automatic | `flags & 8` | Idle | Console output is enabled: the line is printed in the console that was opened at handler start. | `wrote_console = 1` | `WriteConsoleA` | `DispatchLogOutput:47` |
| 8 | Console sink | automatic |  | Idle | Console output is disabled. The line is done. |  |  | `DispatchLogOutput:47` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `dispatch` | DispatchLogOutput(text, mask, severity) | One formatted line from a report or log function, with the output mask and the severity level that selects the log file. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flags` | input | int | 1 | 1 = log file, 4 = OutputDebugString, 8 = console | Low byte of the output mask argument. |
| `level_index` | input | int | 0 | 0 = 1 _error.log, 1 = 2 _ai.log, 2 = 4 _sim.log, 3 = 8 _dbg.log, 4 = 0x10 _script.log, 5 = 0x20 _cutscene.log, 6 = 0x40 _meister.log, 7 = 0x80 _d3.log, 8 = 0x100 _stats.log, 9 = 0x200 _msx.log, 10 = 0x400 ___tracker.log, 11 = 0x800 _meister2.log, -1 = not in table | Index of the severity in g_log_level_table, -1 when it is not one of the 12 level bits. |
| `file_opens` | input | bool | 1 |  | fopen(level file, "at") succeeds. |
| `default_opens` | input | bool | 1 |  | fopen(_error.log, "at") succeeds. |
| `file_index` | output | int | -1 |  | Log file written: table index, or -1 for none. |
| `wrote_file` | output | bool | 0 |  | The line was appended to a log file on disk. |
| `wrote_debugger` | output | bool | 0 |  | The line was sent to the debugger with OutputDebugString. |
| `wrote_console` | output | bool | 0 |  | The line was printed in the console window. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `DispatchLogOutput` | C source | RELOC | GOLDTL `0x0041caa0` | [`Error.c`](../../../../src/Develop/Units/Error/Error.c) |

## Notes

- SERVER and SERVERDE: the level table has three entries (1 __server.log, 2 gilde_server.log, 8 __dbg.log) and the default file is __server.log (SERVER.DispatchLogOutput:1).
- Flag bit 2 (message box) is handled by the callers, not here.
