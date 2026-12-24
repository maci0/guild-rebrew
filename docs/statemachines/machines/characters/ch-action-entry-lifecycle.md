# Action queue entry lifecycle

Generated from [`data/characters/ch-action-entry-lifecycle.json`](../../data/characters/ch-action-entry-lifecycle.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character action dispatch](ch-action-queue.md)

One of the 2000 entries of ch_ActionQueuePool. ch_InsertAction links an entry in front of an existing one, ch_ExecuteAction runs it while it is the head, and ch_RemoveQueueEntry unlinks and clears it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-action-entry-lifecycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Action queue entry lifecycle](../../svg/characters/ch-action-entry-lifecycle.svg)

```mermaid
stateDiagram-v2
    state "Free pool entry" as s0
    state "Linked, not run yet" as s1
    state "Linked, handler has run" as s2
    [*] --> s0
    s0 --> s0: insert [!pool_free]
    s0 --> s1: insert [beyond_map]
    s0 --> s0: insert [!args_valid]
    s0 --> s1: insert
    s1 --> s2: execute
    s2 --> s2: execute
    s1 --> s1: cancel
    s2 --> s2: cancel
    s1 --> s0: remove
    s2 --> s0: remove
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Free pool entry |  | initial | All 0x194 bytes are zero. |  |
| Linked, not run yet | `zustand 0` | normal | The action waits in the character's queue and its handler has not been called yet. |  |
| Linked, handler has run | `zustand > 0` | normal | The action is at the head of the queue and its handler has been called at least once. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Free pool entry | insert | `!pool_free` | Free pool entry | All pool entries are in use, so the new action is dropped and the game reports an error message. | `ret = 0` | `ReportMessage` | `ch_InsertAction:18` |
| 1 | Free pool entry | insert | `beyond_map` | Linked, not run yet | A walk target outside the map removes the entry given as insert position instead of the new one. The new walk entry stays linked in the queue and will run, but the caller gets 0. | `zustand = 0`<br>`cancel_requested = 0`<br>`ret = 0` | `ch_GetFreeQueueEntry` `ch_RemoveQueueEntry` | `ch_InsertAction:64` |
| 2 | Free pool entry | insert | `!args_valid` | Free pool entry | The fresh entry is linked first and removed again when the kind specific check fails. Kind 0x33 also reports an error message. | `ret = 0` | `ReportMessage` `ch_RemoveQueueEntry` | `ch_InsertAction:41` |
| 3 | Free pool entry | insert |  | Linked, not run yet | A free pool entry is taken and linked into the character's queue as a new pending action. | `zustand = 0`<br>`cancel_requested = 0`<br>`ret = 1` | `ch_GetFreeQueueEntry` `ch_ValidateActionLinks` | `ch_InsertAction:22` |
| 4 | Linked, not run yet | execute |  | Linked, handler has run | The action reaches the head of the queue and its handler runs for the first time. | `zustand++` |  | `ch_ExecuteAction:11` |
| 5 | Linked, handler has run | execute |  | Linked, handler has run | The handler runs again on a later frame because the action is not finished. | `zustand++` |  | `ch_ExecuteAction:12` |
| 6 | Linked, not run yet | cancel |  | Linked, not run yet | Only the head entry is flagged. All entries behind it are removed. | `cancel_requested = 1`<br>`standup_queued = sitting` | `ch_RemoveQueueEntry` `ch_QueueStandUpAnimation` | `ch_CancelActionQueue:12` |
| 7 | Linked, handler has run | cancel |  | Linked, handler has run | A cancel marks the running action so that its handler can stop cleanly. A sitting character also gets a stand up action queued. | `cancel_requested = 1`<br>`standup_queued = sitting` | `ch_RemoveQueueEntry` `ch_QueueStandUpAnimation` | `ch_CancelActionQueue:12` |
| 8 | Linked, not run yet | remove |  | Free pool entry | A queued action is removed before it ever ran and the pool entry becomes free again. | `zustand = 0`<br>`cancel_requested = 0` |  | `ch_RemoveQueueEntry:33` |
| 9 | Linked, handler has run | remove |  | Free pool entry | The running action finished or was removed and the pool entry becomes free again. | `zustand = 0`<br>`cancel_requested = 0` |  | `ch_RemoveQueueEntry:33` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `insert` | ch_InsertAction() | Game code queues a new action for a character, for example a walk, an animation or a wait. |
| `execute` | ch_ExecuteAction() | The per frame character update runs the handler of the entry at the head of the queue. |
| `cancel` | ch_CancelActionQueue() | Game code aborts everything the character is doing, for example when it gets a new order. |
| `remove` | ch_RemoveQueueEntry() | Called by the handler itself or by ch_ClearActionQueue. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `pool_free` | input | bool | 1 |  | ch_GetFreeQueueEntry found an unused entry among the 2000. |
| `args_valid` | input | bool | 1 |  | Kind specific checks pass: kind 0x33 needs a consistent id and universe pair, kind 0x2d needs cell 0..256, universe 0..64 and an unlocked universe. |
| `beyond_map` | input | bool | 0 |  | Kind 0x2d only: the owner's scene has a supermap (+0xb0) and the target column or row is larger than the universe's map size (+0xb4). |
| `sitting` | input | bool | 0 |  | Owner flag 0x10. |
| `zustand` | internal | int | 0 |  | Call counter of the entry (+0xc). 0 means the handler has not run yet. |
| `cancel_requested` | internal | bool | 0 |  | Byte +0x190 of the entry. Handlers poll it. |
| `standup_queued` | output | bool | 0 |  | ch_CancelActionQueue queued the stand up action (kind 0x30). |
| `ret` | output | int | 0 |  | 1 when ch_InsertAction returned an entry. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_InsertAction` | C source | RELOC | GOLDTL `0x004051d0` | [`character.c`](../../../../src/Develop/DieGildeAddOn/game/character.c) |
| `ch_GetFreeQueueEntry` | C source | RELOC | GOLDTL `0x00405080` | [`character.c`](../../../../src/Develop/DieGildeAddOn/game/character.c) |
| `ch_ExecuteAction` | C source | EXACT | GOLDTL `0x004054b0` | [`character.c`](../../../../src/Develop/DieGildeAddOn/game/character.c) |
| `ch_RemoveQueueEntry` | C source | EXACT | GOLDTL `0x004050c0` | [`character.c`](../../../../src/Develop/DieGildeAddOn/game/character.c) |
| `ch_ClearActionQueue` | C source | RELOC | GOLDTL `0x00405130` | [`character.c`](../../../../src/Develop/DieGildeAddOn/game/character.c) |
| `ch_CancelActionQueue` | C source | RELOC | GOLDTL `0x00406120` | [`character.c`](../../../../src/Develop/DieGildeAddOn/game/character.c) |

## Notes

- ch_InsertAction returns 0 without taking an entry when the insert position is null (ch_InsertAction:10). An unregistered kind is stored as kind 0 with the requested kind as its first parameter.
- ch_ClearActionQueue frees the waypoint buffer (+0xf4) of kind 0x2d entries before removing them (ch_ClearActionQueue:7).
- For kind 0x2d with a supermap on the owner's scene, a target cell beyond the universe size removes the entry passed as insert position, not the new entry (ch_InsertAction:64).
