# Tracked allocator lifecycle

Generated from [`data/runtime/runtime-m-alloc-heap-lifecycle.json`](../../data/runtime/runtime-m-alloc-heap-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md)

m_init allocates the table of block slots and resets the statistics and the root group. m_ShutdownAllocator reports blocks that are still allocated, frees them, frees the group list and the slot table. While the slot table pointer is 0 every m_alloc call returns 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-m-alloc-heap-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 4 | `m_TrackedSlotArray` |

Reviewed: a second reader compared every transition with the code.

![Tracked allocator lifecycle](../../svg/runtime/runtime-m-alloc-heap-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "No slot table" as s0
    state "Ready" as s1
    [*] --> s0
    s0 --> s1: init
    s1 --> s0: shutdown [live_blocks != 0 || live_bytes != 0]
    s1 --> s0: shutdown [report_groups]
    s1 --> s0: shutdown
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No slot table | `m_TrackedSlotArray == 0` | initial | The game cannot get any memory yet, or no longer. m_alloc returns 0. |  |
| Ready | `m_TrackedSlotArray != 0` | normal | Blocks are tracked per slot, see the block lifecycle. | [Tracked heap block lifecycle](runtime-m-alloc-block-lifecycle.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No slot table | init |  | Ready | The memory manager starts with empty books. Clears byte, block and peak counters, allocates and zeroes n * 16 bytes, names the root group "_main_:" and clears its counters and next pointer. | `capacity = slots`<br>`anomaly = 0`<br>`group_report = 0`<br>`leaks_freed = 0` | `malloc` | `m_init:5` |
| 1 | Ready | shutdown | `live_blocks != 0 \|\| live_bytes != 0` | No slot table | Reports used and leftover counts, then walks all slots, formats "-> Pointer not freed:%s" with the block's tag and frees each live pointer. | `anomaly = 1`<br>`group_report = report_groups`<br>`leaks_freed = live_blocks`<br>`capacity = 0` | `ReportMessage` `m_ReportGroupInfo` `free` | `m_ShutdownAllocator:9` |
| 2 | Ready | shutdown | `report_groups` | No slot table | Clean heap with reporting on: the group report runs and the slot walk finds nothing. | `anomaly = 0`<br>`group_report = 1`<br>`leaks_freed = 0`<br>`capacity = 0` | `m_ReportGroupInfo` `free` | `m_ShutdownAllocator:27` |
| 3 | Ready | shutdown |  | No slot table | Clean heap: straight to cleanup. Counters are zeroed, group nodes after the root and the slot table are freed. | `anomaly = 0`<br>`group_report = 0`<br>`leaks_freed = 0`<br>`capacity = 0` | `free` | `m_ShutdownAllocator:25` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | m_init(n) | Client start sets up tracked memory with a fixed number of block slots. |
| `shutdown` | m_ShutdownAllocator() | Client exit, or the early exit when no Direct3D device could be created. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slots` | input | int | 48000 | 0.. | Argument of m_init. The client passes 0xbb80. |
| `live_blocks` | input | int | 0 | 0.. | m_AllocatedBlockCount when shutdown runs. |
| `live_bytes` | input | int | 0 | 0.. | m_AllocatedBytes when shutdown runs. |
| `report_groups` | input | bool | 0 |  | m_ReportGroupsOnShutdown. No writer was found in the game source. |
| `capacity` | internal | int | 0 |  | m_TrackedSlotCapacity. |
| `anomaly` | output | bool | 0 |  | The "[*] Memory-Shutdown-Anomaly" message was reported. |
| `group_report` | output | bool | 0 |  | m_ReportGroupInfo(0) ran. |
| `leaks_freed` | output | int | 0 |  | Blocks released by the leak sweep. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `m_init` | C source | RELOC | GOLDTL `0x0041de50` | [`m_alloc.c`](../../../../src/Develop/Units/m_alloc/m_alloc.c) |
| `m_ShutdownAllocator` | C source | RELOC | GOLDTL `0x0041e0c0` | [`m_alloc.c`](../../../../src/Develop/Units/m_alloc/m_alloc.c) |
| `m_ReportGroupInfo` | C source | RELOC | GOLDTL `0x0041df00` | [`m_alloc.c`](../../../../src/Develop/Units/m_alloc/m_alloc.c) |

## Sub-machines

- [Tracked heap block lifecycle](runtime-m-alloc-block-lifecycle.md): Life of one heap block from m_alloc to m_FreeTracked. A block is tracked when a 16 byte slot holds its pointer, tag, size and group node. The call also maintains the global byte and block counters, their peaks and the per group statistics.

## Notes

- m_init has no guard against a second call. It would replace the slot table without freeing the old one.
- SERVER (not SERVERDE): m_alloc without m_init raises the fatal error "m_alloc() called without prior call to m_init()!" (m_alloc:18). The client returns 0 silently.
- The client build of m_ReportGroupInfo and of the leak sweep formats its texts but does not log them. The LogMessageInternal calls exist only in SERVER builds (m_ReportGroupInfo:33, m_ShutdownAllocator:37).
- The group report lists each group as "[name] w/ size (k) bytes in n block(s) (called n times)" and skips groups whose name starts with '!' unless they still hold blocks.
