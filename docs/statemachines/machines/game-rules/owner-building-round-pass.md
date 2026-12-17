# Round pass over the buildings of one owner

Generated from [`data/game-rules/owner-building-round-pass.json`](../../data/game-rules/owner-building-round-pass.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md) / [Round change update](round-update.md)

Once per round the host runs gm_UpdateOwnerBuildings for every living character. It resets the counters of his buildings, lets them decay, hands ownerless ones to the city, pays the wages of the workers, shifts their mood and sends unhappy workers into quitting or stealing, and finally empties the cash boxes into his purse.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/owner-building-round-pass)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 12 | 33 |  |

Reviewed: a second reader compared every transition with the code.

![Round pass over the buildings of one owner](../../svg/game-rules/owner-building-round-pass.svg)

```mermaid
stateDiagram-v2
    state "Waiting for an owner" as s0
    state "Going through the buildings" as s1
    state "Yearly upkeep by category" as s2
    state "Who owns it now?" as s3
    state "Does it decay?" as s4
    state "Going through the businesses" as s5
    state "Residence or own staff?" as s6
    state "Paying the workers" as s7
    state "Is the worker fed up?" as s8
    state "Does the skill suffer?" as s9
    state "Emptying cash boxes" as s10
    state "Owner settled" as s11
    [*] --> s0
    s0 --> s1: owner
    s11 --> s1: owner
    s1 --> s2: building
    s2 --> s3: [category == 4 || category == 0x10 || category =…]
    s2 --> s3: [category == 5 && npc_poor]
    s2 --> s3: [category == 5]
    s2 --> s3: [(category == 0xb || category == 0xc || category…]
    s2 --> s3: [(category == 0xb || category == 0xc || category…]
    s2 --> s3: [category == 0x1d]
    s2 --> s3
    s3 --> s4: [owner_gone && category != 0xb && category != 0x…]
    s3 --> s4: [owner_gone]
    s3 --> s4: [city_slot]
    s3 --> s4
    s4 --> s1: [wear_roll ＞ 30 && can_wear]
    s4 --> s1
    s1 --> s5: scan-end
    s5 --> s6: business
    s6 --> s5: [category == 0x1e]
    s6 --> s7
    s7 --> s8: worker
    s8 --> s9: [relation + mood ＜ -26 && -leave_roll ＜ relation…]
    s8 --> s9: [relation + mood ＜ -26 && -leave_roll ＜ relation…]
    s8 --> s9: [relation + mood ＜ -26]
    s8 --> s7
    s9 --> s7: [skilled]
    s9 --> s7
    s7 --> s7: helper
    s7 --> s5: scan-end
    s5 --> s10: scan-end
    s10 --> s10: cash-box [box_money ＞ 0]
    s10 --> s10: cash-box
    s10 --> s11: scan-end
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for an owner |  | initial | The pass for this character has not started. |  |
| Going through the buildings |  | normal | Every building of the owner is visited once. Its three round counters and its status bits 0x3800 are cleared. |  |
| Yearly upkeep by category |  | choice | What a building needs at the turn of the year depends on its category. |  |
| Who owns it now? |  | choice | City property is put up for sale, and the estate of a vanished owner falls to the city. |  |
| Does it decay? |  | choice | Most buildings lose some condition in about two of three years. |  |
| Going through the businesses |  | normal | The buildings with workers are visited to settle wages. |  |
| Residence or own staff? |  | choice | A residence (category 0x1e: Country Seat, Castle, Magnificent Palace) settles with the person ahm_GetWorkshopOwner returns, all others pay workers. |  |
| Paying the workers |  | normal | The worker slots of one business are paid one after the other. Workers without a figure in the scene get one again. |  |
| Is the worker fed up? |  | choice | A worker whose relation to the owner falls below -26 may quit or steal. |  |
| Does the skill suffer? |  | choice | An unhappy worker in a skilled role lets his skills slip. |  |
| Emptying cash boxes |  | normal | Money that customers left in the buildings is collected for the owner. |  |
| Owner settled |  | normal | All commands of this owner are queued; the round update goes on with the next character. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for an owner | owner |  | Going through the buildings | The yearly pass for this character starts. |  |  | `0x005422c0` |
| 1 | Owner settled | owner |  | Going through the buildings | The yearly pass for the next character starts. |  |  | `0x005422c0` |
| 2 | Going through the buildings | building |  | Yearly upkeep by category | The round counters of the building are cleared and the category decides what comes next. | `condition_loss = 0` | `cm_RequestChangeBits` | `0x0054233b` |
| 3 | Yearly upkeep by category | automatic | `category == 4 \|\| category == 0x10 \|\| category == 0x13` | Who owns it now? | Each stored object 0xca loses twice the protection level of its linked building from byte +0x37. At 5 or less it is removed; without a linked building it is freed. |  | `gm_QueryEntities` `cm_SendRemoveLinkedObject` `gm_SearchTable67` `gm_GetBuildingProtLevel` `cm_RequestFreeEntity` | `0x00542515` |
| 4 | Yearly upkeep by category | automatic | `category == 5 && npc_poor` | Who owns it now? | Three counters of the house are cleared and a poor computer owner receives prototype byte +0x247 times 16000 from the bank, so his house can go on. |  | `cm_SendSetAttribute` `cm_RequestMoveCredits` | `0x0054241b` |
| 5 | Yearly upkeep by category | automatic | `category == 5` | Who owns it now? | Three counters of the house are cleared; players and wealthy owners get no money. |  | `cm_SendSetAttribute` | `0x005423a3` |
| 6 | Yearly upkeep by category | automatic | `(category == 0xb \|\| category == 0xc \|\| category == 0xd) && city_owned && keeper == 0` | Who owns it now? | A city service building without a manager gets one assigned. |  | `gm_FindBuildingOwner` `cm_RequestAssignWorker` | `0x00542491` |
| 7 | Yearly upkeep by category | automatic | `(category == 0xb \|\| category == 0xc \|\| category == 0xd) && city_owned && keeper == 1` | Who owns it now? | The manager of a city service building gets bit 0 of +0x1b4 set again, so the city building is always run by its master (see character-script-flag). |  | `gm_FindBuildingOwner` `cm_RequestChangeAttribute` | `0x005424f7` |
| 8 | Yearly upkeep by category | automatic | `category == 0x1d` | Who owns it now? | The plots of the graveyard are brought up to date. |  | `gv_UpdateGraveyardPlots` | `0x0054243d` |
| 9 | Yearly upkeep by category | automatic |  | Who owns it now? | This kind of building needs no yearly upkeep. |  |  | `0x005425bc` |
| 10 | Who owns it now? | automatic | `owner_gone && category != 0xb && category != 0xc && category != 0xd` | Does it decay? | The owner no longer exists: the city takes the building, offers it for sale at its value (action 0x1b, HE_GEB_VERKAUFEN) and dismisses everyone who works there (action 0x31, HE_ENTLASSEN). | `sent_action = 0x31` | `cm_SendSetGebBesitzer` `gm_CalculateGebaeudeValue` `cm_SendCopyEntityData` | `0x005426b3` |
| 11 | Who owns it now? | automatic | `owner_gone` | Does it decay? | A service building of a vanished owner goes to the city without a sale. |  | `cm_SendSetGebBesitzer` | `0x005426b3` |
| 12 | Who owns it now? | automatic | `city_slot` | Does it decay? | A building that belongs to the city is offered for sale at its value. | `sent_action = 0x1b` | `gm_CalculateGebaeudeValue` `cm_SendCopyEntityData` | `0x00542668` |
| 13 | Who owns it now? | automatic |  | Does it decay? | The building stays with its owner. |  |  | `0x005427b5` |
| 14 | Does it decay? | automatic | `wear_roll > 30 && can_wear` | Going through the buildings | The building loses 2 to 4 points of condition (the machine uses 2). | `condition_loss = 2` | `gm_AdjustGebaeudeCondition` | `0x005427f8` |
| 15 | Does it decay? | automatic |  | Going through the buildings | The building came through the year undamaged. |  |  | `0x00542801` |
| 16 | Going through the buildings | scan-end |  | Going through the businesses | All buildings are maintained; next come the wages. |  | `gm_StartFilteredEntitySearch` | `0x00542862` |
| 17 | Going through the businesses | business |  | Residence or own staff? | The next business is settled. |  |  | `0x005428b6` |
| 18 | Residence or own staff? | automatic | `category == 0x1e` | Going through the businesses | The residence pays the person ahm_GetWorkshopOwner returns an amount from ahm_CalcWorkshopOutputScore. ui-d2-alchemy-order hires an alchemist for the same building class. |  | `ahm_GetWorkshopOwner` `ahm_CalcWorkshopOutputScore` `cm_RequestTransferCurrencyNoKill` | `0x005428e9` |
| 19 | Residence or own staff? | automatic |  | Paying the workers | The worker slots of the business are collected for the pay round. |  | `gm_CollectBuildingObjectSlots` | `0x00542905` |
| 20 | Paying the workers | worker |  | Is the worker fed up? | The worker gets his base wage times the wage setting. Pay below 100 percent lowers his opinion of the owner by a third of the gap, pay above raises it; an easy work pace adds one point and a hard pace costs one. | `mood = wage < 100 && relation > -120 ? -max((100 - wage) / 3, 1) : (wage > 100 && relation < 100 ? max((wage - 100) / 3, 1) : 0)`<br>`mood += intensity < 100 && relation > -120 ? 1 : (intensity > 100 && relation < 100 ? -1 : 0)` | `gm_GetTypeWageBase` `init_SpawnBuildingCharacter` `cm_RequestTransferCurrencyNoKill` `gm_GetEntityRelation` `cm_RequestCopyEntityData` `cm_RequestChangeAttribute` | `0x00542a3e` |
| 21 | Is the worker fed up? | automatic | `relation + mood < -26 && -leave_roll < relation + mood && quit_roll > 50` | Does the skill suffer? | The worker has had enough and will quit in 4 to 9 hours. | `sent_action = 0x33` | `gm_AddTime` `cm_SendCopyEntityData` | `0x00542c88` |
| 22 | Is the worker fed up? | automatic | `relation + mood < -26 && -leave_roll < relation + mood` | Does the skill suffer? | The worker will steal from the business in 4 to 9 hours. | `sent_action = 0x34` | `gm_AddTime` `cm_SendCopyEntityData` | `0x00542d28` |
| 23 | Is the worker fed up? | automatic | `relation + mood < -26` | Does the skill suffer? | The worker is angry but does nothing this round. |  |  | `0x00542bd5` |
| 24 | Is the worker fed up? | automatic |  | Paying the workers | The worker is content enough to carry on. |  |  | `0x00542bbc` |
| 25 | Does the skill suffer? | automatic | `skilled` | Paying the workers | Skills +0x82 and +0x83 of the angry worker drop by a tenth, each only if it is above 42. |  | `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` | `0x00542d6d` |
| 26 | Does the skill suffer? | automatic |  | Paying the workers | The role of the worker has no skill to lose. |  |  | `0x00542d62` |
| 27 | Paying the workers | helper |  | Paying the workers | A person of the third slot group (works here but holds neither of the building type's two worker roles) is paid the same way, but his mood does not change. |  | `gm_GetTypeWageBase` `cm_RequestTransferCurrencyNoKill` `cm_RequestChangeAttribute` | `0x00542edc` |
| 28 | Paying the workers | scan-end |  | Going through the businesses | Everyone in this business is paid. |  |  | `0x00542f17` |
| 29 | Going through the businesses | scan-end |  | Emptying cash boxes | All wages are paid; now the takings are collected. |  | `cm_StepCommandQueue` `gm_StartFilteredEntitySearch` | `0x00542f49` |
| 30 | Emptying cash boxes | cash-box | `box_money > 0` | Emptying cash boxes | The money lying in the cash objects of the building goes to the owner. | `collected += box_money` | `gm_CalcBuildingRoundBalance` `gm_SumQueryEntryValues` `cm_RequestMoveCredits` | `0x00542fdb` |
| 31 | Emptying cash boxes | cash-box |  | Emptying cash boxes | The cash objects of this building are empty. |  | `gm_CalcBuildingRoundBalance` | `0x0054304c` |
| 32 | Emptying cash boxes | scan-end |  | Owner settled | The owner has the takings of all his buildings in his purse. His pass is finished. |  |  | `0x00543075` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `owner` | gm_UpdateOwnerBuildings(slot) | The round update reaches a living character. |
| `building` | Next building of the owner | The scan over the 256 building records finds one that belongs to him. |
| `business` | Next business of the owner | The scan for buildings with workers (search type 6) finds one that belongs to him. |
| `worker` | Next worker slot filled | One of the two groups of 12 worker slots holds a person. |
| `helper` | Next helper slot filled | One of the 12 slots of the third group holds a person. |
| `cash-box` | Next building with a balance | The scan of the buildings of the owner finds one with a round balance. |
| `scan-end` | Scan finished | The current loop has no further entry. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `category` | input | int | 1 | 4 = thieves (Thieves' Guild, Hide-Out, Smugglers' Hole): object protection decays, 5 = banks (Money Lender, Money Exchange, Banking House): owner credit top up, 11 = Woodland Area: city service building, 12 = Quarry: city service building, 13 = Mine: city service building, 16 = Robber Baron's Fortress: object protection decays, 19 = town watch (Guard House, Town Watch, Garrison): object protection decays, 29 = graveyard (Graveyard, God's Acre, Churchyard), 30 = residence (Country Seat, Castle, Magnificent Palace): pays its workshop owner | Category of the building type, first byte of the Gebaeude prototype. |
| `npc_poor` | input | bool | 0 |  | The owner is not a player (kind byte is neither 6 nor 7) and gm_AccumulateTyped2 values him below 160000. |
| `city_owned` | input | bool | 0 |  | The owner of the building is the city. |
| `keeper` | input | int | 2 | 0 = none assigned, 1 = assigned, bit 0 of +0x1b4 clear (master stays out of the business), 2 = assigned and bit 0 set (master runs the business, see character-script-flag) | Manager of a city service building. |
| `city_slot` | input | bool | 0 |  | Building field +0x25 names the city, mask 3 of the status word +0x5a is clear and the category is not 1, 3, 6, 0xa to 0xd, 0xf or 0x17 to 0x1c. |
| `owner_gone` | input | bool | 0 |  | The owner record has kind 0xd or 0, or its id is -1. |
| `can_wear` | input | bool | 1 |  | The category can decay (not 0xa, 0xb, 0xc, 0xd or 0x10) and mask 1 of the status word +0x5a is clear. |
| `wear_roll` | input | int | 50 | 0..99 | gm_RandomMod(100). Above 30 the building decays. |
| `wage` | input | int | 100 | 0..300 | Wage setting of the building in percent (+0x3d). |
| `intensity` | input | int | 100 | 0..300 | Work intensity setting of the building in percent (+0x41). |
| `relation` | input | int | 0 | -128..127 | Relation between owner and worker before this round, gm_GetEntityRelation. |
| `leave_roll` | input | int | 40 | 0..73 | gm_RandomMod(0x4a). |
| `quit_roll` | input | int | 60 | 0..99 | gm_RandomMod(100). Above 50 the worker quits, else he steals. |
| `skilled` | input | bool | 0 |  | The role byte +0x165 of the worker is 1, 2, 0xf, 0x10, 0x13 or 0x14. |
| `box_money` | input | int | 0 | 0..1000000 | Money in the cash objects 0xe8 (Donation Box) and 0xf0 (Chancel) of the building. |
| `mood` | internal | int | 0 |  | Change of the relation worked out for the current worker. |
| `condition_loss` | output | int | 0 |  | Condition points lost by the current building, 2 to 4. |
| `sent_action` | output | int | 0 | 27 = 0x1b building for sale, 49 = 0x31 dismissal, 51 = 0x33 worker quits, 52 = 0x34 worker steals | Kind of the last action queued. |
| `collected` | output | int | 0 |  | Money moved from cash boxes to the owner. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateOwnerBuildings` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005422c0` | [`gm_UpdateOwnerBuildings.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateOwnerBuildings.c) |

## Notes

- gm_UpdateOwnerBuildings is SIZE_MISMATCH in every edition. The GoldTL native code (0x005422c0, 3510 bytes) was read in full and agrees with the C body. The skill limit 42 is the float at 0x00665368.
- Quirk in native and C: the intensity term divides the gap by 5 with the sign reversed, so the limit to at least 1 always applies and the term is never larger than one point.
- Quirk in native and C: the quit test is -rand(74) < relation, so the chance to quit or steal falls as the relation gets worse and is zero at -73 or below.
- An ownerless building of the city can get both steps of the ownership test; the machine shows the stronger one.
- Workers of kind 0x14 in the first two slot groups are not paid, but their wage is still stored at +0x19c and their mood still changes.
- gm_CollectBuildingObjectSlots (GoldTL 0x00505d00, RELOC) sorts the persons whose workplace +0x16c is the building by role byte +0x165: the first slot group holds the role named at prototype byte +0x22f, the second the role at +0x230, a person whose profession +0x164 matches prototype byte +0x223 or +0x224 is the master (special slot), and everyone else lands in the third group (gm_CollectBuildingObjectSlots.c:57-75). The role values are jobs (name text 0x20d + job, read from the game's text data); the skilled roles are 1 Journeyman Thief, 2 Apprentice Thief, 0xf Companion, 0x10 Apprentice Robber, 0x13 Mercenary and 0x14 Town Bailiff, the workers of the thieves, Robber Baron's Fortress and town watch buildings. Building class names are from A_Geb.dat (first byte, name text type * 14 + 0x48e). The command queue is stepped with a 20 ms pause when more than 32 commands have piled up, checked once after the business scan and after each building of the cash scan; the building and business scans never step it.
