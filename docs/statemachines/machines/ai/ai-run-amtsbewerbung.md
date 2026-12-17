# Run: Amtsbewerbung (apply for office)

Generated from [`data/ai/ai-run-amtsbewerbung.json`](../../data/ai/ai-run-amtsbewerbung.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x0a: the character files an application for the office named in the order.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-amtsbewerbung)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 2 |  |

Not yet reviewed by a second reader.

![Run: Amtsbewerbung (apply for office)](../../svg/ai/ai-run-amtsbewerbung.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Application filed" as s1
    state "Rejected" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [o1_kind == 0x0a && accepted]
    any_state --> s2: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Application filed |  | normal | The character is now a candidate for the office and will appear in the next election. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `o1_kind == 0x0a && accepted` | Application filed | The office accepts the application. | `ret = 0x0a`<br>returns `0x0a` | `amt_ApplyForOffice` | `ai_RunAmtsbewerbung.c:13` |
| 1 | any state | run |  | Rejected | Not an application order, or the office refused (no free slot, not eligible). | `ret = 0`<br>returns `0` |  | `ai_RunAmtsbewerbung.c:10` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunAmtsbewerbung() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o1_kind` | input | int | 10 | 0..32 | Kind of the order: must be 0x0a, an office application. |
| `accepted` | input | bool | 1 |  | amt_ApplyForOffice accepted the application. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunAmtsbewerbung` | C source | RELOC | GOLDTL `0x00497000` | [`ai_RunAmtsbewerbung.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunAmtsbewerbung.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
