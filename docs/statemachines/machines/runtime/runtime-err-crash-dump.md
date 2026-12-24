# Unhandled exception crash dump

Generated from [`data/runtime/runtime-err-crash-dump.json`](../../data/runtime/runtime-err-crash-dump.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) / [Log and error handler lifecycle](runtime-err-handler-lifecycle.md)

Top level exception filter of the client. It loads the encrypted .dbg symbol file that sits next to the executable, appends an entry to __crashdump.log with date, exception name and a symbolized stack walk, calls the crash callback and then chains to the default filter. Each resource that fails to open skips the remaining dump steps.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-err-crash-dump)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 14 | 21 |  |

Reviewed: a second reader compared every transition with the code.

![Unhandled exception crash dump](../../svg/runtime/runtime-err-crash-dump.svg)

```mermaid
stateDiagram-v2
    state "Filter installed" as s0
    state "Filter removed" as s1
    state "Open .dbg file" as s2
    state "Read blob size" as s3
    state "Allocate symbol buffer" as s4
    state "Read symbol blob" as s5
    state "Decrypt blob, open crash log" as s6
    state "Write separator, date, time and exception name" as s7
    state "Walk the stack" as s8
    state "Notify crash callback" as s9
    state "Free symbol buffer" as s10
    state "Close .dbg file" as s11
    state "Late crash callback" as s12
    state "Default filter called" as s13
    [*] --> s0
    s0 --> s1: exception
    s1 --> s2: [module_path_ok]
    s1 --> s12
    s2 --> s3: [dbg_file_ok]
    s2 --> s12
    s3 --> s4: [dbg_size_ok]
    s3 --> s11
    s4 --> s5: [dbg_alloc_ok]
    s4 --> s11
    s5 --> s6: [dbg_complete]
    s5 --> s10
    s6 --> s7: [crash_log_ok]
    s6 --> s10
    s7 --> s8
    s8 --> s9
    s9 --> s10: [has_crash_callback]
    s9 --> s10
    s10 --> s11
    s11 --> s12
    s12 --> s13: [has_crash_callback && callback_arg == 0]
    s12 --> s13
    s13 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Filter installed |  | initial | The game runs normally with the crash filter installed. Nothing happens until the game crashes. |  |
| Filter removed |  | choice | A second crash while the report is written is left to Windows. SetUnhandledExceptionFilter(0), so a fault inside the dump code is not handled again. |  |
| Open .dbg file |  | choice | The extension of the module path is replaced by "dbg". |  |
| Read blob size |  | choice | The symbol file is open. Its first four bytes give the size of the symbol data that follows. |  |
| Allocate symbol buffer |  | choice | Memory for the symbol data is requested directly from Windows, because the game heap may be damaged after a crash. |  |
| Read symbol blob |  | choice | The symbol data is read into memory. A short file means the .dbg file is damaged. |  |
| Decrypt blob, open crash log |  | choice | Every dword after the 16 byte header is XORed with a key that starts as the first dword and is rotated left by 15 bits per step. |  |
| Write separator, date, time and exception name |  | normal | The exception code is mapped to a name: SINGLE_STEP, BREAKPOINT, ACCESS_VIOLATION (with READ or WRITE and the address), IN_PAGE_ERROR, ILLEGAL_INSTRUCTION, ARRAY_BOUNDS_EXCEEDED, FLT_DENORMAL_OPERAND, INVALID_DISPOSITION, NONCONTINUABLE_EXCEPTION, FLT_DIVIDE_BY_ZERO, FLT_INEXACT_RESULT, FLT_INVALID_OPERATION, FLT_OVERFLOW, FLT_STACK_CHECK, FLT_UNDERFLOW, INT_DIVIDE_BY_ZERO, INT_OVERFLOW, PRIV_INSTRUCTION, STACK_OVERFLOW. Unknown codes print nothing. |  |
| Walk the stack |  | normal | Starts with EIP, then reads one dword after another from ESP. A value is a frame candidate when it points into committed executable memory and, except for EIP itself, is preceded by a call instruction. Up to 0x800 lines are emitted. | [Crash dump frame line filter](runtime-err-crash-frame-filter.md) |
| Notify crash callback |  | choice | The stack listing is complete. The game's crash callback gets a chance to add its own lines to the crash log. |  |
| Free symbol buffer |  | normal | The symbol data is no longer needed and its memory goes back to Windows. |  |
| Close .dbg file |  | normal | The symbol file handle is released. |  |
| Late crash callback |  | choice | If no crash log entry could be written, the crash callback is still told that the game crashed. |  |
| Default filter called |  | final | UnhandledExceptionFilter(info), then return 1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Filter installed | exception |  | Filter removed | The game crashed. Windows hands the exception to the filter, which first removes itself so a second fault inside the dump code is not caught again. | `dumped = 0`<br>`callback_arg = 0`<br>`ret = 0` | `SetUnhandledExceptionFilter` | `CrashDumpClientUnhandledExceptionFilter:29` |
| 1 | Filter removed | automatic | `module_path_ok` | Open .dbg file | The path of the running executable is known, so the matching symbol file can be located next to it. |  | `GetModuleFileNameA` | `CrashDumpClientUnhandledExceptionFilter:32` |
| 2 | Filter removed | automatic |  | Late crash callback | The executable path is unknown. No dump is possible and the filter goes straight to the final notification. |  |  | `CrashDumpClientUnhandledExceptionFilter:32` |
| 3 | Open .dbg file | automatic | `dbg_file_ok` | Read blob size | The symbol file next to the executable exists and opens for reading. |  | `CreateFileA` | `CrashDumpClientUnhandledExceptionFilter:62` |
| 4 | Open .dbg file | automatic |  | Late crash callback | There is no readable symbol file next to the executable, so no crash log entry is written. Whether retail installs ship the .dbg file is not shown by the code. |  |  | `CrashDumpClientUnhandledExceptionFilter:62` |
| 5 | Read blob size | automatic | `dbg_size_ok` | Allocate symbol buffer | The size field was read, so the filter knows how much symbol data to load. |  | `ReadFile` | `CrashDumpClientUnhandledExceptionFilter:65` |
| 6 | Read blob size | automatic |  | Close .dbg file | The symbol file is too short to hold a size. The dump is abandoned. |  |  | `CrashDumpClientUnhandledExceptionFilter:65` |
| 7 | Allocate symbol buffer | automatic | `dbg_alloc_ok` | Read symbol blob | Windows granted the memory for the symbol data. |  | `VirtualAlloc` | `CrashDumpClientUnhandledExceptionFilter:68` |
| 8 | Allocate symbol buffer | automatic |  | Close .dbg file | No memory for the symbol data. The dump is abandoned. |  |  | `CrashDumpClientUnhandledExceptionFilter:68` |
| 9 | Read symbol blob | automatic | `dbg_complete` | Decrypt blob, open crash log | The symbol data is complete and can be decrypted. |  | `ReadFile` | `CrashDumpClientUnhandledExceptionFilter:71` |
| 10 | Read symbol blob | automatic |  | Free symbol buffer | The symbol file is shorter than its size field says. The dump is abandoned. |  |  | `CrashDumpClientUnhandledExceptionFilter:71` |
| 11 | Decrypt blob, open crash log | automatic | `crash_log_ok` | Write separator, date, time and exception name | The crash log is open and positioned at its end, so earlier crash entries are kept. |  | `CreateFileA` `SetFilePointer` | `CrashDumpClientUnhandledExceptionFilter:85` |
| 12 | Decrypt blob, open crash log | automatic |  | Free symbol buffer | The crash log cannot be opened, for example in a write protected folder. The dump is abandoned. |  |  | `CrashDumpClientUnhandledExceptionFilter:85` |
| 13 | Write separator, date, time and exception name | automatic |  | Walk the stack | A new crash entry starts with a separator, the date and time and the kind of crash (for example ACCESS_VIOLATION with the faulting address). | `dumped = 1` | `GetDateFormatA` `GetTimeFormatA` `WriteFile` | `CrashDumpClientUnhandledExceptionFilter:117` |
| 14 | Walk the stack | automatic |  | Notify crash callback | Lists the chain of functions that led to the crash, by name, so developers can find the faulty code. |  | `VirtualQuery` `check_memory_protection` `ReadProcessMemory` `AnalyzeInstruction` `EmitCrashModuleLine` | `CrashDumpClientUnhandledExceptionFilter:230` |
| 15 | Notify crash callback | automatic | `has_crash_callback` | Free symbol buffer | The callback gets the open crash log handle and may append its own text. | `callback_arg = 1` | `g_crash_callback` `CloseHandle` | `CrashDumpClientUnhandledExceptionFilter:288` |
| 16 | Notify crash callback | automatic |  | Free symbol buffer | No crash callback is registered. The crash log is closed as it is. |  | `CloseHandle` | `CrashDumpClientUnhandledExceptionFilter:293` |
| 17 | Free symbol buffer | automatic |  | Close .dbg file | Releases the symbol data memory. |  | `VirtualFree` | `CrashDumpClientUnhandledExceptionFilter:297` |
| 18 | Close .dbg file | automatic |  | Late crash callback | The stack walk is over, so the symbol file is closed. |  | `CloseHandle` | `CrashDumpClientUnhandledExceptionFilter:300` |
| 19 | Late crash callback | automatic | `has_crash_callback && callback_arg == 0` | Default filter called | No dump was produced, so the callback is told with -1. | `callback_arg = 2`<br>`ret = 1` | `g_crash_callback` `UnhandledExceptionFilter` | `CrashDumpClientUnhandledExceptionFilter:304` |
| 20 | Late crash callback | automatic |  | Default filter called | The callback was already served or does not exist. Windows' default crash handling runs and the process ends. | `ret = 1` | `UnhandledExceptionFilter` | `CrashDumpClientUnhandledExceptionFilter:307` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exception` | Unhandled exception | Windows calls the filter installed by InitializeLogAndErrorHandler. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `module_path_ok` | input | bool | 1 |  | GetModuleFileNameA returns a path. |
| `dbg_file_ok` | input | bool | 1 |  | The file <exe name>.dbg opens for reading. |
| `dbg_size_ok` | input | bool | 1 |  | Four size bytes were read. |
| `dbg_alloc_ok` | input | bool | 1 |  | VirtualAlloc of the symbol buffer succeeds. |
| `dbg_complete` | input | bool | 1 |  | The whole symbol blob was read. |
| `crash_log_ok` | input | bool | 1 |  | __crashdump.log opens for writing (OPEN_ALWAYS). |
| `has_crash_callback` | input | bool | 1 |  | g_crash_callback != 0. The client registers main_NoopCrashCallback. |
| `dumped` | output | bool | 0 |  | A dump entry was written. |
| `callback_arg` | output | int | 0 | 0 = not called, 1 = with the crash log handle, 2 = with -1 | How the crash callback was called. |
| `ret` | output | int | 0 |  | Filter result. 1 is EXCEPTION_EXECUTE_HANDLER. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `CrashDumpClientUnhandledExceptionFilter` | C source | RELOC | GOLDTL `0x0041cbc0` | [`Error.c`](../../../../src/Develop/Units/Error/Error.c) |
| `check_memory_protection` | C source | RELOC | GOLDTL `0x0041d500` | [`Error.c`](../../../../src/Develop/Units/Error/Error.c) |
| `AnalyzeInstruction` | C source | EXACT | GOLDTL `0x0041d5f0` | [`Error.c`](../../../../src/Develop/Units/Error/Error.c) |

## Sub-machines

- [Crash dump frame line filter](runtime-err-crash-frame-filter.md): EmitCrashModuleLine decides for each stack walk candidate whether a symbol line is written. It keeps the start address of the function printed last (st[4]) and compares it with the call target decoded in front of the next candidate (st[3]). A candidate that does not call the previous function is printed with a marker or dropped.

## Notes

- SERVER and SERVERDE use CrashDumpUnhandledExceptionFilter with the same steps. Their failure branches also log "no dbg file", "bad dbg file", "no memory", "bad (small) dbg file" and "not open crashdump" through LogMessageInternal (CrashDumpUnhandledExceptionFilter:297 to CrashDumpUnhandledExceptionFilter:315). The client version has no such log calls.
- AnalyzeInstruction accepts these byte patterns before a return address: E8 rel32 (returns 1 and the call target), FF 14 xx, FF 15 abs32, FF with a ModRM byte below 0x40 (any reg field, so not only call /2), FF D0 to D7, FF 50 to 57 disp8 and FF 90 to 97 disp32 (returns 2). check_memory_protection accepts PAGE_EXECUTE variants, and read-only or read-write pages only when the function's own page has that protection.
- The exception name switch is a pure code to text mapping and is not modeled as states.
