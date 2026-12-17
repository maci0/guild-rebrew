# Run: Berufsausbildung (vocational training)

Generated from [`data/ai/ai-run-berufsausbildung.json`](../../data/ai/ai-run-berufsausbildung.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x3a: the character sends a family member into vocational training. Message kind 0x5e carries the trainee, the payer, the chosen trade and the fee.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-berufsausbildung)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 2 |  |

Reviewed: a second reader compared every transition with the code.

![Run: Berufsausbildung (vocational training)](../../svg/ai/ai-run-berufsausbildung.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Training started" as s1
    state "Rejected" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [o1_kind == 7 && o2_kind == 0x17]
    any_state --> s2: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Training started |  | normal | The training action was sent. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `o1_kind == 7 && o2_kind == 0x17` | Training started | The trainee is enrolled in the chosen trade. | `ret = 0x3a`<br>`msg = 0x5e`<br>returns `0x3a` | `cm_SendCopyEntityData` | `ai_RunBerufsausbildung.c:11` |
| 1 | any state | run |  | Rejected | The orders do not describe a trainee and a trade. | `ret = 0`<br>returns `0` |  | `ai_RunBerufsausbildung.c:22` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunBerufsausbildung() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o1_kind` | input | int | 7 | 0..32 | Kind of the first order: must be 7, the trainee. |
| `o2_kind` | input | int | 23 | 0..32 | Kind of the second order: must be 0x17, the training choice. |
| `msg` | output | int | 0 |  | Kind byte (+4) of the action message sent with cm_SendCopyEntityData, 0 when none was sent. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunBerufsausbildung` | C source | RELOC | GOLDTL `0x004a0da0` | [`ai_RunBerufsausbildung.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunBerufsausbildung.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
