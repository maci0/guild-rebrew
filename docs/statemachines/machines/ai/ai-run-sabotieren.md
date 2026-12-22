# Run: Sabotieren (sabotage a building)

Generated from [`data/ai/ai-run-sabotieren.json`](../../data/ai/ai-run-sabotieren.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x17: the character orders a sabotage of a rival's building. Action message 0x19 names the actor, the building it acts from (its current building at +0x170, or -1 when it is in none), the target and a strength value.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-sabotieren)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 2 |  |

Reviewed: a second reader compared every transition with the code.

![Run: Sabotieren (sabotage a building)](../../svg/ai/ai-run-sabotieren.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Sabotage ordered" as s1
    state "Rejected" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [o1_kind == 4 && target_ok]
    any_state --> s2: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Sabotage ordered |  | normal | The sabotage action is on its way (log tag sabotage). The method's four drive effects are scaled by the factor in the order. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `o1_kind == 4 && target_ok` | Sabotage ordered | The character sends saboteurs to damage a rival's building. Action 0x19 (HE_SABOTAGE) is sent. | `ret = 0x17`<br>`msg = 0x19`<br>returns `0x17` | `gm_SearchTable67` `cm_SendLogAction` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `ai_RunSabotieren.c:30` |
| 1 | any state | run |  | Rejected | No sabotage takes place, because the order names no building or the building no longer exists. | `ret = 0`<br>returns `0` |  | `ai_RunSabotieren.c:23` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunSabotieren() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o1_kind` | input | int | 4 | 0..32 | Kind of the order: must be 4, the target building. |
| `target_ok` | input | bool | 1 |  | The target building exists. |
| `msg` | output | int | 0 |  | Kind byte (+4) of the action message sent with cm_SendCopyEntityData, 0 when none was sent. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunSabotieren` | C source | RELOC | GOLDTL `0x004994c0` | [`ai_RunSabotieren.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunSabotieren.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- Source header lists only GOLDDETL; GOLD 0x00499a80, GOLDTL 0x004994c0 from functions.tsv.
