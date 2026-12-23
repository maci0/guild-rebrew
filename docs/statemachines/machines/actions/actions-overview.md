# Actions (Handlungen) overview

Generated from [`data/actions/actions-overview.json`](../../data/actions/actions-overview.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md)

An action (Handlung) is an order or event that takes time: a raid, a courtship, a fire, a birth. The map shows the request check, the life of an action record and the two countdown tables next to it. Each kind of action is a child of the action record lifecycle.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/actions-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 5 | 8 |  |

![Actions (Handlungen) overview](../../svg/actions/actions-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Action table idle" as s0
    state "Action record lifecycle" as s1
    state "Action request handlers∶ query and" as s2
    state "Event deal countdown" as s3
    state "Event slot countdown for action points" as s4
    [*] --> s0
    s0 --> s1: to-action-record-lifecycle
    s1 --> s0: done
    s0 --> s2: to-action-request-mode-dispatch
    s2 --> s0: done
    s0 --> s3: to-he-tick-event-deals
    s3 --> s0: done
    s0 --> s4: to-he-tick-ap-events
    s4 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Action table idle |  | initial | The client walks its action table every frame. No record is being looked at. |  |
| Action record lifecycle |  | normal | Life of one HE_ACTION record (Handlung/Ereignis: a character action or world event) in the 1024 entry table he_ActionSlots. | [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) |
| Action request handlers: query and |  | normal | Shared routing of the he_Handle*Request functions. Each gets an entity and a request whose first int is the mode. Mode 1 asks whether the action is offered and fills the tooltip text; mode 3 executes it by opening the action's dialog. | [Action request handlers: query and execute modes](action-request-mode-dispatch.md) |
| Event deal countdown |  | normal | Life of one event deal record (stride 0xa4, 256 records). Each call of he_TickEventDeals decrements the record's countdown byte and clears the dword 4 bytes before it when the countdown reaches exactly zero. | [Event deal countdown](he-tick-event-deals.md) |
| Event slot countdown for action points |  | normal | Life of one of the 256 slots in he_ApEvents (0x50 bytes each). | [Event slot countdown for action points and money (he_ApEvents)](he-tick-ap-events.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Action table idle | to-action-record-lifecycle |  | Action record lifecycle | An order or a world event creates, runs or ends an action record. |  |  |  |
| 1 | Action record lifecycle | done |  | Action table idle | Action record lifecycle has finished its step and control returns to the caller. |  |  |  |
| 2 | Action table idle | to-action-request-mode-dispatch |  | Action request handlers: query and | A menu or a computer player asks whether an action is possible, or orders it. |  |  |  |
| 3 | Action request handlers: query and | done |  | Action table idle | Action request handlers: query and has finished its step and control returns to the caller. |  |  |  |
| 4 | Action table idle | to-he-tick-event-deals |  | Event deal countdown | The countdown of the event deals is due. |  |  |  |
| 5 | Event deal countdown | done |  | Action table idle | Event deal countdown has finished its step and control returns to the caller. |  |  |  |
| 6 | Action table idle | to-he-tick-ap-events |  | Event slot countdown for action points | A round ends and gm_RunRoundUpdate counts the action point events down. |  |  |  |
| 7 | Event slot countdown for action points | done |  | Action table idle | Event slot countdown for action points has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-action-record-lifecycle` | Action record lifecycle | An order or a world event creates, runs or ends an action record: Action record lifecycle (he_ActionSlots). |
| `to-action-request-mode-dispatch` | Action request handlers: query and | A menu or a computer player asks whether an action is possible, or orders it: Action request handlers: query and execute modes. |
| `to-he-tick-event-deals` | Event deal countdown | The countdown of the event deals is due: Event deal countdown. |
| `to-he-tick-ap-events` | Event slot countdown for action points | A round ends and gm_RunRoundUpdate counts the action point events down: Event slot countdown for action points and money (he_ApEvents). |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_CreateEventFromRequest` | C source | RELOC | GOLDTL `0x00545fe0` | [`he_CreateEventFromRequest.c`](../../../../src/Develop/DieGildeAddOn/game/he_CreateEventFromRequest.c) |
| `he_HandleMedicusRequest` | C source | RELOC | GOLDTL `0x004f7460` | [`he_HandleMedicusRequest.c`](../../../../src/Develop/DieGildeAddOn/game/he_HandleMedicusRequest.c) |
| `he_TickEventDeals` | C source | RELOC | GOLDTL `0x00546ed0` | [`he_TickEventDeals.c`](../../../../src/Develop/DieGildeAddOn/game/he_TickEventDeals.c) |
| `he_TickApEvents` | C source | RELOC | GOLDTL `0x00546f80` | [`he_TickApEvents.c`](../../../../src/Develop/DieGildeAddOn/game/he_TickApEvents.c) |

## Sub-machines

- [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md): Life of one HE_ACTION record (Handlung/Ereignis: a character action or world event) in the 1024 entry table he_ActionSlots. A create command fills a free slot and runs the kind's create handler; three dispatch passes then call the kind's run handler (by due time, every frame, or every round); the handler moves action_state forward, usually by broadcasting cm_SendSetHE; a negative action_state means cancelled and makes the handler free the record. Each action kind has its own child machine over action_state.
- [Action request handlers: query and execute modes](action-request-mode-dispatch.md): Shared routing of the he_Handle*Request functions. Each gets an entity and a request whose first int is the mode. Mode 1 asks whether the action is offered and fills the tooltip text; mode 3 executes it by opening the action's dialog. The handler returns 1 when the action is not available and 2 (or the dialog's result) when it is.
- [Event deal countdown](he-tick-event-deals.md): Life of one event deal record (stride 0xa4, 256 records). Each call of he_TickEventDeals decrements the record's countdown byte and clears the dword 4 bytes before it when the countdown reaches exactly zero.
- [Event slot countdown for action points and money (he_ApEvents)](he-tick-ap-events.md): Life of one of the 256 slots in he_ApEvents (0x50 bytes each). A slot holds a change of action points (+8), a change of money (+0xc) and a text (+0x10) for one character; he_RegisterApEvent fills it with a lifetime of 2 rounds. gm_RunRoundUpdate calls he_TickApEvents once per round; each call decrements the signed byte at +0 of every slot and clears the slot payload when the byte is zero or negative.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
