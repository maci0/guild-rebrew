# Market availability refresh (gm_ObjectsAvailble)

Generated from [`data/game-core/gm-market-availability-refresh.json`](../../data/game-core/gm-market-availability-refresh.json). Do not edit.

[Atlas](../../README.md) / [game-core](README.md) / [All systems of the game](../app/game-systems.md) / [World records overview](game-core-overview.md)

Recomputes which of the 85 market slots of the active town are available. A slot is available when some building's production room holds the slot's product, or when it is one of the four ingredients of a product found that way (one level only, ingredients of ingredients are not marked). Missing product objects are then created in the market stalls and the stall counters are refreshed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gm-market-availability-refresh)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 8 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Market availability refresh (gm_ObjectsAvailble)](../../svg/game-core/gm-market-availability-refresh.svg)

```mermaid
stateDiagram-v2
    state "Find market building" as s0
    state "Check town index" as s1
    state "Clear slot flags" as s2
    state "Mark produced items" as s3
    state "Create missing stall goods" as s4
    state "Refresh stall counters" as s5
    state "Finished" as s6
    state "Returned early" as s7
    [*] --> s0
    s0 --> s7: step [!market_found]
    s0 --> s1: step
    s1 --> s7: step [!is_active_town]
    s1 --> s2: step
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s5: step
    s5 --> s6: step
    s6 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Find market building |  | initial | Result is stored in g_active_player_count (a misnamed global that holds the market building pointer). |  |
| Check town index |  | normal | Only the town the game currently simulates has live buildings, so other towns are not refreshed. |  |
| Clear slot flags |  | normal | Slot dword +4 = 0 for all 0x55 slots. |  |
| Mark produced items |  | normal | For every building whose category is not 0xa: find its 0xff container, and for each market slot whose product id is in that container set the flag. Also set the flag of every slot whose product equals one of the four ingredient ids (prototype +0x2e) of that product. |  |
| Create missing stall goods |  | normal | For each slot: find the stall object named by slot +0x3c in the market building, then its 0xff container. When the slot is flagged and the product is absent, gm_AllocObjekt(container, product, 1). |  |
| Refresh stall counters |  | normal | For stall types 0x92..0x97 and 0x2db: count the objects in the stall's 0xff container and store the count in byte +0x1c of the stall's kind 0x11 child when it differs. |  |
| Finished |  | final | The market offers exactly what the town can currently produce. |  |
| Returned early |  | final | Nothing was changed: the town has no market or is not the active one. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Find market building | step | `!market_found` | Returned early | Servers log 'gm_ObjectsAvailble(): Kein Markt'. |  |  | `gm_ObjectsAvailble:25` |
| 1 | Find market building | step |  | Check town index | The town's market building was found. |  | `gm_StartFilteredEntitySearch` | `gm_ObjectsAvailble:24` |
| 2 | Check town index | step | `!is_active_town` | Returned early | The request is for another town, so nothing happens. |  |  | `gm_ObjectsAvailble:33` |
| 3 | Check town index | step |  | Clear slot flags | The request is for the active town. |  |  | `gm_ObjectsAvailble:36` |
| 4 | Clear slot flags | step |  | Mark produced items | Every product starts as unavailable. |  |  | `gm_ObjectsAvailble:40` |
| 5 | Mark produced items | step |  | Create missing stall goods | Products that some workshop in town can make, and their ingredients, are now marked available. |  | `gm_StartFilteredEntitySearch` `gm_QueryEntities` `gm_FindNextFilteredEntity` | `gm_ObjectsAvailble:68` |
| 6 | Create missing stall goods | step |  | Refresh stall counters | Each market stall now holds one unit of every available product it sells. |  | `gm_QueryEntities` `gm_AllocObjekt` | `gm_ObjectsAvailble:94` |
| 7 | Refresh stall counters | step |  | Finished | Each stall knows how many different goods it offers. | `done = 1` | `gm_QueryEntities` `gm_NextEntityQueryMatch` | `gm_ObjectsAvailble:112` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | next step | One step of the routine. The code runs all steps in one call, the event only lets the simulator walk them. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `market_found` | input | bool | 1 |  | A building with prototype category 0xa exists. |
| `is_active_town` | input | bool | 1 |  | The town argument equals gm_ActiveTownIndex. |
| `done` | output | bool | 0 |  | The refresh ran to the end. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_ObjectsAvailble` | C source | RELOC | SERVER `0x10015f70` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |
| `gm_ObjectsAvailble` | C source | RELOC | GOLD `0x004ff190` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Notes

- Addresses: GOLD 0x004ff190, GOLDDE 0x004ff190, GOLDTL 0x00501d20, GOLDDETL 0x004ed360, SERVER 0x10015f70 and SERVERDE 0x10014830.
- In the stocking pass the 0xff container of a found stall is used without a null test (gm_ObjectsAvailble:79).
- The per slot flag at +4 is also read by gm_AllocRaum when it fills a new market stall (gm_AllocRaum:107).
