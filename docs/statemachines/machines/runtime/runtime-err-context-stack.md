# Error context stack

Generated from [`data/runtime/runtime-err-context-stack.json`](../../data/runtime/runtime-err-context-stack.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md)

A fixed array of 0x84 byte frames that records what the game is doing (message, module, line). Code pushes a frame before a risky step and pops it after. Overflow, underflow and freeing a non-empty stack hit a breakpoint instruction.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-err-context-stack)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 16 | `err_TraceStackTop` |

Reviewed: a second reader compared every transition with the code.

![Error context stack](../../svg/runtime/runtime-err-context-stack.svg)

```mermaid
stateDiagram-v2
    state "No buffer" as s0
    state "Buffer allocated" as s1
    [*] --> s0
    s0 --> s0: alloc [count == 0]
    s0 --> s0: alloc [!alloc_ok]
    s0 --> s1: alloc
    s1 --> s1: alloc [count == 0]
    s1 --> s1: alloc
    s0 --> s0: push
    s1 --> s1: push [depth ≥ capacity]
    s1 --> s1: push
    s0 --> s0: pop
    s1 --> s1: pop [depth ＞ 0]
    s1 --> s1: pop
    s0 --> s0: dump
    s1 --> s1: dump
    s0 --> s0: free
    s1 --> s0: free [depth == 0]
    s1 --> s1: free
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No buffer | `err_TraceStackBase == 0` | initial | No context stack exists (before client start and after exit). Pushing or popping here stops in the debugger. |  |
| Buffer allocated | `err_TraceStackBase != 0` | normal | Game code can push a note about what it is about to do and pop it when done. The depth shows how many notes are open. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No buffer | alloc | `count == 0` | No buffer | A request for zero frames is refused. | `ret = -1`<br>`trap = 0` |  | `tr_AllocTraceBuffer.c:24` |
| 1 | No buffer | alloc | `!alloc_ok` | No buffer | The allocator has no memory for the frames, so the game runs without a context stack. | `ret = -3`<br>`trap = 0` |  | `tr_AllocTraceBuffer.c:31` |
| 2 | No buffer | alloc |  | Buffer allocated | Every frame is filled from a template that carries a guard string at offset 0 and at offset 0x74. | `capacity = count`<br>`depth = 0`<br>`ret = 0`<br>`trap = 0` | `m_alloc` | `tr_AllocTraceBuffer.c:34` |
| 3 | Buffer allocated | alloc | `count == 0` | Buffer allocated | A request for zero frames is refused, also when a stack already exists. | `ret = -1`<br>`trap = 0` |  | `tr_AllocTraceBuffer.c:24` |
| 4 | Buffer allocated | alloc |  | Buffer allocated | A second allocation is refused. The existing stack stays in use. | `ret = -2`<br>`trap = 0` |  | `tr_AllocTraceBuffer.c:27` |
| 5 | No buffer | push |  | No buffer | Top and end are both 0, so the full check fires. | `trap = 1` |  | `ErrorContext.c:9` |
| 6 | Buffer allocated | push | `depth >= capacity` | Buffer allocated | More than the reserved number of notes are open at once. This is a programming error and stops in the debugger. | `trap = 1` |  | `ErrorContext.c:9` |
| 7 | Buffer allocated | push |  | Buffer allocated | The game notes what it is about to do. Stores line at +0x70, up to 0x2f bytes of msg at +0xe and of module at +0x3e. | `depth++`<br>`trap = 0` |  | `ErrorContext.c:30` |
| 8 | No buffer | pop |  | No buffer | A pop without any stack is a programming error and stops in the debugger. | `trap = 1` |  | `ErrorContext.c:99` |
| 9 | Buffer allocated | pop | `depth > 0` | Buffer allocated | The noted step went well, so its note is erased. Clears the two text fields and the line of the popped frame. | `depth--`<br>`trap = 0` |  | `ErrorContext.c:82` |
| 10 | Buffer allocated | pop |  | Buffer allocated | A pop without a matching push is a programming error and stops in the debugger. | `trap = 1` |  | `ErrorContext.c:99` |
| 11 | No buffer | dump |  | No buffer | With no stack there is nothing to write to the tracker log. | `dumped = 0`<br>`trap = 0` |  | `ErrorContext.c:112` |
| 12 | Buffer allocated | dump |  | Buffer allocated | Walks from the top frame down to the base and logs each one at severity 0x400 (___tracker.log). | `dumped = depth`<br>`trap = 0` | `LogMessageInternal` | `ErrorContext.c:114` |
| 13 | No buffer | free |  | No buffer | Freeing a stack that was never allocated is a programming error and stops in the debugger. | `trap = 1` |  | `tr_AllocTraceBuffer.c:92` |
| 14 | Buffer allocated | free | `depth == 0` | No buffer | At client exit all notes are closed, so the stack memory is returned to the allocator. | `capacity = 0`<br>`trap = 0` | `m_FreeTracked` | `tr_AllocTraceBuffer.c:128` |
| 15 | Buffer allocated | free |  | Buffer allocated | Frames are still pushed (base < top). Nothing is freed. | `trap = 1` |  | `tr_AllocTraceBuffer.c:92` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `alloc` | tr_AllocTraceBuffer(count) | Client start reserves the stack once. |
| `push` | PushErrorContext(msg, module, line) | Game code notes what it is about to do, with the source module and line. |
| `pop` | PopErrorContext() | Game code finished the step it had noted. |
| `dump` | DumpErrorContext() | A developer aid: writes all open notes to the tracker log to show what the game was doing. |
| `free` | tr_FreeStartupBuffer() | Client exit releases the stack. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | input | int | 128 | 0.. | Frame count requested from tr_AllocTraceBuffer. The client passes 0x80. |
| `alloc_ok` | input | bool | 1 |  | m_alloc returns a buffer. |
| `capacity` | internal | int | 0 |  | (err_TraceStackEnd - err_TraceStackBase) / 0x84. |
| `depth` | internal | int | 0 |  | (err_TraceStackTop - err_TraceStackBase) / 0x84. |
| `ret` | output | int | 0 | 0 = ok, -1 = count is 0, -2 = already allocated, -3 = out of memory | Return value of tr_AllocTraceBuffer. |
| `trap` | output | bool | 0 |  | The call executed int 3. |
| `dumped` | output | int | 0 |  | Frames written by DumpErrorContext. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `tr_AllocTraceBuffer` | C source | RELOC | GOLDTL `0x0042dfb0` | [`tr_AllocTraceBuffer.c`](../../../../src/Develop/Units/Error/tr_AllocTraceBuffer.c) |
| `tr_FreeStartupBuffer` | C source | RELOC | GOLDTL `0x0042e0e0` | [`tr_AllocTraceBuffer.c`](../../../../src/Develop/Units/Error/tr_AllocTraceBuffer.c) |
| `PushErrorContext` | C source | RELOC | GOLDTL `0x0042e120` | [`ErrorContext.c`](../../../../src/Develop/Units/Error/ErrorContext.c) |
| `PopErrorContext` | C source | RELOC | GOLDTL `0x0042e180` | [`ErrorContext.c`](../../../../src/Develop/Units/Error/ErrorContext.c) |
| `DumpErrorContext` | C source | RELOC | GOLDTL `0x0042e220` | [`ErrorContext.c`](../../../../src/Develop/Units/Error/ErrorContext.c) |

## Notes

- Only GOLDTL has rows for PushErrorContext, PopErrorContext and DumpErrorContext. The servers compile no stack (error.h:26).
- tr_AllocTraceBuffer.c is filed under Units/m_alloc by address. It belongs to the error context code.
