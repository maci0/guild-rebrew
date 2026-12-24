# Tracked heap block lifecycle

Generated from [`data/runtime/runtime-m-alloc-block-lifecycle.json`](../../data/runtime/runtime-m-alloc-block-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Engine runtime bring-up and teardown](runtime-engine-lifecycle.md) / [Tracked allocator lifecycle](runtime-m-alloc-heap-lifecycle.md)

Life of one heap block from m_alloc to m_FreeTracked. A block is tracked when a 16 byte slot holds its pointer, tag, size and group node. The call also maintains the global byte and block counters, their peaks and the per group statistics.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-m-alloc-block-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 3 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Tracked heap block lifecycle](../../svg/runtime/runtime-m-alloc-block-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "Not allocated" as s0
    state "Tracked" as s1
    state "Allocated without slot" as s2
    [*] --> s0
    s0 --> s0: alloc [!heap_ready]
    s0 --> s0: alloc [size == 0]
    s0 --> s0: alloc [!malloc_ok]
    s0 --> s1: alloc [slot_free]
    s0 --> s2: alloc
    s1 --> s0: free
    s2 --> s2: free
    s0 --> s0: free
    s1 --> s1: is-tracked
    s2 --> s2: is-tracked
    s0 --> s0: is-tracked
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not allocated |  | initial | No slot holds the pointer. |  |
| Tracked | `slot.ptr == ptr` | normal | Memory is zero filled. Slot layout: +0 group node, +4 tag, +8 pointer, +0xc size. A block can in turn hold a pool of small fixed size records. | [Fixed size pool lifecycle](runtime-m-pool-block-lifecycle.md) |
| Allocated without slot |  | normal | All slots were in use. The memory is valid but the allocator cannot free it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not allocated | alloc | `!heap_ready` | Not allocated | The allocator is not set up (before client start or after exit), so the request yields no memory. | `ret = 0` |  | `m_alloc:16` |
| 1 | Not allocated | alloc | `size == 0` | Not allocated | A request for zero bytes yields no memory and is not counted. | `ret = 0` |  | `m_alloc:26` |
| 2 | Not allocated | alloc | `!malloc_ok` | Not allocated | Formats "Out of Memory Error: Malloc - Failed %s for %u bytes". The balance and the group's call counter were already raised. | `balance++`<br>`groups += new_group`<br>`ret = 0` | `malloc` `sprintf` | `m_alloc:83` |
| 3 | Not allocated | alloc | `slot_free` | Tracked | Finds or creates the group node named by the tag prefix up to and including the first ':', zero fills the block, takes the first slot with a null pointer and updates global and group totals and peaks. | `balance++`<br>`groups += new_group`<br>`block_size = size`<br>`blocks++`<br>`bytes += size`<br>`peak_blocks = max(peak_blocks, blocks)`<br>`peak_bytes = max(peak_bytes, bytes)`<br>`ret = 1` | `strchr` `malloc` | `m_alloc:158` |
| 4 | Not allocated | alloc |  | Allocated without slot | No free slot. The pointer is returned without being recorded. | `balance++`<br>`groups += new_group`<br>`ret = 1` | `malloc` | `m_alloc:184` |
| 5 | Tracked | free |  | Not allocated | The game no longer needs this memory and gives it back. Clears the slot pointer, frees the memory and lowers the global and the group counts and byte totals. | `balance--`<br>`blocks--`<br>`bytes -= block_size`<br>`block_size = 0` | `free` | `m_FreeTracked:65` |
| 6 | Allocated without slot | free |  | Allocated without slot | The pointer is not found in the slot table. The function returns without freeing. | `balance--` |  | `m_FreeTracked:62` |
| 7 | Not allocated | free |  | Not allocated | Double free or foreign pointer: only the balance changes. A null pointer returns before that (m_FreeTracked:50). | `balance--` |  | `m_FreeTracked:62` |
| 8 | Tracked | is-tracked |  | Tracked | The pointer is known to the allocator, so callers may treat it as a valid game object handle. | `tracked = 1` |  | `m_is_tracked:18` |
| 9 | Allocated without slot | is-tracked |  | Allocated without slot | The pointer has no slot, so the allocator does not recognise it even though the memory is valid. | `tracked = 0` |  | `m_is_tracked:18` |
| 10 | Not allocated | is-tracked |  | Not allocated | The pointer was freed or never came from the allocator and is reported as unknown. | `tracked = 0` |  | `m_is_tracked:18` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `alloc` | m_alloc(size, tag) | Game code asks for zero filled memory and tags the request with a "group:purpose" text used in leak reports. |
| `free` | m_FreeTracked(ptr) | Game code returns a block it no longer needs. |
| `is-tracked` | m_is_tracked(ptr) | Game code checks whether a pointer is a live block, used as a handle check by script commands. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `heap_ready` | input | bool | 1 |  | m_TrackedSlotArray != 0. |
| `size` | input | int | 64 | 0.. | Requested size in bytes. |
| `malloc_ok` | input | bool | 1 |  | The CRT malloc returns memory. |
| `new_group` | input | bool | 0 |  | The tag has a ':' and no group node carries its prefix yet. |
| `slot_free` | input | bool | 1 |  | m_AllocatedBlockCount < m_TrackedSlotCapacity. |
| `balance` | internal | int | 0 |  | m_AllocationBalance: m_alloc calls minus m_FreeTracked calls. |
| `blocks` | internal | int | 0 |  | m_AllocatedBlockCount. |
| `bytes` | internal | int | 0 |  | m_AllocatedBytes. |
| `peak_blocks` | internal | int | 0 |  | m_PeakBlockCount. |
| `peak_bytes` | internal | int | 0 |  | m_PeakBytes. |
| `groups` | internal | int | 1 |  | Group nodes in the list. The root "_main_:" always exists. |
| `block_size` | internal | int | 0 |  | Size stored in the slot. |
| `ret` | output | int | 0 |  | 1 when m_alloc returned a pointer, 0 for a null result. |
| `tracked` | output | bool | 0 |  | Result of m_is_tracked for this pointer. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `m_alloc` | C source | RELOC | GOLDTL `0x0041db70` | [`m_alloc.c`](../../../../src/Develop/Units/m_alloc/m_alloc.c) |
| `m_FreeTracked` | C source | RELOC | GOLDTL `0x0041ddd0` | [`m_alloc.c`](../../../../src/Develop/Units/m_alloc/m_alloc.c) |
| `m_is_tracked` | C source | RELOC | GOLDTL `0x0041dd90` | [`m_alloc.c`](../../../../src/Develop/Units/m_alloc/m_alloc.c) |

## Sub-machines

- [Fixed size pool lifecycle](runtime-m-pool-block-lifecycle.md): A pool is a linked list of blocks that each hold max_items slots of one size. m_PoolAlloc takes the first free slot of a block with room and adds a block when none has room. m_pool_free returns a slot and releases a block when its use count reaches 0.

## Notes

- m_is_tracked(0) returns 1 (m_is_tracked:20). Script commands such as SetEmitterFlags use it as their handle check.
- A tag prefix of 16 or more characters formats the warning "m_alloc_debug: GroupInformation too long: %s" and is still copied into a 16 byte stack buffer (m_alloc:35).
- SERVER: the untracked case raises the fatal error "No more free memory slots..." and m_FreeTracked logs "Memory freed more than once or tried to free invalid pointer" and raises "Memory-Underflow Error" when the byte total goes negative (m_alloc:186, m_FreeTracked:23, m_FreeTracked:42). SERVERDE keeps the log line but not the fatal errors.
- Group nodes are never removed before shutdown, so the groups variable only grows.
