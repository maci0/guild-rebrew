# Crash dump frame line filter

Generated from [`data/runtime/runtime-err-crash-frame-filter.json`](../../data/runtime/runtime-err-crash-frame-filter.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) / [Log and error handler lifecycle](runtime-err-handler-lifecycle.md) / [Unhandled exception crash dump](runtime-err-crash-dump.md)

EmitCrashModuleLine decides for each stack walk candidate whether a symbol line is written. It keeps the start address of the function printed last (st[4]) and compares it with the call target decoded in front of the next candidate (st[3]). A candidate that does not call the previous function is printed with a marker or dropped.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-err-crash-frame-filter)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 7 | `st[4]` |

Reviewed: a second reader compared every transition with the code.

![Crash dump frame line filter](../../svg/runtime/runtime-err-crash-frame-filter.svg)

```mermaid
stateDiagram-v2
    state "No function printed yet" as s0
    state "Expecting a caller of st[4]" as s1
    [*] --> s0
    s0 --> s0: frame [!in_symbols]
    s0 --> s1: frame
    s1 --> s1: frame [!in_symbols]
    s1 --> s1: frame [calls_previous]
    s1 --> s1: frame [budget ＞ 0 && chain ≤ 1]
    s1 --> s1: frame [all_frames]
    s1 --> s1: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No function printed yet | `st[4] == 0` | initial | The crash listing is still empty. The first address with a known function name is the function that crashed. |  |
| Expecting a caller of st[4] | `st[4] != 0` | normal | At least one function was listed. Each further stack value is only believed to be a caller if it calls the function listed before it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No function printed yet | frame | `!in_symbols` | No function printed yet | The crash address belongs to no known game function (for example it lies in a Windows DLL), so nothing can be listed yet. | `emitted = 0`<br>`ret = 0` |  | `EmitCrashModuleLine:26` |
| 1 | No function printed yet | frame |  | Expecting a caller of st[4] | st[4] = start address of the matched function. Line format: function name, a space and the module record name when present, CR LF. | `emitted = 1`<br>`ret = 1` | `GetDebugRecordByIndex` `WriteFile` | `EmitCrashModuleLine:39` |
| 2 | Expecting a caller of st[4] | frame | `!in_symbols` | Expecting a caller of st[4] | The stack value points outside all known game functions and is skipped. | `emitted = 0`<br>`ret = 0` |  | `EmitCrashModuleLine:26` |
| 3 | Expecting a caller of st[4] | frame | `calls_previous` | Expecting a caller of st[4] | Confirmed link: st[4] moves to this function and st[6] is incremented. | `chain++`<br>`emitted = 1`<br>`ret = 1` | `WriteFile` | `EmitCrashModuleLine:42` |
| 4 | Expecting a caller of st[4] | frame | `budget > 0 && chain <= 1` | Expecting a caller of st[4] | Unconfirmed link accepted against the budget: st[4] moves to this function. | `budget--`<br>`emitted = 2`<br>`ret = 1` | `WriteFile` | `EmitCrashModuleLine:48` |
| 5 | Expecting a caller of st[4] | frame | `all_frames` | Expecting a caller of st[4] | Printed as uncertain. st[4] keeps its value. | `emitted = 3`<br>`ret = 1` | `WriteFile` | `EmitCrashModuleLine:46` |
| 6 | Expecting a caller of st[4] | frame |  | Expecting a caller of st[4] | The stack value looks like a return address but is not a proven caller, and the full listing option is off, so it is left out of the crash log. | `emitted = 0`<br>`ret = 0` |  | `EmitCrashModuleLine:54` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | EmitCrashModuleLine(st) | One candidate address from the stack walk. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_symbols` | input | bool | 1 |  | The address lies inside a function record of the symbol blob. |
| `calls_previous` | input | bool | 1 |  | st[4] == st[3]: the call in front of this return address targets the function printed last. |
| `all_frames` | input | bool | 1 |  | g_crash_dump_all_frames, mask 0x10 of the handler flags. Set in the client: main_InitRuntime passes flags 0x10. |
| `budget` | internal | int | 0 |  | st[5]. The exception filter starts it at 0 and nothing in this function raises it. |
| `chain` | internal | int | 0 |  | st[6]. Counts confirmed caller links. |
| `emitted` | output | int | 0 | 0 = none, 1 = plain, 2 = with "--> " prefix, 3 = with "??? " prefix | Line written for this candidate. |
| `ret` | output | int | 0 |  | 1 when a line was written. The caller then lowers its remaining line count. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `EmitCrashModuleLine` | C source | RELOC | GOLDTL `0x0041d350` | [`Error.c`](../../../../src/Develop/Units/Error/Error.c) |
| `GetDebugRecordByIndex` | C source | EXACT | GOLDTL `0x0041d4d0` | [`Error.c`](../../../../src/Develop/Units/Error/Error.c) |

## Notes

- st[5] is 0 when the exception filter builds the record (Error.c frameInfo[5] = 0) and this function only decrements it, so the "--> " branch is not reachable from the code read here.
- st[3] is written by AnalyzeInstruction: the call target for a direct E8 call, 0 for indirect calls. An indirect call therefore never confirms a link.
