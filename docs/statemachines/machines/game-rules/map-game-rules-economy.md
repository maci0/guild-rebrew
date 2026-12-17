# Buildings, goods and the market

Generated from [`data/game-rules/map-game-rules-economy.json`](../../data/game-rules/map-game-rules-economy.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md)

Buildings, goods and the market: the 6 machines of this part of the game and what activates them. A building, its stock or a price is updated, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-game-rules-economy)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 7 | 12 |  |

![Buildings, goods and the market](../../svg/game-rules/map-game-rules-economy.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Rules waiting" as s0
    state "AI building slot upgrade" as s1
    state "Foreign town goods availability" as s2
    state "Gebaeude visit" as s3
    state "Object query filter setup" as s4
    state "Production share adjust" as s5
    state "Workshop chimney smoke" as s6
    [*] --> s0
    s0 --> s1: to-ai-slot-upgrade
    s1 --> s0: done
    s0 --> s2: to-market-foreign-slot
    s2 --> s0: done
    s0 --> s3: to-gebaeude-visit
    s3 --> s0: done
    s0 --> s4: to-object-query-setup
    s4 --> s0: done
    s0 --> s5: to-production-share-adjust
    s5 --> s0: done
    s0 --> s6: to-building-smoke-effect
    s6 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Rules waiting |  | initial | No rule is being applied. The world waits for a tick, a round end or an order. |  |
| AI building slot upgrade |  | normal | gm_TryAutoUpgradeBuildingSlots lets a computer dynasty enlarge its residence at most once per round: if a roll succeeds, the home still has room for more slots and the spending budget is at least 24000, it starts an extension action, pays 8000 and tells the home owner. | [AI building slot upgrade](ai-slot-upgrade.md) |
| Foreign town goods availability |  | normal | For towns other than the active one, each of the 85 goods slots of the market table has a byte counter that decides whether the good is on offer there. | [Foreign town goods availability](market-foreign-slot.md) |
| Gebaeude visit |  | normal | gm_RunGebaeudeVisit takes the player inside a building: it checks entry, plays the door sound, then loops over rooms, loading each interior scene and running the room menu until the player leaves, and finally restores the city view. | [Gebaeude (building) visit](gebaeude-visit.md) |
| Object query filter setup |  | normal | gm_QueryEntities starts a search through an object list (inventory, room contents, the global instance table). Its variable arguments are filter opcodes that set the global query filters; the search itself is then stepped with gm_NextEntityQueryMatch. | [Object query filter setup](object-query-setup.md) |
| Production share adjust |  | normal | gm_AdjustProductionShare sets the percentage of a workshop's capacity given to one product, as chosen on a slider of the production settings dialog. | [Production share adjust](production-share-adjust.md) |
| Workshop chimney smoke |  | normal | A building smokes while someone works in it. gm_UpdateBuildingSmokeEffect starts the script effekte\Schornstein_dunkel.esc at the chimney marker when a worker of the building is in work state 4 during opening hours, and stops it when nobody works. | [Workshop chimney smoke](building-smoke-effect.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Rules waiting | to-ai-slot-upgrade |  | AI building slot upgrade | A building, its stock or a price is updated. |  |  |  |
| 1 | AI building slot upgrade | done |  | Rules waiting | AI building slot upgrade has finished its step and control returns to the caller. |  |  |  |
| 2 | Rules waiting | to-market-foreign-slot |  | Foreign town goods availability | A building, its stock or a price is updated. |  |  |  |
| 3 | Foreign town goods availability | done |  | Rules waiting | Foreign town goods availability has finished its step and control returns to the caller. |  |  |  |
| 4 | Rules waiting | to-gebaeude-visit |  | Gebaeude visit | A building, its stock or a price is updated. |  |  |  |
| 5 | Gebaeude visit | done |  | Rules waiting | Gebaeude visit has finished its step and control returns to the caller. |  |  |  |
| 6 | Rules waiting | to-object-query-setup |  | Object query filter setup | A building, its stock or a price is updated. |  |  |  |
| 7 | Object query filter setup | done |  | Rules waiting | Object query filter setup has finished its step and control returns to the caller. |  |  |  |
| 8 | Rules waiting | to-production-share-adjust |  | Production share adjust | A building, its stock or a price is updated. |  |  |  |
| 9 | Production share adjust | done |  | Rules waiting | Production share adjust has finished its step and control returns to the caller. |  |  |  |
| 10 | Rules waiting | to-building-smoke-effect |  | Workshop chimney smoke | A building, its stock or a price is updated. |  |  |  |
| 11 | Workshop chimney smoke | done |  | Rules waiting | Workshop chimney smoke has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-ai-slot-upgrade` | AI building slot upgrade | A building, its stock or a price is updated: AI building slot upgrade. |
| `to-market-foreign-slot` | Foreign town goods availability | A building, its stock or a price is updated: Foreign town goods availability. |
| `to-gebaeude-visit` | Gebaeude visit | A building, its stock or a price is updated: Gebaeude (building) visit. |
| `to-object-query-setup` | Object query filter setup | A building, its stock or a price is updated: Object query filter setup. |
| `to-production-share-adjust` | Production share adjust | A building, its stock or a price is updated: Production share adjust. |
| `to-building-smoke-effect` | Workshop chimney smoke | A building, its stock or a price is updated: Workshop chimney smoke. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_TryAutoUpgradeBuildingSlots` | C source | RELOC | GOLDTL `0x00487970` | [`gm_TryAutoUpgradeBuildingSlots.c`](../../../../src/Develop/DieGildeAddOn/game/gm_TryAutoUpgradeBuildingSlots.c) |
| `gm_UpdateMarketStockSlots` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005017a0` | [`gm_UpdateMarketStockSlots.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateMarketStockSlots.c) |
| `gm_RunGebaeudeVisit` | C source | RELOC | GOLDTL `0x005a76b0` | [`gm_RunGebaeudeVisit.c`](../../../../src/Develop/DieGildeAddOn/game/gm_RunGebaeudeVisit.c) |
| `gm_QueryEntities` | C source | RELOC | GOLDTL `0x00502cd0` | [`gm_QueryEntities.c`](../../../../src/Develop/DieGildeAddOn/game/gm_QueryEntities.c) |
| `gm_AdjustProductionShare` | C source | RELOC | GOLDTL `0x005b1ce0` | [`gm_AdjustProductionShare.c`](../../../../src/Develop/DieGildeAddOn/game/gm_AdjustProductionShare.c) |
| `gm_UpdateBuildingSmokeEffect` | C source | RELOC | GOLDTL `0x0052db70` | [`gm_UpdateBuildingSmokeEffect.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateBuildingSmokeEffect.c) |

## Sub-machines

- [AI building slot upgrade](ai-slot-upgrade.md): gm_TryAutoUpgradeBuildingSlots lets a computer dynasty enlarge its residence at most once per round: if a roll succeeds, the home still has room for more slots and the spending budget is at least 24000, it starts an extension action, pays 8000 and tells the home owner.
- [Foreign town goods availability](market-foreign-slot.md): For towns other than the active one, each of the 85 goods slots of the market table has a byte counter that decides whether the good is on offer there. Every market update adds 24 to 31 to the counter with byte wrap around; the good is offered while the counter is at most 0x80.
- [Gebaeude (building) visit](gebaeude-visit.md): gm_RunGebaeudeVisit takes the player inside a building: it checks entry, plays the door sound, then loops over rooms, loading each interior scene and running the room menu until the player leaves, and finally restores the city view.
- [Object query filter setup](object-query-setup.md): gm_QueryEntities starts a search through an object list (inventory, room contents, the global instance table). Its variable arguments are filter opcodes that set the global query filters; the search itself is then stepped with gm_NextEntityQueryMatch.
- [Production share adjust](production-share-adjust.md): gm_AdjustProductionShare sets the percentage of a workshop's capacity given to one product, as chosen on a slider of the production settings dialog. The difference is taken from or given to the other unlocked products one point at a time, round robin from a cursor that is kept between calls.
- [Workshop chimney smoke](building-smoke-effect.md): A building smokes while someone works in it. gm_UpdateBuildingSmokeEffect starts the script effekte\Schornstein_dunkel.esc at the chimney marker when a worker of the building is in work state 4 during opening hours, and stops it when nobody works.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
