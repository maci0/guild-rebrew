# Run: upgrade the Zunft (guild house)

Generated from [`data/ai/ai-run-upgrade-zunft.json`](../../data/ai/ai-run-upgrade-zunft.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x39. Either the character donates money to the guild fund, or, as a guild leader with an inventory record in hand, has the guild house upgraded for 30 percent of its type value from that fund.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-upgrade-zunft)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Run: upgrade the Zunft (guild house)](../../svg/ai/ai-run-upgrade-zunft.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Money moved to the guild" as s1
    state "Rejected" as s2
    state "Guild house upgrade ordered" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [o1_kind == 1 && o2_kind == 0x12 && amount_posit…]
    any_state --> s2: run [o1_kind == 1 && o2_kind == 0x12 && amount_posit…]
    any_state --> s3: run [o1_kind == 4 && o2_kind == 1 && resolved]
    any_state --> s2: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Money moved to the guild |  | normal | The amount was transferred from the character to the fund. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |
| Guild house upgrade ordered |  | normal | Upgrade action 0x1e sent and paid from the fund (log tag upgr_ai_zunfthaus). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `o1_kind == 1 && o2_kind == 0x12 && amount_positive && resolved` | Money moved to the guild | The character pays into the guild fund. | `ret = 0x39`<br>`msg = 0`<br>returns `0x39` | `cm_RequestMoveCredits` | `ai_RunUpgradeZunft.c:28` |
| 1 | any state | run | `o1_kind == 1 && o2_kind == 0x12 && amount_positive` | Rejected | The character keeps its donation, because the guild fund named in the order no longer exists. | `ret = 0`<br>returns `0` |  | `ai_RunUpgradeZunft.c:31` |
| 2 | any state | run | `o1_kind == 4 && o2_kind == 1 && resolved` | Guild house upgrade ordered | The guild house is extended. | `ret = 0x39`<br>`msg = 0x1e`<br>returns `0x39` | `gm_GetTypeProductValue` `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `ai_RunUpgradeZunft.c:41` |
| 3 | any state | run |  | Rejected | The orders fit neither case or an object is gone. | `ret = 0`<br>returns `0` |  | `ai_RunUpgradeZunft.c:71` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunUpgradeZunft() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o1_kind` | input | int | 1 | 0..32 | Kind of the first order: 1 a fund record, 4 the guild building. |
| `o2_kind` | input | int | 18 | 0..32 | Kind of the second order: 0x12 an amount, 1 a fund record. |
| `amount_positive` | input | bool | 1 |  | The amount in the second order is nonzero. The compare is unsigned (ai_RunUpgradeZunft.c:28), so a negative amount also passes. |
| `resolved` | input | bool | 1 |  | Every object named in the orders resolves. |
| `msg` | output | int | 0 |  | Kind byte (+4) of the action message sent with cm_SendCopyEntityData, 0 when none was sent. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunUpgradeZunft` | C source | RELOC | GOLDTL `0x004a08a0` | [`ai_RunUpgradeZunft.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunUpgradeZunft.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- Source header lists only GOLDDETL; GOLD 0x004a0e60 and GOLDTL 0x004a08a0 from functions.tsv.
