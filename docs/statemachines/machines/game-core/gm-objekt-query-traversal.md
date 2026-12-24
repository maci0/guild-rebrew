# Object query traversal stack

Generated from [`data/game-core/gm-objekt-query-traversal.json`](../../data/game-core/gm-objekt-query-traversal.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md) / [Objekt (object) record lifecycle](gm-objekt-lifecycle.md) / [gm_QueryEntities object query iterator](gm-objekt-query-iterator.md)

In list mode with tag 6 the iterator walks a tree depth first. It keeps a stack of child list heads in gm_ObjectQueryTraversalStack with the depth in gm_ObjectQueryTraversalDepth. The stack is pushed when a record with children is reached and popped when a sibling list ends.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-objekt-query-traversal)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 8 | `gm_ObjectQueryTraversalDepth` |

Reviewed: a second reader compared every transition with the code.

![Object query traversal stack](../../svg/game-core/gm-objekt-query-traversal.svg)

```mermaid
stateDiagram-v2
    state "Cursor on a record" as s0
    state "Cursor null" as s1
    [*] --> s0
    s0 --> s0: first [include_children && has_kids]
    s0 --> s0: first
    s0 --> s0: advance [has_sibling && include_children && has_kids]
    s0 --> s0: advance [has_sibling]
    s0 --> s0: advance [include_children && depth ＞ 0 && has_kids]
    s0 --> s0: advance [include_children && depth ＞ 0]
    s0 --> s1: advance
    s1 --> s0: first
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Cursor on a record |  | initial | The lookup is positioned on an object and will test it against the filters. |  |
| Cursor null |  | normal | Every object reachable from the start container has been visited. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Cursor on a record | first | `include_children && has_kids` | Cursor on a record | Only while gm_QueryActive is set: the start record's child list is pushed. | `depth++` |  | `gm_NextEntityQueryMatch:17` |
| 1 | Cursor on a record | first |  | Cursor on a record | The start object has no contents to remember, or nested search is off. |  |  | `gm_NextEntityQueryMatch:16` |
| 2 | Cursor on a record | advance | `has_sibling && include_children && has_kids` | Cursor on a record | Move to the sibling and push its child list head. | `depth++` |  | `gm_NextEntityQueryMatch:97` |
| 3 | Cursor on a record | advance | `has_sibling` | Cursor on a record | The lookup moves to the next object in the same container. |  |  | `gm_NextEntityQueryMatch:92` |
| 4 | Cursor on a record | advance | `include_children && depth > 0 && has_kids` | Cursor on a record | Sibling list ended: pop one child list head as the new cursor and push that record's own child list, so the depth is unchanged. |  |  | `gm_NextEntityQueryMatch:104` |
| 5 | Cursor on a record | advance | `include_children && depth > 0` | Cursor on a record | Pop one child list head as the new cursor. | `depth--` |  | `gm_NextEntityQueryMatch:104` |
| 6 | Cursor on a record | advance |  | Cursor null | Cursor becomes 0 and the next call returns null. |  |  | `gm_NextEntityQueryMatch:93` |
| 7 | Cursor null | first |  | Cursor on a record | A new gm_QueryEntities call resets the depth to 0 and sets a new cursor. | `depth = 0` |  | `SERVER.gm_QueryEntities:24` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `first` | first step of a query | The first object of a lookup is about to be tested. |
| `advance` | advance cursor after testing a record | The lookup moves on to the following object. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `include_children` | input | bool | 1 |  | gm_ObjectQueryIncludeChildren. |
| `has_sibling` | input | bool | 1 |  | The current record's next pointer (+0x3f) is non-null. |
| `has_kids` | input | bool | 0 |  | The record the cursor lands on has a child list (+0x14 non-null). |
| `depth` | internal | int | 0 | 0.. | gm_ObjectQueryTraversalDepth. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_NextEntityQueryMatch` | C source | RELOC | GOLDTL `0x00502850` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Notes

- Push writes gm_ObjectQueryTraversalStack[depth] and then increments. Pop reads gm_ObjectQueryTraversalStackPopBase[depth] and then decrements. In the server binary the stack is at 0x101398a0 and the pop base at 0x1013989c, four bytes lower (push at 0x100162cb, pop at 0x1001641d, depth in 0x100a8c38), so the pop reads stack[depth - 1], the slot pushed last.
- No bound check on the depth is present in the code.
