# Run: change profession

Generated from [`data/ai/ai-run-change-profession.json`](../../data/ai/ai-run-change-profession.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x34: the character builds a business of a new trade and switches to it. On success its level is set from the order, it gains 8 action points and bit 0x1000000 of f_1c8 is set.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-change-profession)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 2 |  |

Reviewed: a second reader compared every transition with the code.

![Run: change profession](../../svg/ai/ai-run-change-profession.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Profession changed" as s1
    state "Rejected" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [built]
    any_state --> s2: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Profession changed |  | normal | New business built, level set, 8 action points gained. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `built` | Profession changed | The character starts over in a new trade. | `ret = 0x34`<br>returns `0x34` | `amt_ExecGebaeudeBauen` `cm_RequestChangeBits` `cm_RequestSetEntityLevel` `gm_ModifyHealth` | `ai_RunChangeProfession.c:11` |
| 1 | any state | run |  | Rejected | No building could be placed. | `ret = 0`<br>returns `0` | `amt_ExecGebaeudeBauen` | `ai_RunChangeProfession.c:17` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunChangeProfession() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `built` | input | bool | 1 |  | amt_ExecGebaeudeBauen placed the building. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunChangeProfession` | C source | RELOC | GOLDTL `0x0049f230` | [`ai_RunChangeProfession.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunChangeProfession.c) |
