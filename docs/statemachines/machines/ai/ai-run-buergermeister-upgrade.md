# Run: Buergermeister upgrades Kerker or Rathaus

Generated from [`data/ai/ai-run-buergermeister-upgrade.json`](../../data/ai/ai-run-buergermeister-upgrade.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes methods 0x3c (Kerker, dungeon) and 0x31 (Rathaus, town hall) for the holder of office 0x0f (Buergermeister, mayor). Both routines are the same code with a different log tag and return value: an upgrade action for the public building is sent and 30 percent of its type value is taken from the public treasury.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-buergermeister-upgrade)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Run: Buergermeister upgrades Kerker or Rathaus](../../svg/ai/ai-run-buergermeister-upgrade.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Rejected" as s1
    state "Kerker upgrade ordered" as s2
    state "Rathaus upgrade ordered" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run-kerker [!treasury || office != 0x0f || (o2_kind != 4 &&…]
    any_state --> s2: run-kerker
    any_state --> s1: run-rathaus [!treasury || office != 0x0f || (o2_kind != 4 &&…]
    any_state --> s3: run-rathaus
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Rejected |  | normal | The character is not mayor, the town has no treasury, or the order is incomplete. |  |
| Kerker upgrade ordered |  | normal | The dungeon is being extended at the town's expense. |  |
| Rathaus upgrade ordered |  | normal | The town hall is being extended at the town's expense. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run-kerker | `!treasury \|\| office != 0x0f \|\| (o2_kind != 4 && level_arg != 0)` | Rejected | Only the mayor may spend the treasury on the dungeon. | `ret = 0`<br>`msg = 0`<br>returns `0` | `gm_FindPublicTreasury` | `ai_RunBuergermeisterKerker.c:26` |
| 1 | any state | run-kerker |  | Kerker upgrade ordered | The mayor orders the dungeon upgrade (log tag upgr_kerker). | `ret = 0x3c`<br>`msg = 0x1e`<br>returns `0x3c` | `gm_FindPublicTreasury` `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `ai_RunBuergermeisterKerker.c:35` |
| 2 | any state | run-rathaus | `!treasury \|\| office != 0x0f \|\| (o2_kind != 4 && level_arg != 0)` | Rejected | Only the mayor may spend the treasury on the town hall. | `ret = 0`<br>`msg = 0`<br>returns `0` | `gm_FindPublicTreasury` | `ai_RunBuergermeisterRathaus.c:34` |
| 3 | any state | run-rathaus |  | Rathaus upgrade ordered | The mayor orders the town hall upgrade (log tag upgr_rathaus). | `ret = 0x31`<br>`msg = 0x1e`<br>returns `0x31` | `gm_FindPublicTreasury` `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `ai_RunBuergermeisterRathaus.c:43` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run-kerker` | ai_RunBuergermeisterKerker() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `run-rathaus` | ai_RunBuergermeisterRathaus() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `treasury` | input | bool | 1 |  | The public treasury exists. |
| `office` | input | int | 15 | 0..40 | Office id of the character (+0x166). |
| `o2_kind` | input | int | 4 | 0..32 | Kind of the second order: 4 names the building. |
| `level_arg` | input | int | 0 | 0..4 | Field +0x10 of the first order. A nonzero value is only accepted together with a building order. |
| `msg` | output | int | 0 |  | Kind byte (+4) of the action message sent with cm_SendCopyEntityData, 0 when none was sent. |
| `ret` | output | int | 0 |  | Executed method id or 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunBuergermeisterKerker` | C source | RELOC | GOLDTL `0x0049e0c0` | [`ai_RunBuergermeisterKerker.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunBuergermeisterKerker.c) |
| `ai_RunBuergermeisterRathaus` | C source | RELOC | GOLDTL `0x0049dc70` | [`ai_RunBuergermeisterRathaus.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunBuergermeisterRathaus.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- The comment block above ai_RunBuergermeisterRathaus in the source describes a dialog record; the code is the same treasury funded upgrade as the Kerker routine.
- Kerker: GOLD 0x0049e680, GOLDDE 0x0049e680, GOLDTL 0x0049e0c0 and GOLDDETL 0x0048caf0. Rathaus: GOLD 0x0049e230, GOLDDE 0x0049e230, GOLDTL 0x0049dc70 and GOLDDETL 0x0048c6a0.
