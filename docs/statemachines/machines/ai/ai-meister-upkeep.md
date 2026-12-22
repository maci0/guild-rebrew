# Upkeep pass of a service master (Wache, Diebe, Raeuber)

Generated from [`data/ai/ai-meister-upkeep.json`](../../data/ai/ai-meister-upkeep.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md)

The fixed order of housekeeping a workshop master (Meister) of the guard house, thieves' den or robber camp runs each time ai_EvaluateMeister visits its building: stock taking, supply planning, trade, staff, upgrades, upkeep purchases, worker training, and finally the duty specific to the trade. The order was read from the native call sequence of ai_CalcMeisterWache.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-meister-upkeep)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 9 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Upkeep pass of a service master (Wache, Diebe, Raeuber)](../../svg/ai/ai-meister-upkeep.svg)

```mermaid
stateDiagram-v2
    state "Waiting for the next pass" as s0
    state "Collect goods and resources" as s1
    state "Plan supplies and arm workers" as s2
    state "Trade pass" as s3
    state "Promote and hire" as s4
    state "Capacity upgrade" as s5
    state "Buy stall goods" as s6
    state "Train workers" as s7
    state "Trade specific duty" as s8
    [*] --> s0
    s0 --> s1: pass [has_store]
    s0 --> s4: pass
    s1 --> s2: next
    s2 --> s3: next
    s3 --> s4: next
    s4 --> s5: next
    s5 --> s6: next
    s6 --> s7: next
    s7 --> s8: next
    s8 --> s0: next
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for the next pass |  | initial | The master is not being evaluated. |  |
| Collect goods and resources |  | normal | The master lists what its workshop makes and needs (ai_ProductionGoodsPlans and the resource table are rebuilt from zero). | [Weapon and armor request list](ai-collect-goods-resources.md) |
| Plan supplies and arm workers |  | normal | The master makes sure his men get weapons and armor. ai_PlanMeisterSupplies decides what to stock, ai_ArmMeisterWorkers equips the men, and ai_MeisterCollectTrans gathers the carts. These three helpers are not covered by this machine and only their call order is recorded. |  |
| Trade pass |  | normal | Carts are loaded with surplus and sent to buy what is missing. | [AI Meister trade pass](ai-meister-trade.md) |
| Promote and hire |  | normal | At 07:00, 12:00 and 18:00 the master reviews its staff. | [Meister promotes and hires workers](ai-meister-worker-hiring.md) |
| Capacity upgrade |  | normal | The master tries to get more storage space for his building. gm_TryAutoUpgradeBuildingSlots runs first, then the master's own paid upgrade request for the store. | [Meister requests a capacity upgrade (Ausbau)](ai-ausbau-upgrade-request.md) |
| Buy stall goods |  | normal | At 07:00, 12:00 or 18:00 the master may pay for a repair of the building and buy one missing building extension; a finished purchase step blocks further ones until the next round. | [AI Meister building upkeep purchases](ai-buy-stall-goods.md) |
| Train workers |  | normal | Poorly trained idle workers are chosen once per round and up to two at a time are sent to train. | [Meister sends workers to training](ai-worker-training.md) |
| Trade specific duty |  | normal | What the workshop exists for. For the guard house (Wache) this is the patrol and attack choice; the thief and robber masters have their own duty code not covered by this machine. | [Duty choice of the guard master (Wache)](ai-wache-duty.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for the next pass | pass | `has_store` | Collect goods and resources | The building has a goods store (object 0x2a), so the economic part runs. |  | `gm_QueryEntities` `ai_CollectGoodsResources` | `0x00480354` |
| 1 | Waiting for the next pass | pass |  | Promote and hire | Without a goods store the economic part is skipped and the pass starts at the staff review. |  | `ai_ManageMeisterWorkers` | `0x0048039e` |
| 2 | Collect goods and resources | next |  | Plan supplies and arm workers | The pass moves on: plan supplies and arm workers. |  | `ai_PlanMeisterSupplies` `ai_ArmMeisterWorkers` `ai_MeisterCollectTrans` | `0x00480381` |
| 3 | Plan supplies and arm workers | next |  | Trade pass | The pass moves on: trade pass. |  | `ai_MeisterTrade` | `0x00480395` |
| 4 | Trade pass | next |  | Promote and hire | The pass moves on: promote and hire. |  | `ai_ManageMeisterWorkers` | `0x0048039e` |
| 5 | Promote and hire | next |  | Capacity upgrade | The pass moves on: capacity upgrade. |  | `gm_TryAutoUpgradeBuildingSlots` `ai_RequestAusbauUpgrade` | `0x004803ab` |
| 6 | Capacity upgrade | next |  | Buy stall goods | The pass moves on: buy stall goods. |  | `ai_BuyStallGoods` | `0x004803b9` |
| 7 | Buy stall goods | next |  | Train workers | The pass moves on: train workers. |  | `ai_FlagIdleWorkersForRecovery` `ai_DispatchWorkerRecovery` | `0x004803bf` |
| 8 | Train workers | next |  | Trade specific duty | The pass moves on: trade specific duty. |  |  | `0x004803f9` |
| 9 | Trade specific duty | next |  | Waiting for the next pass | The pass is over until the Meister evaluation visits the building again. |  |  | `0x00480c53` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `pass` | ai_CalcMeisterWache(meister) | ai_EvaluateMeister routes the building to its master routine. |
| `next` | next call | The routine proceeds to its next call. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_store` | input | bool | 1 |  | The building holds a goods store object (type 0x2a). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_CalcMeisterWache` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00480330` | [`ai_CalcMeisterWache.c`](../../../../src/Develop/DieGildeAddOn/game/ai_CalcMeisterWache.c) |

## Sub-machines

- [Duty choice of the guard master (Wache)](ai-wache-duty.md): After its housekeeping the master of a guard house decides, at most once in every third hour after 06:00, what its free men do: patrol the most crime ridden city quarter (action 0x43), inspect a business there (0x64), patrol the Umland outside the walls (0x65), or prepare an attack on a rival building (ai_CalcAngriff). At least half of the staff must be free.
- [Meister cart check latch (f_1b4 bit 0x80)](ai-meister-collect-trans-latch.md): Bit 0x80 of the Meister entity field +0x1b4 limits ai_MeisterCollectTrans to one cart check per odd game hour. In an odd hour with the bit clear the routine sets the bit, reports carts of the building that stand at a foreign building and may buy a new cart. In an even hour it only clears the bit.
- [Meister promotes and hires workers](ai-meister-worker-hiring.md): ai_ManageMeisterWorkers runs once at 07:00, 12:00 and 18:00 for each workshop master. It promotes (Befoerdern, action 0x32) employees of the workshop's worker role whose field +0x174 has reached 4, counts staff and open hiring actions, and posts a hiring action (kind 6) when the building has room, the budget covers the wage and a random test passes.
- [Meister requests a capacity upgrade (Ausbau)](ai-ausbau-upgrade-request.md): ai_RequestAusbauUpgrade lets a workshop master buy a capacity upgrade (log tag AI_kapazitaet) for a store of its building. It costs 12800 (0x3200) from the owner and from the master's AI budget and is allowed once per round: bit 8 of f_1c8 blocks further spending.
- [Meister sends workers to training](ai-worker-training.md): A workshop master decides once per round whether its idle workers should train. Two flagging routines mark them (bit 0x10 of the worker's f_1b4) when talents are weak, and ai_DispatchWorkerRecovery turns the marks of guards, thieves and robbers into training actions (Trainieren, kind 0x16), at most two at a time. Despite the 'recovery', 'food' and 'rest' names in the reconstruction, the bytes tested are talent levels that the action raises up to 252.

## Notes

- ai_CalcMeisterWache is SIZE_MISMATCH in GOLDTL (0x00480330). The call order 0x00480354 to 0x004803c5 was confirmed in the disassembly.
- ai_CalcMeisterDiebe (GOLDTL 0x004813b0, SIZE_MISMATCH) and ai_CalcMeisterRaeuber (0x004823c0, NEAR_MATCHING) show the same chain in their C bodies (ai_CalcMeisterDiebe.c:131 to 163, ai_CalcMeisterRaeuber.c:97 to 105). Their native bodies were only checked for the ai_CollectGoodsResources call site (see ai-collect-goods-resources). The thief master calls ai_FlagIdleWorkersForRecovery only when its building holds object 0x60 (ai_CalcMeisterDiebe.c:160).
- Workshop masters of producing trades use ai-master-production instead; the warehouse master (Lager) uses the choice described in ai-meister-trade.
