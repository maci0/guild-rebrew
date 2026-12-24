# Error report dispatch

Generated from [`data/runtime/runtime-err-report-dispatch.json`](../../data/runtime/runtime-err-report-dispatch.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) / [Log and error handler lifecycle](runtime-err-handler-lifecycle.md)

Routes a report call to its outputs. Each of the five entry points first checks that the handler is started, then tests bits of the output flag word to decide whether to format the text, hand it to the log sinks and show a message box. Only the fatal report can end the process.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-err-report-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 2 | 17 | `err_LogOutputFlags` |

Reviewed: a second reader compared every transition with the code.

![Error report dispatch](../../svg/runtime/runtime-err-report-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Waiting for a report" as s0
    state "Process exit" as s1
    [*] --> s0
    s0 --> s0: report-fatal [!started]
    s0 --> s0: report-fatal [flags == 0]
    s0 --> s1: report-fatal [(flags & 2) && abort_yes]
    s0 --> s0: report-fatal [flags & 2]
    s0 --> s0: report-fatal
    s0 --> s0: report-error [!started]
    s0 --> s0: report-error [flags == 0]
    s0 --> s0: report-error
    s0 --> s0: report-message [!started]
    s0 --> s0: report-message [flags == 0]
    s0 --> s0: report-message
    s0 --> s0: log-internal [!started]
    s0 --> s0: log-internal [flags & 1]
    s0 --> s0: log-internal
    s0 --> s0: log-message [!started]
    s0 --> s0: log-message [flags & 1]
    s0 --> s0: log-message
    s1 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for a report |  | initial | The handler is ready and game code may call any report function. Each report runs to completion and comes back here. | [Log output sink selection](runtime-err-log-output-sinks.md) |
| Process exit |  | final | A fatal error has ended the game. err_PanicCallback() then exit(0xf). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for a report | report-fatal | `!started` | Waiting for a report | The error handler was never started, so the game can only show the warning box "ERROR-Handler has not been started..." and drop the report. | `box = 0`<br>`logged = 0`<br>`formatted = 0`<br>`box = 1` |  | `ReportFatalError:6` |
| 1 | Waiting for a report | report-fatal | `flags == 0` | Waiting for a report | All output channels are switched off, so the report is dropped without a trace. | `box = 0`<br>`logged = 0`<br>`formatted = 0` |  | `ReportFatalError:11` |
| 2 | Waiting for a report | report-fatal | `(flags & 2) && abort_yes` | Process exit | Text "FATAL ERROR (%s:%lu):\n%s\n" at level 1, then the Yes/No box with style 0x124. Yes runs the panic callback and exits with code 0xf. | `formatted = (flags & 0xf) != 0`<br>`logged = (flags & 0xd) != 0`<br>`box = 2`<br>`exited = 1` | `DispatchLogOutput` `MessageBoxA` `err_PanicCallback` `exit` | `ReportFatalError:29` |
| 3 | Waiting for a report | report-fatal | `flags & 2` | Waiting for a report | Any answer other than Yes returns to the caller. | `formatted = (flags & 0xf) != 0`<br>`logged = (flags & 0xd) != 0`<br>`box = 2` | `DispatchLogOutput` `MessageBoxA` | `ReportFatalError:26` |
| 4 | Waiting for a report | report-fatal |  | Waiting for a report | Fatal error with message boxes switched off: the text goes to the enabled log channels and the game keeps running, because only the box can end the process. | `formatted = (flags & 0xf) != 0`<br>`logged = (flags & 0xd) != 0`<br>`box = 0` | `DispatchLogOutput` | `ReportFatalError:22` |
| 5 | Waiting for a report | report-error | `!started` | Waiting for a report | The error handler was never started, so the game can only show the warning box "ERROR-Handler has not been started..." and drop the report. | `box = 0`<br>`logged = 0`<br>`formatted = 0`<br>`box = 1` |  | `ReportError:3` |
| 6 | Waiting for a report | report-error | `flags == 0` | Waiting for a report | All output channels are switched off, so the report is dropped without a trace. | `box = 0`<br>`logged = 0`<br>`formatted = 0` |  | `ReportError:7` |
| 7 | Waiting for a report | report-error |  | Waiting for a report | Text "ERROR (%s:%lu):\n%s\n" at level 1. The box uses style 0x10030. | `formatted = (flags & 0xf) != 0`<br>`logged = (flags & 0xd) != 0`<br>`box = (flags & 2) ? 3 : 0` | `DispatchLogOutput` `MessageBoxA` | `ReportError:10` |
| 8 | Waiting for a report | report-message | `!started` | Waiting for a report | The error handler was never started, so the game can only show the warning box "ERROR-Handler has not been started..." and drop the report. | `box = 0`<br>`logged = 0`<br>`formatted = 0`<br>`box = 1` |  | `ReportMessage:3` |
| 9 | Waiting for a report | report-message | `flags == 0` | Waiting for a report | All output channels are switched off, so the report is dropped without a trace. | `box = 0`<br>`logged = 0`<br>`formatted = 0` |  | `ReportMessage:7` |
| 10 | Waiting for a report | report-message |  | Waiting for a report | Text "MESSAGE: %s\n" at level 1. The box shows the raw message with style 0x1030. | `formatted = (flags & 0xd) != 0`<br>`logged = (flags & 0xd) != 0`<br>`box = (flags & 2) ? 4 : 0` | `DispatchLogOutput` `MessageBoxA` | `ReportMessage:10` |
| 11 | Waiting for a report | log-internal | `!started` | Waiting for a report | The error handler was never started, so the game can only show the warning box "ERROR-Handler has not been started..." and drop the report. | `box = 0`<br>`logged = 0`<br>`formatted = 0`<br>`box = 1` |  | `LogMessageInternal:5` |
| 12 | Waiting for a report | log-internal | `flags & 1` | Waiting for a report | Formats "Time:%8lu\tModule '%s':\tLine:%lu:\t%s" when flag 0x20 is set, otherwise "tModule '%s':\tLine:%lu:\t%s", and dispatches it at the caller's severity. | `box = 0`<br>`formatted = 1`<br>`logged = 1` | `timeGetTime` `DispatchLogOutput` | `LogMessageInternal:10` |
| 13 | Waiting for a report | log-internal |  | Waiting for a report | Log files are switched off, so the log line is discarded. | `box = 0`<br>`logged = 0`<br>`formatted = 0` |  | `LogMessageInternal:10` |
| 14 | Waiting for a report | log-message | `!started` | Waiting for a report | The error handler was never started, so the game can only show the warning box "ERROR-Handler has not been started..." and drop the report. | `box = 0`<br>`logged = 0`<br>`formatted = 0`<br>`box = 1` |  | `LogClientMessage:3` |
| 15 | Waiting for a report | log-message | `flags & 1` | Waiting for a report | The text is passed through unformatted at level 1. | `box = 0`<br>`formatted = 0`<br>`logged = 1` | `DispatchLogOutput` | `LogClientMessage:7` |
| 16 | Waiting for a report | log-message |  | Waiting for a report | Log files are switched off, so the message is discarded. | `box = 0`<br>`logged = 0`<br>`formatted = 0` |  | `LogClientMessage:7` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `report-fatal` | ReportFatalError(module, line, msg) | Game code hit a condition it cannot continue from and names the source module and line. |
| `report-error` | ReportError(module, line, msg) | Reports a recoverable error with source module and line. No function in src/Develop calls it, and it is absent from the GOLD program (comment above ReportError). |
| `report-message` | ReportMessage(msg) | Server name: ReportMessage. |
| `log-internal` | LogMessageInternal(module, line, msg, severity) | Game code writes a line to one of the topic logs (AI, simulation, script, cutscene, sound and so on) selected by severity. |
| `log-message` | LogClientMessage(msg) | Server name: LogMessage. No client function in src/Develop calls LogClientMessage (comment above LogClientMessage). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `started` | input | bool | 1 |  | err_PanicCallback != 0. |
| `flags` | input | int | 16 | 1 = log files, 2 = message boxes, 4 = OutputDebugString, 8 = console, 16 = crash dump lists all frames, 32 = timestamp in log lines | err_LogOutputFlags. Client start value is 0x10. |
| `abort_yes` | input | bool | 0 |  | The user answers Yes (6) in the "Fatal Error! Abort Program?" box. |
| `formatted` | output | bool | 0 |  | The message buffer was filled with sprintf. |
| `logged` | output | bool | 0 |  | DispatchLogOutput was called. |
| `box` | output | int | 0 | 0 = none, 1 = "ERROR-Handler has not been started...", 2 = "Fatal Error! Abort Program?" (Yes/No), 3 = "Error!", 4 = "Message:" | Message box shown by the call. |
| `exited` | output | bool | 0 |  | The panic callback ran and exit(0xf) was called. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ReportFatalError` | C source | RELOC | GOLDTL `0x0041d8b0` | [`Error.c`](../../../../src/Develop/Units/Error/Error.c) |
| `ReportError` | C source | RELOC | GOLDTL `0x0041d950` | [`Error.c`](../../../../src/Develop/Units/Error/Error.c) |
| `ReportMessage` | C source | RELOC | GOLDTL `0x0041d9e0` | [`Error.c`](../../../../src/Develop/Units/Error/Error.c) |
| `LogMessageInternal` | C source | RELOC | GOLDTL `0x0041da60` | [`Error.c`](../../../../src/Develop/Units/Error/Error.c) |
| `LogClientMessage` | C source | RELOC | GOLDTL `0x0041daf0` | [`Error.c`](../../../../src/Develop/Units/Error/Error.c) |

## Notes

- The not-started box uses style 0x30 in ReportFatalError and 0x10030 in the other four functions.
- LogMessageInternal and LogClientMessage do not test flags == 0 separately and never show a report box.
- The format string without timestamp starts with a literal 't' ("tModule"), as stored in the binary (LogMessageInternal:15).
- SERVER builds call ReportFatalError from the allocator and the pool code. The client build compiles those calls out (m_alloc:17, m_alloc:85, m_alloc:185, m_FreeTracked:42 inside the server-only m_FreeTracked body, m_pool_free:9), so no client function in src/Develop calls ReportFatalError.
- Only GOLDTL has rows for ReportError and LogClientMessage; ReportFatalError has rows in GOLDTL and SERVER. GOLD and GOLDDE compile no LogClientMessage.
