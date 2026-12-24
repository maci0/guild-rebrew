# Round change update

Generated from [`data/game-rules/round-update.json`](../../data/game-rules/round-update.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md)

gm_RunRoundUpdate runs once when a round (game year turn) ends: it clears the per round flags of all 768 characters, shows the round start form, and on the host runs the yearly passes (buildings, ageing, taxes, offices, titles, economy, disasters, immigrants) before the next round begins.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/round-update)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 17 | 21 |  |

Reviewed: a second reader compared every transition with the code.

![Round change update](../../svg/game-rules/round-update.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Round running" as s0
    state "Per round reset" as s1
    state "Copy protection roll" as s2
    state "Insert disc prompt" as s3
    state "Town prices and plants" as s4
    state "Pending cutscenes and round form" as s5
    state "Host or client?" as s6
    state "Building pass for every owner" as s7
    state "Ageing and kinship" as s8
    state "Advance round counters" as s9
    state "Advance round counters on a client" as s10
    state "Remaining yearly passes on the host" as s11
    state "Disaster scheduler" as s12
    state "Immigrants and sync" as s13
    state "Wrap up" as s14
    state "End of game scroll" as s15
    state "Game loop ends" as s16
    [*] --> s0
    s0 --> s1: round-end
    s1 --> s2
    s2 --> s3: [!multiplayer && disc_roll ＞ 6 && !disc_ok]
    s2 --> s5
    s3 --> s16: box-closed [!retry]
    s3 --> s5: box-closed [disc_ok]
    s3 --> s3: box-closed
    s4 --> s6
    s5 --> s4
    s7 --> s8
    s8 --> s9
    s9 --> s11
    s6 --> s7: [is_host]
    s6 --> s10
    s10 --> s14
    s11 --> s12
    s12 --> s13
    s13 --> s14
    s14 --> s15: [show_ui && game_won && !multiplayer]
    s14 --> s0
    s15 --> s16: scroll-closed
    s16 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Round running |  | initial | Normal play. The round change has not started. |  |
| Per round reset |  | normal | Building grid statistics are refreshed, every character gets its stat text reformatted and its once per round latches cleared, and the local player slot is found again. | [Per round character flag reset](round-entity-flag-reset.md) |
| Copy protection roll |  | choice | In single player the game checks for the original disc in roughly three of ten rounds. |  |
| Insert disc prompt |  | normal | A modal box (text 0x79) asks for the game disc and is shown again every second until the disc is found. |  |
| Town prices and plants |  | normal | Farm plants grow a stage and the goods prices of every town follow the price curves of the year. | [Yearly town price update](town-season-price-update.md) |
| Pending cutscenes and round form |  | normal | Event slots are reset, queued cutscenes play, deal and action point events tick, and the form Runden\Spielerrunde_Beginn_NEU announces the new round with the date. |  |
| Host or client? |  | choice | Only the machine that owns the simulation may run the yearly passes; a network client just advances its counters. |  |
| Building pass for every owner |  | normal | For each living character: upkeep of the buildings he owns, wages for his workers, worker mood and the emptying of cash boxes. | [Round pass over the buildings of one owner](owner-building-round-pass.md) |
| Ageing and kinship |  | normal | All characters grow a year older, newborns become children, and the kinship statistics are rebuilt. | [Character kind changes](entity-kind-lifecycle.md) |
| Advance round counters |  | normal | Statistic histories move on by one year, tax slots are recomputed and the per round building counters are cleared (mode 3 on the host). | [Round counters advance](round-counters-advance.md) |
| Advance round counters on a client |  | normal | A network client runs the same counter step in mode 2; everything else arrives from the host. | [Round counters advance](round-counters-advance.md) |
| Remaining yearly passes on the host |  | normal | Subsidies, taxes, offices, daily action upkeep, titles, NPC plans and economy run in a fixed order, with the command queue stepped between them. |  |
| Disaster scheduler |  | normal | The random disaster state is created on first use, otherwise stepped once per round. | [Random disaster scheduler](disaster-scheduler.md) |
| Immigrants and sync |  | normal | New citizens arrive, all character records are pushed to the clients and vacant office candidates are refilled. |  |
| Wrap up |  | choice | The per round counter at character +0x1e8 is cleared for everyone, then the end of game scroll or the history scroll may be shown. |  |
| End of game scroll |  | normal | A parchment with the final text 0x1ba0 and a fanfare is shown until the player closes it; then the outro movie plays. |  |
| Game loop ends |  | final | The game is over for the player and returns to the menu. main_ExitGameLoopFlag is set. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Round running | round-end |  | Per round reset | The round is over; the reset loop walks all 768 character slots. |  | `gm_UpdateBuildingGridStats` `srv_FormatStatEntity` `he_DispatchFlaggedEvents` | `gm_RunRoundUpdate.c:109` |
| 1 | Per round reset | automatic |  | Copy protection roll | Flagged events are dispatched and the disc check decides how to go on. |  |  | `gm_RunRoundUpdate.c:121` |
| 2 | Copy protection roll | automatic | `!multiplayer && disc_roll > 6 && !disc_ok` | Insert disc prompt | The disc is missing, so the player is asked to insert it. |  | `CheckGameDisc` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `gm_RunRoundUpdate.c:123` |
| 3 | Copy protection roll | automatic |  | Pending cutscenes and round form | No check this round, or the disc is present. In a network game the machines wait for each other first (sync 0x24087). The round start form is shown only when the round forms may be shown. |  | `sv_WaitForNetworkSync` `cut_ResetEventSlots` `cut_RunPendingCutscenes` `d2_ClearSurface` `d2_SetBackdropResource` `he_TickEventDeals` `he_TickApEvents` `d2_LoadForm` `io_AppendText` `gm_PackGameTime` `d2_DestroyForm` | `gm_RunRoundUpdate.c:142` |
| 4 | Insert disc prompt | box-closed | `!retry` | Game loop ends | The player cancelled the prompt and the game quits to the menu. | `exit_game = 1` | `main_ExitToFrameHandler` | `gm_RunRoundUpdate.c:129` |
| 5 | Insert disc prompt | box-closed | `disc_ok` | Pending cutscenes and round form | The disc was found on the retry. |  |  | `gm_RunRoundUpdate.c:135` |
| 6 | Insert disc prompt | box-closed |  | Insert disc prompt | Still no disc: wait one second and ask again. |  |  | `gm_RunRoundUpdate.c:134` |
| 7 | Town prices and plants | automatic |  | Host or client? | A sample of the city figures is stored for the history charts. |  | `gm_PushCityHistorySample` | `gm_RunRoundUpdate.c:198` |
| 8 | Pending cutscenes and round form | automatic |  | Town prices and plants | The year turns on the farms and in the markets. Fields of every farm (building type 0x1e) grow one stage, category 7 buildings get their field +0x69 cleared, and town prices follow the season. |  | `gm_StartFilteredEntitySearch` `init_AllocateGebaeudeSceneSlot` `d3_SelectSceneContext` `d3_InitUniverse` `plt_UpdatePlantStages` `d3_DeinitUniverse` `gm_FindNextFilteredEntity` `gm_UpdateAllTownSeasonPrices` | `gm_RunRoundUpdate.c:173` |
| 9 | Building pass for every owner | automatic |  | Ageing and kinship | All owners are settled; now the characters themselves are updated. |  | `gm_UpdateActiveEntities` `gm_RefreshEntityChainStats` | `gm_RunRoundUpdate.c:213` |
| 10 | Ageing and kinship | automatic |  | Advance round counters | The yearly statistics are closed after ageing is done. |  | `gm_AdvanceRoundCounters` | `gm_RunRoundUpdate.c:219` |
| 11 | Advance round counters | automatic |  | Remaining yearly passes on the host | With the counters advanced, money, offices and titles are settled. |  | `gm_UpdateBuildingSubsidies` `gm_CollectAllTaxes` `amt_UpdateAllOffices` `he_RunDailyActionMaintenance` `gm_UpdateAllTitles` `ai_RollNpcActionFlags` `gm_UpdateEconomyStats` | `gm_RunRoundUpdate.c:220` |
| 12 | Host or client? | automatic | `is_host` | Building pass for every owner | The host starts the yearly passes. Settled Straftaten (crimes) are pruned first. |  | `cm_PruneCompletedStraftaten` `gm_UpdateOwnerBuildings` | `gm_RunRoundUpdate.c:200` |
| 13 | Host or client? | automatic |  | Advance round counters on a client | A client only advances its round counters (mode 2) and waits for the data of the host. |  | `gm_AdvanceRoundCounters` | `gm_RunRoundUpdate.c:257` |
| 14 | Advance round counters on a client | automatic |  | Wrap up | The client has nothing more to compute. |  |  | `gm_RunRoundUpdate.c:257` |
| 15 | Remaining yearly passes on the host | automatic |  | Disaster scheduler | After the economy pass the disaster scheduler gets its turn. |  | `gm_GetDisasterState` | `gm_RunRoundUpdate.c:238` |
| 16 | Disaster scheduler | automatic |  | Immigrants and sync | Immigrants are spawned and the full character table is sent to the clients (copy mode 3 per slot, mode 4 as end marker). |  | `ai_SpawnRoundImmigrants` `cm_RequestCopyEntityData` `gm_ReplenishOfficeCandidates` | `gm_RunRoundUpdate.c:245` |
| 17 | Immigrants and sync | automatic |  | Wrap up | The host has finished the yearly changes for buildings, people and offices, and everybody has the new state. The round is wrapped up. |  |  | `gm_RunRoundUpdate.c:254` |
| 18 | Wrap up | automatic | `show_ui && game_won && !multiplayer` | End of game scroll | The single player game is over: the final scroll opens with the fanfare FanfarePositivHeldenhaftLang. |  | `d2_CreateScrollPerga` `d3snd_QueueSound` | `gm_RunRoundUpdate.c:271` |
| 19 | Wrap up | automatic |  | Round running | When the round forms may be shown, a history scroll is shown if one is due for this year (argument 1 on the host, 0 on a client); the host applies the hourly character updates, and the next round starts. |  | `hst_ShowDueHistoryScroll` `gm_ApplyHourlyEntityUpdates` | `gm_RunRoundUpdate.c:289` |
| 20 | End of game scroll | scroll-closed |  | Game loop ends | The outro movie plays and the game loop is told to exit. No history scroll follows, but the host still applies the hourly character updates before the function returns. | `exit_game = 1` | `d2_DestroyForm` `main_PlayOutroMovie` `gm_ApplyHourlyEntityUpdates` | `gm_RunRoundUpdate.c:286` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `round-end` | gm_RunRoundUpdate() | The round timer ran out and the game loop starts the round change. |
| `box-closed` | Message box closed | The player answered the insert disc box. |
| `scroll-closed` | Final scroll closed | The player dismissed the end of game scroll. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `multiplayer` | input | bool | 0 |  | gm_ClientModeFlags mask 4: a network game. |
| `disc_roll` | input | int | 0 | 0..9 | gm_RandomMod(10). Above 6 the game disc is checked (about three rounds in ten). |
| `disc_ok` | input | bool | 1 |  | CheckGameDisc found the game disc. The German Gold edition calls a function that always returns 1. |
| `retry` | input | bool | 1 |  | The player confirmed the insert disc message box. |
| `is_host` | input | bool | 1 |  | nt_NetSyncFlags mask 8 is set or there is no client socket: this machine owns the simulation. |
| `show_ui` | input | bool | 1 |  | cut_PendingCutscenesReady: the round forms may be shown. |
| `game_won` | input | bool | 0 |  | gm_RoundSkipPromptFlag: set when the game is over and the final scroll should be shown. |
| `disaster_uninit` | input | bool | 0 |  | The first int of the disaster state is -1, so it was never set up. |
| `exit_game` | output | bool | 0 |  | main_ExitGameLoopFlag: the game loop ends after this round update. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_RunRoundUpdate` | C source | RELOC | GOLDTL `0x00543080` | [`gm_RunRoundUpdate.c`](../../../../src/Develop/DieGildeAddOn/game/gm_RunRoundUpdate.c) |
| `gm_UpdateOwnerBuildings` | native disassembly | RELOC | GOLDTL `0x005422c0` | [`gm_UpdateOwnerBuildings.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateOwnerBuildings.c) |
| `gm_UpdateActiveEntities` | native disassembly | RELOC | GOLDTL `0x004ff0f0` | [`gm_UpdateActiveEntities.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateActiveEntities.c) |
| `gm_UpdateEconomyStats` | C source | RELOC | GOLDTL `0x004fb390` | [`gm_UpdateEconomyStats.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateEconomyStats.c) |
| `gm_UpdateBuildingSubsidies` | C source | RELOC | GOLDTL `0x004fcc20` | [`gm_UpdateBuildingSubsidies.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateBuildingSubsidies.c) |
| `gm_UpdateBuildingGridStats` | C source | RELOC | GOLDTL `0x004fa750` | [`gm_UpdateBuildingGridStats.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateBuildingGridStats.c) |
| `gm_UpdateAllTownSeasonPrices` | C source | RELOC | GOLDTL `0x005016c0` | [`spiel.c`](../../../../src/Develop/DieGildeAddOn/game/spiel.c) |

## Sub-machines

- [City population drift](city-population.md): The shown city population moves toward a target. In the round update gm_UpdateEconomyStats sets the target from the occupancy statistics and sends target, population and slope to all clients (cm_ExUpdateCityEconomy, gm_UpdateCityEconomyStats); gm_StepCityPopulation moves the population along the slope during the day hours.
- [Per round character flag reset](round-entity-flag-reset.md): At each round change gm_RunRoundUpdate masks two flag words of every character. The cleared bits are once per round latches: a privilege or action sets its bit when used and can be used again after the round change.
- [Random disaster scheduler](disaster-scheduler.md): Once per round the host adds a random amount to a disaster meter. When the meter passes its threshold a city wide disaster action is started: Pest (plague, kind 0x59), Brand (fire, kind 0x4e) or a storm (kind 0x50). While that action runs the scheduler waits, then starts over.
- [Round counters advance](round-counters-advance.md): gm_AdvanceRoundCounters runs inside the yearly round update. It shifts five statistic histories by one year, recomputes the tax slots of all 768 persons, applies the faith law and clears the per round counters of all 256 buildings.
- [Round pass over the buildings of one owner](owner-building-round-pass.md): Once per round the host runs gm_UpdateOwnerBuildings for every living character. It resets the counters of his buildings, lets them decay, hands ownerless ones to the city, pays the wages of the workers, shifts their mood and sends unhappy workers into quitting or stealing, and finally empties the cash boxes into his purse.
- [Yearly town price update](town-season-price-update.md): gm_UpdateTownSeasonPrices refreshes the goods table of one town. It reads the size of the town for the current date from a curve of yearly points, then moves basis stock, supply and price of all 85 goods, and on the host refreshes what is on offer.

## Notes

- Sleep(100) and cm_StepCommandQueue run between the host passes so queued commands reach the clients in order.
- gm_UpdateOwnerBuildings runs for every character slot with a valid id and a nonzero alive byte. Its body was checked against native code; see owner-building-round-pass.
- gm_UpdateActiveEntities (GoldTL 0x004ff0f0) was checked against native code: it turns newborn state 0x12 into 8 and ages active characters. See entity-kind-lifecycle.
- gm_UpdateEconomyStats (GoldTL 0x004fb390) was checked against native code; see city-population.
- gm_UpdateAllTownSeasonPrices calls gm_UpdateTownSeasonPrices per town; see town-season-price-update.
- The Gold edition closes the final scroll on dialog button 0, GoldTL and GOLDDETL on button 2.
- gm_RunRoundPostActionsNoop is an empty function called after he_RunDailyActionMaintenance.
- srv_FormatStatIdentity (GOLD 0x004e58e0, GOLDDE 0x004e58e0, GOLDTL 0x004e73f0, GOLDDETL 0x004d3ab0; server.c:1838) names the entity state from srv_EntityKindNames, which has 10 entries of 24 bytes. For states of 10 and above it takes the address behind the table (GOLDTL 0x0068d870), where the next text of the file lies. This happens in play: cm_ExAllocCharacter stores state 0xd (command.c:13326, GOLDTL 0x004cc6ad), and gm_RunRoundUpdate formats every used slot at the start of a round (gm_RunRoundUpdate.c:112). Nothing is visible, because srv_FormatStatEntity builds the line in a local buffer and drops it. Fault of the original, kept.
