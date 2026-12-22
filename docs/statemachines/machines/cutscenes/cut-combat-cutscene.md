# Combat cutscene (Kampf) main sequence

Generated from [`data/cutscenes/cut-combat-cutscene.json`](../../data/cutscenes/cut-combat-cutscene.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md)

Runs one fight between two parties (cart raid, building attack or ambush), registered as cutscene type 3. It checks that both sides still exist, then either resolves the fight by a strength roll when cutscenes are skipped, or loads the arena, plays the intro flight, asks the players, runs two turn rounds (handshake and real-time battle) and shows the ending.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-combat-cutscene)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 13 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![Combat cutscene (Kampf) main sequence](../../svg/cutscenes/cut-combat-cutscene.svg)

```mermaid
stateDiagram-v2
    state "Validate participants" as s0
    state "Rejected" as s1
    state "Auto resolve" as s2
    state "Auto resolved" as s3
    state "Load arena" as s4
    state "Intro flight" as s5
    state "Start dialog" as s6
    state "Turn round 1 (handshake)" as s7
    state "Turn round 2 (battle)" as s8
    state "Pick ending" as s9
    state "End cutscene and outro" as s10
    state "Plunder message" as s11
    state "Clean up" as s12
    [*] --> s0
    s0 --> s1: [!participants_ok]
    s0 --> s2: [skip_mode]
    s0 --> s4
    s2 --> s3: advance
    s4 --> s5: advance
    s5 --> s6: advance
    s6 --> s7: advance
    s7 --> s8: advance [!cancelled && !resolved]
    s7 --> s9: advance
    s8 --> s9: advance
    s9 --> s10: [!resolved]
    s9 --> s11: [plundered != 0 && raider_is_human]
    s9 --> s12
    s10 --> s12: advance
    s11 --> s12: advance
    s1 --> [*]
    s3 --> [*]
    s12 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Validate participants |  | initial, choice | Dead fighters are removed from both team lists and the carts and target building are checked. |  |
| Rejected |  | final | The fight cannot take place any more; nothing is shown or changed. |  |
| Auto resolve |  | normal | Without a visible cutscene every living fighter loses 0 to 180 health and the side with the higher strength total plus dice wins. Gear wear is checked for party two's fighters (list +0x80); the second loop tests party one's slots but looks up party two's fighter at the same index, so party one's gear never wears here and party two's can be checked twice. |  |
| Auto resolved |  | final | Spoils are applied: a winning aggressor takes over and sells the building's assets (building attack) or plunders the carts in full (cart raid). An ambush (flag 4) has no spoils. |  |
| Load arena |  | normal | The battle scenario, sounds, fighters and carts are loaded. | [Battle arena setup](cut-battle-arena-setup.md) |
| Intro flight |  | normal | Battle music starts and the camera flies over the arena. | [Combat intro flight and battle music](cut-gfx-combat-intro.md) |
| Start dialog |  | normal | The players are asked whether they really fight; a raided cart owner may offer goods instead. | [Combat start dialog and escape offer](cut-combat-start-dialog.md) |
| Turn round 1 (handshake) |  | normal | First pass over all participants. With turn counter 0 the per-player handler only records whether the fight is still on. | [Turn round of a cutscene](cut-combat-turn-round.md) |
| Turn round 2 (battle) |  | normal | Second pass. The per-player handler now runs the real-time tactical battle. | [Battle screen loop](cut-combat-tactical-loop.md) |
| Pick ending |  | choice | Decides which ending the players see. |  |
| End cutscene and outro |  | normal | Floating damage texts are removed, the result screen is shown and the camera flies out. |  |
| Plunder message |  | normal | A human aggressor reads that the carts escaped but left goods behind, and what those goods were worth. |  |
| Clean up |  | final | The arena, units and sound banks are released. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Validate participants | automatic | `!participants_ok` | Rejected | A cart is gone or empty, the building is gone or the aggressor has no fighter left. | `outcome = 1` | `gm_LookupEntityRecordById` `gm_FindRecordById` `gm_CalcEntityInventoryStats` `gm_StartFilteredEntitySearch` | `cut_RunCombatCutscene.c:144` |
| 1 | Validate participants | automatic | `skip_mode` | Auto resolve | The cutscene is not shown, so the fight is rolled. |  |  | `cut_RunCombatCutscene.c:147` |
| 2 | Validate participants | automatic |  | Load arena | The fight is shown. The arena timer is set to 200 and the fight is marked active. |  | `cut_SetupBattleArena` `cut_RefreshCombatContextCharacters` | `cut_RunCombatCutscene.c:148` |
| 3 | Auto resolve | advance |  | Auto resolved | Rolls the winner and hands out the spoils if party one won. | `outcome = 2` | `gm_LookupEntityRecordById` `gm_CalcCombatStrength` `gm_RandomMod` `gm_ApplyEntityHealthDelta` `gm_CheckCombatGearWear` `gm_StartFilteredEntitySearch` `gm_TransferAndSellAssets` `cut_PlunderBuildingCarts` | `cut_RunCombatCutscene.c:228` |
| 4 | Load arena | advance |  | Intro flight | Both teams are placed on their start markers and the intro begins. |  | `cut_PlaceCombatTeamAtDummies` `cut_RunGfxCutscene` | `cut_RunCombatCutscene.c:152` |
| 5 | Intro flight | advance |  | Start dialog | Lighting is set (preset 2 when the night flag is set, else current daylight), the result flags are cleared and the start dialog opens. |  | `d3_BlendSceneLightingPreset` `d3_UpdateDaylightPhase` `cut_RunCombatStartDialog` | `cut_RunCombatCutscene.c:155` |
| 6 | Start dialog | advance |  | Turn round 1 (handshake) | The random seed saved at entry is restored so all machines roll alike. |  | `cut_SetRandSeed` `cut_RefreshCombatContextCharacters` `cut_RunTurnRound` | `cut_RunCombatCutscene.c:165` |
| 7 | Turn round 1 (handshake) | advance | `!cancelled && !resolved` | Turn round 2 (battle) | Nobody gave up and the dialog did not end the fight, so the battle round runs. |  | `cut_RunTurnRound` | `cut_RunCombatCutscene.c:169` |
| 8 | Turn round 1 (handshake) | advance |  | Pick ending | The fight was already ended; the battle round is skipped. |  |  | `cut_RunCombatCutscene.c:169` |
| 9 | Turn round 2 (battle) | advance |  | Pick ending | The battle is over. |  |  | `cut_RunCombatCutscene.c:172` |
| 10 | Pick ending | automatic | `!resolved` | End cutscene and outro | A battle was fought to the end. |  | `d2_DestroyElement` `d2_ShowCombatEndCutscene` `cut_RunCombatFlightOutro` | `cut_RunCombatCutscene.c:172` |
| 11 | Pick ending | automatic | `plundered != 0 && raider_is_human` | Plunder message | The raided carts dropped goods and escaped. Text 0x1144 "The transport has escaped!" says the robbers sold the dropped goods at the market for 50% of their value, because the robbers' home building (cutscene +0x10c, named in the start dialog as where they come from) has no Storage Area (object 0x116); 0x1145 says the goods went to the storeroom. Both show the amount. A negative amount shows 0x1146 "The transport is yours!", which says the drivers failed to escape and a fight follows. |  | `gm_StartFilteredEntitySearch` `gm_QueryEntities` `io_FormatTextBuffer` `d2_ShowMessageBox` | `cut_RunCombatCutscene.c:184` |
| 12 | Pick ending | automatic |  | Clean up | Ended in the dialog with nothing to report. | `outcome = 4` | `cut_CleanupCombatScene` | `cut_RunCombatCutscene.c:203` |
| 13 | End cutscene and outro | advance |  | Clean up | The ambient battle track is stopped, the outro script cutscenes\kampf\Kampf_outro_flug.esc is played and the scene is torn down. | `outcome = 3` | `msx_StopAmbientTrack` `evt_LoadGfxScript` `evt_RunScript` `evt_WaitAndCancelScript` `cut_CleanupCombatScene` | `cut_RunCombatFlightOutro.c:19` |
| 14 | Plunder message | advance |  | Clean up | The message box is closed. | `outcome = 4` | `cut_CleanupCombatScene` | `cut_RunCombatCutscene.c:203` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `advance` | next phase | The blocking call of the current phase returns. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `participants_ok` | input | bool | 1 |  | 1 when the target building still exists, party one's list (+0xc0) still holds at least one fighter whose record exists and, for a cart raid, every listed cart still exists and carries goods. |
| `skip_mode` | input | bool | 0 |  | cut_SkipMode. Set when cutscenes are not shown (the fight does not involve the local view); the fight is then decided by a dice roll without loading the arena. |
| `flags` | input | int | 1 | 1 = cart raid (Ueberfall on a cart train), 2 = attack on a building, 4 = ambush at the mountain pass, 8 = cart raid happens inside the town | Fight type byte at cutscene +0x7c. Bits are tested one at a time. |
| `night_flag` | input | bool | 0 |  | Word next to cut_CombatAttackerEntity (edition specific offset). When set the arena uses lighting preset 2 instead of the current daylight. Exact meaning (night fight) is inferred. |
| `cancelled` | input | bool | 0 |  | cut_CombatCancelledEntity is nonzero: one party gave up or lost during the battle. |
| `resolved` | input | bool | 0 |  | cut_CombatResolved: the fight ended before the battle, because the aggressor walked away or the victim bought itself free in the start dialog. |
| `plundered` | input | int | 0 | -1..100000 | cut_PlunderedAmount, the money value of the goods handed over in the start dialog. 0 nothing, negative when the hand-over produced no goods. |
| `raider_is_human` | input | bool | 1 |  | Party one's entity kind byte (+2) is 6, the kind used for a human player on this machine. |
| `one_wins_roll` | input | bool | 1 |  | Skip mode only: summed strength of party one's fighters plus a 0..29 roll beats party two's sum plus its own roll. |
| `outcome` | output | int | 0 | 0 = not finished, 1 = rejected, nothing happened, 2 = auto resolved without arena, 3 = battle fought, end cutscene shown, 4 = ended in the start dialog | How the cutscene ended. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_RunCombatCutscene` | C source | RELOC | GOLDTL `0x004d77e0` | [`cut_RunCombatCutscene.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunCombatCutscene.c) |
| `cut_RunCombatFlightOutro` | C source | RELOC | GOLDTL `0x004d2f10` | [`cut_RunCombatFlightOutro.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunCombatFlightOutro.c) |

## Sub-machines

- [Battle arena setup](cut-battle-arena-setup.md): Builds the battlefield for a shown fight: picks the scenario scene from the fight type and the target building, clears all per-battle tables, loads weapon sounds and the voice sets of both sides, spawns the fighters, puts the raided carts and their goods on the map and blocks the map border.
- [Battle screen loop](cut-combat-tactical-loop.md): Runs the real-time part of a fight on the battle map. Every frame it updates the battle picture, lets computer-led parties give new orders about every 420 timer ticks, and on the hosting machine moves the fighters and looks for a winner. In single player games the space bar stops the fight.
- [Combat gear wear](combat-gear-wear.md): A fighter's weapons wear out over battles. Attacking sets the fought bit 0x20000000 in +0x1c8. When the combat ends, gm_CheckCombatGearWear rolls 0..9 against the wear counter byte +0x1c5: below it the weapons break and are removed and the counter returns to 0; otherwise the counter rises by one and the fought bit is cleared.
- [Combat intro flight and battle music](cut-gfx-combat-intro.md): Plays the camera flight that opens a fight. It first replaces the music with one of five battle tracks picked by a roll, refreshes weather and daylight, then runs the intro script with the overlay hidden.
- [Combat start dialog and escape offer](cut-combat-start-dialog.md): The form cutscenes\combat_start shown before a fight. A human aggressor confirms or calls off the attack. In a cart raid the victim may then leave 10, 50 or 90 percent of the goods behind to escape instead of fighting; a dice roll decides whether the escape works. A computer victim decides by dice.
- [Give up, attack or flee (turn-based party AI)](cut-combat-team-ai.md): Older looking party AI. It compares the number of living fighters. An outnumbered party may give up as a whole. Otherwise each fighter attacks the nearest enemy or, when badly wounded, usually runs for an exit. No code refers to it, so it is probably unused.
- [Waiting for battle effects](cut-combat-busy-loops.md): Two small waiting loops for a battle. One runs until all movements, bombs and pot grenades have finished. The other runs for a fixed time and can be ended with a right click.

## Notes

- Symbol names and roles disagree: cut_CombatDefenderEntity is the party at cutscene +0x34 whose team list is +0xc0, spawns at dummy_OFFENSE_ENTRY and receives the plunder, so it acts as the aggressor. cut_CombatAttackerEntity (+0x38, team list +0x80, dummy_DEFENSE_ENTRY) is the party under attack. The machines call them party one (aggressor) and party two (attacked).
- GOLDTL is the documented edition. GOLD and GOLDDETL use other offsets for the arena timer, team dummy tables and the night flag (CUT_*_OFS macros) but the same sequence.
- In skip mode the second gear wear loop looks up list_a[i] while testing list_b[i] (cut_RunCombatCutscene.c:242). The function is RELOC in GOLDTL, so this is the shipped behavior.
- The outro script name cutscenes\kampf\Kampf_outro_flug.esc is the string at 0x68bd78 pushed by cut_RunCombatFlightOutro (0x004d2f23). Texts 0x1144 to 0x1146 were read from the game's text data (Text_K_Kampf keys _K_B2A_EVENT_ANGREIFER_FLUCHT_GELINGT and _MISSLINGT); object 0x116 is the Storage Area (Lagerflaeche_Allgemein) in the object prototype data. The message box is reached only with cut_CombatResolved set and a negative cut_PlunderedAmount for 0x1146; the only negative write in the C (-1, cut_RunCombatStartDialog.c:349) leaves cut_CombatResolved clear, so no path to 0x1146 was found.
- cut_NotifyCombatCutscene (the type 3 check callback that mails both parties, NEAR_MATCHING in GOLDTL) is not modelled here.
