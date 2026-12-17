# Markt supervisor: phases of one market pass

Generated from [`data/actions/action-markt-supervisor-pass.json`](../../data/actions/action-markt-supervisor-pass.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Markt supervisor (market stock and price tick)](action-markt-supervisor.md)

The work he_RunMarktSupervisor does in one call while action_state is 0. The phases run in a fixed order inside that single call; the scale factor of every change is the number of game minutes since the last pass divided by 60. Kind 0x3b is HE_MARKT_SUPERVISOR (market supervisor) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-markt-supervisor-pass)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 7 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Markt supervisor: phases of one market pass](../../svg/actions/action-markt-supervisor-pass.svg)

```mermaid
stateDiagram-v2
    state "City treasury top-up" as s0
    state "Pass 1∶ raw goods slots (object kind 0x25 or 0x17)" as s1
    state "Pass 2∶ all other goods slots" as s2
    state "Pass 3a∶ trade town lager 0x1db" as s3
    state "Pass 3b∶ trade town lager 0x1dc" as s4
    state "Reschedule" as s5
    state "Pass finished" as s6
    [*] --> s0
    s0 --> s1: step
    s1 --> s2: step
    s2 --> s3: step
    s3 --> s5: step [town ≥ towns]
    s3 --> s4: step
    s4 --> s3: step
    s5 --> s6: step
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| City treasury top-up |  | initial | The city is given money when its treasury is low, so the market can keep buying (0x0056810d). |  |
| Pass 1: raw goods slots (object kind 0x25 or 0x17) |  | normal | 0x00568150..0x005684dd, 0x55 slots of the active town's stock table (0x80 bytes each). |  |
| Pass 2: all other goods slots |  | normal | 0x005684e9..0x00568840. |  |
| Pass 3a: trade town lager 0x1db |  | normal | 0x0056885e..0x00568aed, per trade town, 0x55 slots. |  |
| Pass 3b: trade town lager 0x1dc |  | normal | 0x00568af3..0x00568d2c. |  |
| Reschedule |  | normal | All slots are done. The supervisor books its next pass one hour later (0x00568d61). |  |
| Pass finished |  | final | The market pass of this hour is complete and the call returns. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | City treasury top-up | step |  | Pass 1: raw goods slots (object kind 0x25 or 0x17) | Before trading, the city treasury is checked and topped up when it holds less than 0x4e2000 credits. | `topped_up = treasury_low` | `gm_GetSeasonTreasury` `cm_RequestMoveCredits` | `0x00568127` |
| 1 | Pass 1: raw goods slots (object kind 0x25 or 0x17) | step |  | Pass 2: all other goods slots | Per active slot, with h = nominal amount (+0x34) * minutes / 60 / 14: stock below half of +0x34 counts as short. The pressure (+0x24) then rises by h * 0.8, and only when the pressure is above half the base (+0x20) does the holder receive (gm_RandomMod(100) + 80) percent of h units (at least 1) from -1. Stock above three quarters of +0x34 makes the pressure fall by h * 0.6 (to at least a quarter of the base and at least 1) and h units (at least 1) leave the holder. Above 1.5 times the base the pressure can drop to 0.4 times the base, below 0.4 times it can jump to 1.5 times; the price (+0x38) is recalculated with chance 89 in 100 or at hour 12; the slot delta is sent. |  | `gm_FindCityItemHolder` `gm_QueryEntities` `gm_GetMsgField` `gm_RandomMod` `cm_SendSellObjekt` `gm_RandomFloat01` `gm_CalcMarketSlotPrice` `cm_SendMarktSlotDelta` | `0x005684dd` |
| 2 | Pass 2: all other goods slots | step |  | Pass 3a: trade town lager 0x1db | Per active slot whose goods kind is not 0x25 or 0x17: consumption accumulates in +0x2c. When the holder has stock, +0x14 grows by the stock, the pressure (+0x24) falls by g * 0.6 to at least 1, and a third of the stock (at least 1) leaves the holder unless bit 7 of gm_ClientModeFlags is set. With no stock the pressure rises by g * 0.8, and with chance 1 in 4 the holder receives 1 to 3 units and the pressure rises by units * g * 0.6, capped at 3 times the base. g = base (+0x20) * minutes / 60 / 14. Above 1.5 times the base the pressure can drop to 0.8 times the base (stock at most half the base) or 0.4 times; below 0.4 times it can jump to 1.5 times (no stock) or 1.2 times. The price is recalculated with chance 89 in 100 or at hour 12. | `town = 0` | `gm_FindCityItemHolder` `gm_QueryEntities` `gm_GetMsgField` `cm_SendSellObjekt` `gm_RandomFloat01` `gm_CalcMarketSlotPrice` `cm_SendMarktSlotDelta` | `0x00568840` |
| 3 | Pass 3a: trade town lager 0x1db | step | `town >= towns` | Reschedule | Every trade town has been supplied, so the pass can finish. The town table entry is empty (0x00568862) or the table ends (0x00568d4a). |  |  | `0x00568865` |
| 4 | Pass 3a: trade town lager 0x1db | step |  | Pass 3b: trade town lager 0x1dc | Town index = town + 1. Needs a kind 0x47 building of that town and its object 0x1db; otherwise both lager phases are skipped for the town (0x0056887e). Per slot of object 0x1db, g = base * minutes / 60 / 14 accumulates in +0x2c and its whole part w is taken out: min(stock, w) units leave the lager when that is above 0. When the remaining amount is below g the pressure rises by (g - amount) * 0.4, capped at 3 times the base; otherwise it falls by g * 0.5 to at least a quarter of the base and at least 1. Above 2.5 times the base it can drop to 0.8 times, below 0.8 times it can jump to 2.5 times. The price is recalculated with chance 24 in 100. |  | `gm_FindKind47ByOwner` `gm_QueryEntities` `gm_GetMsgField` `cm_SendSellObjekt` `gm_RandomFloat01` `gm_CalcMarketSlotPrice` `cm_SendMarktSlotDelta` | `0x00568aed` |
| 5 | Pass 3b: trade town lager 0x1dc | step |  | Pass 3a: trade town lager 0x1db | Object 0x1dc of the same building. Per slot: when its stock is below half the base (+0x20) it receives gm_eval_SlotVoll(object, goods, max(1, gm_RandomMod(3) + g)) units and the pressure rises by g * 0.5, capped at 3 times the base; otherwise the pressure falls by g * 0.1 to at least a quarter of the base and at least 1. Next town. | `town++` | `gm_QueryEntities` `gm_RandomMod` `gm_eval_SlotVoll` `gm_GetMsgField` `cm_SendSellObjekt` `gm_CalcMarketSlotPrice` `cm_SendMarktSlotDelta` | `0x00568d2c` |
| 6 | Reschedule | step |  | Pass finished | The market is done for this hour and books its next pass, or closes for the day. From hour 0x16 on the action is freed (jump to 0x00568074); otherwise due time = now + 1 hour and action_state = 0. |  | `gm_AddTime` | `0x00568d61` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | next phase | Advances to the next phase of the same call. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `treasury_low` | input | bool | 0 |  | gm_GetSeasonTreasury(city, town) < 0x4e2000. |
| `towns` | input | int | 1 | 0..3 | Used entries in the foreign town table 0x868354..0x868c30 (stride 0x2f4, 3 at most). The loop stops at the first entry whose first byte is 0. |
| `town` | internal | int | 0 | 0..3 | Index of the trade town being processed in phase 3. |
| `topped_up` | output | bool | 0 |  | cm_RequestMoveCredits gave the city 0x4e2000 credits. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunMarktSupervisor` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00568060` | [`he_RunMarktSupervisor.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunMarktSupervisor.c) |

## Findings

Native code differs from the recovered C source here.

- he_RunMarktSupervisor.c:268 picks 0.8 times the base when the stock t is below half the base; native GOLDTL 0x0056876c-0x00568785 picks it when t is at most half the base, so the two differ when t equals exactly half the base.

## Notes

- Verified in the GOLDTL disassembly: the phase order, loop bounds (0x2a80 bytes = 0x55 slots, town table 0x868354 to 0x868c30), the object ids 0x1db and 0x1dc and the call sequence.
- The arithmetic inside the four slot loops was then read instruction by instruction in the GOLDTL disassembly (0x00568150-0x005684d3, 0x005684e9-0x00568836, 0x005688af-0x00568ae6, 0x00568b22-0x00568d25). Constants: 1/60 (double 0x665dd0), 1/14 (float 0x665ec8), 0.01, 0.5, 0.75, 0.25, 0.33, 0.1, 0.4, 0.6, 0.8, 1.2, 1.5, 2.5, 3.0 and 80.0. The C body agrees apart from the comparison recorded in findings.
- The phases are not stored anywhere; they are positions in one call.
