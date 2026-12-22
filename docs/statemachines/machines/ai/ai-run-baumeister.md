# Run: Baumeister (city builder office)

Generated from [`data/ai/ai-run-baumeister.json`](../../data/ai/ai-run-baumeister.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x2f for the holder of office 0x0a (Baumeister, city builder). The builder either upgrades an existing public building or has a new one built (the log tags name the Brunnen, a well), paid from the public treasury.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-baumeister)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Run: Baumeister (city builder office)](../../svg/ai/ai-run-baumeister.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Rejected" as s1
    state "Public building upgraded" as s2
    state "Public building built" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [!treasury || office != 0x0a]
    any_state --> s2: run [o2_kind == 4]
    any_state --> s3: run [built]
    any_state --> s1: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |
| Public building upgraded |  | normal | An upgrade action (message kind 0x1e) was sent and 30 percent of the building type's value was taken from the treasury. |  |
| Public building built |  | normal | A new building was placed and its full value was taken from the treasury. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `!treasury \|\| office != 0x0a` | Rejected | Only the Baumeister can do this, and only if the town has a treasury. | `ret = 0`<br>returns `0` |  | `ai_RunBaumeister.c:33` |
| 1 | any state | run | `o2_kind == 4` | Public building upgraded | The builder orders an upgrade of the named building. | `ret = 0x2f`<br>`msg = 0x1e`<br>returns `0x2f` | `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `ai_RunBaumeister.c:36` |
| 2 | any state | run | `built` | Public building built | The builder has a new public building erected on the chosen site. | `ret = 0x2f`<br>`msg = 0`<br>returns `0x2f` | `cm_SendLogAction` `amt_ExecGebaeudeBauen` `cm_RequestMoveCredits` `cm_SendTraceEnd` | `ai_RunBaumeister.c:63` |
| 3 | any state | run |  | Rejected | No building site could be used. | `ret = 0`<br>returns `0` | `cm_SendLogAction` `amt_ExecGebaeudeBauen` `cm_SendTraceEnd` | `ai_RunBaumeister.c:78` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunBaumeister() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `treasury` | input | bool | 1 |  | The public treasury object exists (gm_FindPublicTreasury). |
| `office` | input | int | 10 | 0..40 | Office id of the character (+0x166). |
| `o2_kind` | input | int | 4 | 0..32 | Kind of the second order: 4 means an existing building to upgrade. |
| `built` | input | bool | 1 |  | amt_ExecGebaeudeBauen placed the new building. |
| `msg` | output | int | 0 |  | Kind byte (+4) of the action message sent with cm_SendCopyEntityData, 0 when none was sent. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunBaumeister` | C source | RELOC | GOLDTL `0x0049e4d0` | [`ai_RunBaumeister.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunBaumeister.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- When the first order's field +0x10 is 1..3, saved effect number +0x10 of method 0x2f (am_Methods record, float at 0x100a0c0 + 8 * slot) is set to twice the method's first base effect (0x100a0a0), on both success paths (ai_RunBaumeister.c:56, :72).
- Source header lists only GOLDDETL; GOLD 0x0049ea90 and GOLDTL 0x0049e4d0 come from functions.tsv.
