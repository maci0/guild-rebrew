# Run: Spionage (spy on a person)

Generated from [`data/ai/ai-run-spionage.json`](../../data/ai/ai-run-spionage.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x25: the character has a person spied on. Action message 0x18 carries the actor, its current building (-1 when it is in none), the target person and a duration or strength value.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-spionage)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 2 |  |

Reviewed: a second reader compared every transition with the code.

![Run: Spionage (spy on a person)](../../svg/ai/ai-run-spionage.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Spy sent" as s1
    state "Rejected" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [o1_kind == 7]
    any_state --> s2: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Spy sent |  | normal | The espionage action was sent (log tag spionage). |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `o1_kind == 7` | Spy sent | The character has the person watched by a spy. Action 0x18 (HE_SPIONAGE) is sent. | `ret = 0x25`<br>`msg = 0x18`<br>returns `0x25` | `cm_SendLogAction` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `ai_RunSpionage.c:19` |
| 1 | any state | run |  | Rejected | No spy is sent, because the order does not name a person. | `ret = 0`<br>returns `0` |  | `ai_RunSpionage.c:16` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunSpionage() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o1_kind` | input | int | 7 | 0..32 | Kind of the order: must be 7, the person to spy on. |
| `msg` | output | int | 0 |  | Kind byte (+4) of the action message sent with cm_SendCopyEntityData, 0 when none was sent. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunSpionage` | C source | RELOC | GOLDTL `0x0049c130` | [`ai_RunSpionage.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunSpionage.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- The message buffer is not cleared before use in this routine (ai_RunSpionage.c:14).
