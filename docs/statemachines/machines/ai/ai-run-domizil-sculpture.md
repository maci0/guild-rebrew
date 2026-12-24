# Run: build or upgrade Domizil and Sculpture

Generated from [`data/ai/ai-run-domizil-sculpture.json`](../../data/ai/ai-run-domizil-sculpture.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes methods 0x40 (Domizil, the dynasty residence) and 0x43 (sculpture). Both routines are the same code: if the second order names an existing building it is upgraded for 30 percent of the type value, otherwise a new building is placed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-domizil-sculpture)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Run: build or upgrade Domizil and Sculpture](../../svg/ai/ai-run-domizil-sculpture.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Upgrade ordered" as s1
    state "New building placed" as s2
    state "Rejected" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run-domizil [o2_kind == 4]
    any_state --> s2: run-domizil [built]
    any_state --> s3: run-domizil
    any_state --> s1: run-sculpture [o2_kind == 4]
    any_state --> s2: run-sculpture [built]
    any_state --> s3: run-sculpture
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Upgrade ordered |  | normal | Upgrade action 0x1e sent, the character paid 30 percent of the value. |  |
| New building placed |  | normal | The residence or sculpture now stands on the chosen site. |  |
| Rejected |  | normal | No site was usable. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run-domizil | `o2_kind == 4` | Upgrade ordered | The dynasty extends its residence. | `ret = 0x40`<br>`msg = 0x1e`<br>returns `0x40` | `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `ai_RunDomizil.c:23` |
| 1 | any state | run-domizil | `built` | New building placed | The dynasty builds its residence. | `ret = 0x40`<br>`msg = 0`<br>returns `0x40` | `amt_ExecGebaeudeBauen` | `ai_RunDomizil.c:45` |
| 2 | any state | run-domizil |  | Rejected | The residence cannot be built here. | `ret = 0`<br>`msg = 0`<br>returns `0` | `amt_ExecGebaeudeBauen` | `ai_RunDomizil.c:45` |
| 3 | any state | run-sculpture | `o2_kind == 4` | Upgrade ordered | The character has its sculpture enlarged and pays 30 percent of the type value. Action 0x1e (HE_GEB_UPGRADEN) is sent. | `ret = 0x43`<br>`msg = 0x1e`<br>returns `0x43` | `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `ai_RunSculpture.c:23` |
| 4 | any state | run-sculpture | `built` | New building placed | The character puts up a new sculpture on the chosen site. amt_ExecGebaeudeBauen placed it. | `ret = 0x43`<br>`msg = 0`<br>returns `0x43` | `amt_ExecGebaeudeBauen` | `ai_RunSculpture.c:45` |
| 5 | any state | run-sculpture |  | Rejected | The sculpture cannot be placed here. | `ret = 0`<br>`msg = 0`<br>returns `0` | `amt_ExecGebaeudeBauen` | `ai_RunSculpture.c:45` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run-domizil` | ai_RunDomizil() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `run-sculpture` | ai_RunSculpture() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o2_kind` | input | int | 4 | 0..32 | Kind of the second order: 4 names an existing building, anything else is a site. |
| `built` | input | bool | 1 |  | amt_ExecGebaeudeBauen placed the building. |
| `msg` | output | int | 0 |  | Kind byte (+4) of the action message sent with cm_SendCopyEntityData, 0 when none was sent. |
| `ret` | output | int | 0 |  | Executed method id or 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunDomizil` | C source | RELOC | GOLDTL `0x0048d910` | [`ai_RunDomizil.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunDomizil.c) |
| `ai_RunSculpture` | C source | RELOC | GOLDTL `0x0048eaa0` | [`ai_RunSculpture.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunSculpture.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- Domizil: GOLD 0x0048e360, GOLDDE 0x0048e370, GOLDTL 0x0048d910 and GOLDDETL 0x0047c7e0. Sculpture: GOLD 0x0048f4f0, GOLDDE 0x0048f500, GOLDTL 0x0048eaa0 and GOLDDETL 0x0047d970.
