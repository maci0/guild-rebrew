# Meister requests a capacity upgrade (Ausbau)

Generated from [`data/ai/ai-ausbau-upgrade-request.json`](../../data/ai/ai-ausbau-upgrade-request.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Upkeep pass of a service master (Wache, Diebe, Raeuber)](ai-meister-upkeep.md)

ai_RequestAusbauUpgrade lets a workshop master buy a capacity upgrade (log tag AI_kapazitaet) for a store of its building. It costs 12800 (0x3200) from the owner and from the master's AI budget and is allowed once per round: bit 8 of f_1c8 blocks further spending.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-ausbau-upgrade-request)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 4 | `meister->f_1c8 & 8` |

Reviewed: a second reader compared every transition with the code.

![Meister requests a capacity upgrade (Ausbau)](../../svg/ai/ai-ausbau-upgrade-request.svg)

```mermaid
stateDiagram-v2
    state "May spend" as s0
    state "Spent this round" as s1
    [*] --> s0
    s1 --> s0: round-change
    s1 --> s1: visit [spent]
    s0 --> s0: visit [!store || roll ＜ chance || upgrade_running || l…]
    s0 --> s1: visit
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| May spend |  | initial | The master has not made a large purchase in this period. |  |
| Spent this round |  | normal | Bit 8 of f_1c8 is set. The same bit also stops the stall purchase and hiring. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Spent this round | round-change |  | May spend | The new round lifts the block; the master may spend again. | `spent = 0`<br>`sent = 0` |  | `gm_RunRoundUpdate:21` |
| 1 | Spent this round | visit | `spent` | Spent this round | The master already spent; no further upgrade. | `sent = 0` |  | `ai_RequestAusbauUpgrade:8` |
| 2 | May spend | visit | `!store \|\| roll < chance \|\| upgrade_running \|\| level >= 3 \|\| budget < 0x9600` | May spend | No store, the random test says not now, an upgrade is already under way, the store is at level 3, or the budget is below 38400 (0x9600). | `sent = 0` | `gm_RandomMod` `he_StartHandlungSearch` | `ai_RequestAusbauUpgrade:5` |
| 3 | May spend | visit |  | Spent this round | The upgrade is ordered and paid: 12800 leaves the owner's purse and the master's budget. | `sent = 1`<br>`spent = 1` | `gm_RandomMod` `he_StartHandlungSearch` `cm_SendLogAction` `cm_SendCopyEntityData` `cm_RequestMoveCredits` `cm_SendTraceEnd` | `ai_RequestAusbauUpgrade:23` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `visit` | ai_RequestAusbauUpgrade(store, meister, chance) | Called in every upkeep pass. |
| `round-change` | gm_RunRoundUpdate() | A new round (game year turn) begins. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `store` | input | bool | 1 |  | The store object passed by the caller exists. |
| `spent` | internal | bool | 0 |  | f_1c8 bit 8 of the master. |
| `roll` | input | int | 50 | 0..99 | gm_RandomMod(100). |
| `chance` | input | int | 10 | 0..100 | Threshold passed by the caller: 10 from the guard, thief and robber masters, 0x19 from the workshop, resource and production masters (ai_UpdateMeisterBuilding, ai_StartMeisterProduction, ai_PlanMasterProduction, ai_RunWorkshopMaster, ai_RunResourceMaster), 0x32 from the warehouse master. |
| `upgrade_running` | input | bool | 0 |  | An action of kind 0x13 for the building already exists. |
| `level` | input | int | 0 | 0..3 | Field +0x0e of the store, its upgrade level. |
| `budget` | input | int | 40960 | 0..131072 | ai_spending_budget of the master. |
| `sent` | output | bool | 0 |  | An upgrade action (kind 0x13) was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RequestAusbauUpgrade` | C source | RELOC | GOLDTL `0x00487c00` | [`ai_RequestAusbauUpgrade.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RequestAusbauUpgrade.c) |
| `gm_RunRoundUpdate` | C source | RELOC | GOLDTL `0x00543080` | [`gm_RunRoundUpdate.c`](../../../../src/Develop/DieGildeAddOn/game/gm_RunRoundUpdate.c) |

## Notes

- f_1c8 bit 8 is cleared by gm_RunRoundUpdate at each round change (see round-entity-flag-reset).
- The random test skips when roll < chance, so a higher 'chance' argument makes the upgrade less likely.
