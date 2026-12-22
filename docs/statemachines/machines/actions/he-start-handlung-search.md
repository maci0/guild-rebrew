# Handlung search: filtered iterator over the action slots

Generated from [`data/actions/he-start-handlung-search.json`](../../data/actions/he-start-handlung-search.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Global iterator that action handlers use to find other action records (Handlungen) by kind, serial, house or target. he_StartHandlungSearch sets the filters and the cursor, each he_fn_Handlung call advances the cursor to the next match, and the cursor is cleared when the last used slot has been passed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-start-handlung-search)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 8 | `he_HandlungSearchCursor, he_HandlungSearchInitFlag` |

Reviewed: a second reader compared every transition with the code.

![Handlung search: filtered iterator over the action slots](../../svg/actions/he-start-handlung-search.svg)

```mermaid
stateDiagram-v2
    state "No search started" as s0
    state "Cursor on a returned record" as s1
    state "Cursor null" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s2: start [!any_used_slot]
    any_state --> s2: start [first_used_is_last]
    any_state --> s1: start [match_ahead && filter_given]
    any_state --> s2: start
    s1 --> s1: next [match_ahead && filter_given]
    s1 --> s2: next
    s2 --> s2: next
    s0 --> s0: next
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No search started |  | initial | No caller is currently walking the list of running actions. Globals hold whatever the previous search left. |  |
| Cursor on a returned record |  | normal | The caller is looking at one running action that fits its filter, for example another action of the same kind on the same building. he_HandlungSearchCursor (GOLDTL 0x7dc420) points at the record just returned. |  |
| Cursor null |  | normal | The walk is over: there are no more running actions that fit the filter. he_HandlungSearchCursor = 0. Further he_fn_Handlung calls return 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | start | `!any_used_slot` | Cursor null | A caller starts a search while no action is running at all, so it gets nothing. All 0x400 slots are empty: the cursor is set to 0 and he_fn_Handlung returns 0 at once, before it clears init_flag. | `init_flag = 1`<br>`result = 0` | `he_fn_Handlung` | `he_StartHandlungSearch.c:57` |
| 1 | any state | start | `first_used_is_last` | Cursor null | The only used slot at or after the start is the last used slot, and the search returns nothing without testing it, even when that record fits the filter. he_fn_Handlung compares the cursor with the address of slot he_LastEventSlot before it reads init_flag and returns 0 when they are equal; the cursor and init_flag stay as set. | `init_flag = 1`<br>`result = 0` | `he_fn_Handlung` | `0x005462f1` |
| 2 | any state | start | `match_ahead && filter_given` | Cursor on a returned record | A caller starts a search and gets the first running action that fits. Filters are reset to wildcards and then set from the argument pairs: selector 0 kind byte, 1 serial (+4), 2 house (+8), 3 target (+0x10). init_flag = 1 makes the first he_fn_Handlung call test the cursor slot before stepping. | `init_flag = 0`<br>`result = 1` | `he_fn_Handlung` | `0x0054638d` |
| 3 | any state | start |  | Cursor null | A caller starts a search but no running action fits the filter, so it gets nothing. | `init_flag = 0`<br>`result = 0` | `he_fn_Handlung` | `0x00546385` |
| 4 | Cursor on a returned record | next | `match_ahead && filter_given` | Cursor on a returned record | The caller asks for the next fitting action and there is one. Cursor steps by one record (0x14c bytes) per slot tested. | `result = 1` |  | `0x0054638d` |
| 5 | Cursor on a returned record | next |  | Cursor null | The caller asks for the next fitting action and the list ends without one. The slot at he_LastEventSlot was tested without a match; the cursor is cleared. | `result = 0` |  | `0x00546385` |
| 6 | Cursor null | next |  | Cursor null | Asking again after the end keeps returning nothing. Null cursor: returns 0 without touching the globals. | `result = 0` |  | `0x00546395` |
| 7 | No search started | next |  | No search started | Asking for the next action without starting a search has no defined meaning. Behavior depends on the stale cursor of the previous search; callers always start first. | `result = 0` |  | `0x005462e1` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | he_StartHandlungSearch(n, ...) | Resets the filters, reads n (selector, value) pairs, puts the cursor on the first used slot and returns the first he_fn_Handlung() result. |
| `next` | he_fn_Handlung() | Returns the next matching action record or 0. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `any_used_slot` | input | bool | 1 |  | At least one of the 0x400 slots has a nonzero kind byte. |
| `first_used_is_last` | input | bool | 0 |  | The first used slot found by he_StartHandlungSearch is slot he_LastEventSlot, so the cursor starts on the address that he_fn_Handlung treats as the end. |
| `match_ahead` | input | bool | 1 |  | A record matching the filters lies between the cursor and slot he_LastEventSlot (inclusive of the slot reached by stepping). |
| `filter_given` | input | bool | 1 |  | At least one filter is not its wildcard value (kind 0xff, serial -1, house 0xffff, target -1). |
| `result` | output | bool | 0 |  | 1 when the call returned a record, 0 when it returned null. |
| `init_flag` | internal | bool | 0 |  | he_HandlungSearchInitFlag (GOLDTL 0x7749dc). Set by start, cleared by the first he_fn_Handlung call so that call tests the cursor slot itself. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_StartHandlungSearch` | C source | RELOC | GOLDTL `0x005463a0` | [`he_StartHandlungSearch.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartHandlungSearch.c) |
| `he_fn_Handlung` | native disassembly | NEAR_MATCHING | GOLDTL `0x005462a0` | [`he_fn_Handlung.c`](../../../../src/Develop/DieGildeAddOn/game/he_fn_Handlung.c) |

## Notes

- he_fn_Handlung is SIZE_MISMATCH in all three clients; its transitions were read from GOLDTL 0x005462a0 (252 bytes, fully read). he_StartHandlungSearch is RELOC and read from C.
- Native match rule per slot (0x00546334 to 0x0054636f): an empty slot never matches. A kind, serial or house filter that is set must equal the record field and marks the slot as matched. If the target filter is set, the slot matches exactly when +0x10 equals it. If the target filter is the wildcard, the slot matches only when at least one other filter marked it, so a search with no filter at all returns nothing.
- he_fn_Handlung returns 0 immediately when the cursor is null, equals the address of slot he_LastEventSlot, or lies above it (0x005462e7 to 0x005462f7), and in that case does not clear the cursor. A cursor that returned the record in the last used slot therefore ends the search on the next call without the state change to a null cursor; the model folds this into exhausted.
- When he_LastEventSlot is outside 0..0x3ff the function reports "he_fn_Handlung(): invalid Handlungen_LAST" and uses a null base, which makes every call return 0.
- There is one global cursor and one filter set. A search started inside the loop of another search (for example from a callee) restarts the iterator for both.
- Callers in this slice use it for duplicate checks in create handlers: selector pairs (0, kind) and (3, target building).
