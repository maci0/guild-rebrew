# Combat end cutscene (result pages and spoils)

Generated from [`data/ui/ui-d2-combat-end-cutscene.json`](../../data/ui/ui-d2-combat-end-cutscene.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Fight and cannon screens](map-ui-combat.md)

Screen shown when a fight is over. It names the winner, lists both parties, and then settles the spoils: loot, the fate of a conquered building (take over, plunder, damage or spare), or the arena payout. A human winner chooses in a message box, a computer family rolls a die.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-combat-end-cutscene)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 14 | 24 |  |

Reviewed: a second reader compared every transition with the code.

![Combat end cutscene (result pages and spoils)](../../svg/ui/ui-d2-combat-end-cutscene.svg)

```mermaid
stateDiagram-v2
    state "Work out the winner" as s0
    state "Result text" as s1
    state "Both parties" as s2
    state "Choose the outcome page" as s3
    state "Loot list" as s4
    state "What to do with the building" as s5
    state "Message 0x11a4∶ taken over" as s6
    state "Message 0x11a5∶ plundered" as s7
    state "Message 0x11a6∶ damaged" as s8
    state "Message 0x11a7∶ spared" as s9
    state "Fighter payout" as s10
    state "Computer family decides" as s11
    state "Last page" as s12
    state "Cutscene closed" as s13
    [*] --> s0
    s0 --> s1: call
    s1 --> s2: next
    s2 --> s3: next
    s3 --> s4: [flags == 1]
    s3 --> s5: [flags == 2 && winnerD && localWon]
    s3 --> s10: [flags == 4 && arena]
    s3 --> s11: [flags == 2 && winnerD && !humanWinner]
    s3 --> s13
    s4 --> s13: next
    s5 --> s6: pick [choice == 1]
    s5 --> s7: pick [choice == 2]
    s5 --> s8: pick [choice == 3]
    s5 --> s9: pick [choice == 0]
    s5 --> s13: pick
    s11 --> s6: [!aiCannotOwn]
    s11 --> s9: [aiPick == 1]
    s11 --> s7: [aiPick == 2]
    s11 --> s8
    s6 --> s13: ok
    s7 --> s12: ok
    s8 --> s13: ok
    s9 --> s13: ok
    s10 --> s12
    s12 --> s13: next
    s13 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Work out the winner |  | initial | The fight has ended. The game counts the survivors of both parties, or looks at who broke off, to name the winner. |  |
| Result text |  | normal | Form cutscenes\combat_end, page 1. The text depends on the viewer: 0x1189 the local player won as party A (plus 0x118a when loot was taken), 0x118e the local player won as party D, 0x118c whenever party D won and the local player is not D (also a bystander; 0x118d is added after a loot fight when the looted record qualifies), 0x118f whenever party A won and the local player is not A (also when the local player is the losing party D). |  |
| Both parties |  | normal | Texts 0x1191 and 0x1193 with the fighters of both sides drawn by d2_DrawCombatParticipants, so the player sees who survived. |  |
| Choose the outcome page |  | choice | Page with header 0x1197. The outcome flags decide which settlement follows. |  |
| Loot list |  | normal | The goods the winners took from the losers are listed (d2_DrawPartyStoreItems) and moved with cm_SendSellObjekt. |  |
| What to do with the building |  | normal | Choice box 0x119f for the winning player: 0x11a0 take the building over, 0x11a1 plunder it, 0x11a2 damage it, 0x11a3 spare it. The take over line is left out for building types 0x1e, 0x1f and 0x20. |  |
| Message 0x11a4: taken over |  | normal | The winner now owns the building; the box tells the player so. |  |
| Message 0x11a5: plundered |  | normal | Party D takes (7 + cut_RandMod(50) / 10) percent, that is 7.0 to 11.9 percent, of party A's money (gm_AccumulateTyped2, counted up to 640000) and 80 to 99 percent (at least 1) of each good in the conquered building's store. |  |
| Message 0x11a6: damaged |  | normal | The message says the winner damaged the building. The code then passes a positive amount to gm_AdjustGebaeudeCondition, which raises the condition (see the transition out of this state). |  |
| Message 0x11a7: spared |  | normal | The winner leaves the building alone; after the box every person in the entity table whose rank range is 0xa to 0xc gets a relation request toward party D. |  |
| Fighter payout |  | normal | Each fighter is drawn with a strength bar and the pay it earned; the sum goes to party D. |  |
| Computer family decides |  | choice | No box is shown. A computer family that may own the building keeps it, otherwise it rolls one of three fates. |  |
| Last page |  | normal | The settlement is on screen and the game waits for the player to close the cutscene. |  |
| Cutscene closed |  | final | The form is destroyed and input flag 0x10 is cleared so the click does not reach the game world. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Work out the winner | call |  | Result text | The winner is known and the result page is written from the viewpoint of the local player. |  | `d2_LoadForm` `d2_CenterForm` `io_AppendText` | `0x004d6493` |
| 1 | Result text | next |  | Both parties | The player has read the result and turns to the list of fighters. |  | `io_AppendText` `d2_DrawCombatParticipants` | `0x004d64b5` |
| 2 | Both parties | next |  | Choose the outcome page | The player turns to the settlement page. |  | `io_AppendText` | `0x004d6635` |
| 3 | Choose the outcome page | automatic | `flags == 1` | Loot list | The fight was a robbery, so the loot is listed and handed to the winners. |  | `d2_DrawPartyStoreItems` `cm_SendSellObjekt` | `0x004d669d` |
| 4 | Choose the outcome page | automatic | `flags == 2 && winnerD && localWon` | What to do with the building | The local player conquered a building and is asked what to do with it. |  | `io_FormatTextBuffer` `d2_ShowMessageBox` | `0x004d69ee` |
| 5 | Choose the outcome page | automatic | `flags == 4 && arena` | Fighter payout | The fight took place in a building that pays its fighters. Party D collects the pay when it won; text 0x11b6 tells the local player when there is nothing to collect. |  | `gm_LookupEntityRecordIn32SlotTable` `d2_DrawSegmentedBar` `cm_RequestMoveCredits` | `0x004d7021` |
| 6 | Choose the outcome page | automatic | `flags == 2 && winnerD && !humanWinner` | Computer family decides | A computer family conquered the building and decides without a dialog. The native test is flags != 0, so it also covers a computer winner after a loot fight that reached this branch. |  | `gm_MapBuildingCatToGuildSlot` `gm_CheckStatLevel` | `0x004d70ba` |
| 7 | Choose the outcome page | automatic |  | Cutscene closed | Nothing is left to settle for this viewer, so the cutscene ends. |  | `io_ClearInputButtonFlags` `d2_DestroyForm` | `0x004d6a8f` |
| 8 | Loot list | next |  | Cutscene closed | The player has seen the loot and closes the cutscene. |  | `io_ClearInputButtonFlags` `d2_DestroyForm` | `0x004d683b` |
| 9 | What to do with the building | pick | `choice == 1` | Message 0x11a4: taken over | The player keeps the building. Ownership moves to party D; for building categories 4 and 0x10 the mission counter 0x1c is raised. | `fate = 1` | `gm_IncrementMissionActionCount` `cm_SendSetGebBesitzer` `d2_ShowMessageBox` | `0x004d6a57` |
| 10 | What to do with the building | pick | `choice == 2` | Message 0x11a5: plundered | The player plunders the building. | `fate = 2` | `d2_ShowMessageBox` | `0x004d6afe` |
| 11 | What to do with the building | pick | `choice == 3` | Message 0x11a6: damaged | The player damages the building. | `fate = 3` | `d2_ShowMessageBox` | `0x004d73c3` |
| 12 | What to do with the building | pick | `choice == 0` | Message 0x11a7: spared | The player cancels the choice box (right click, Esc or button 1); the code treats that as sparing the building. For building types 0x1e, 0x1f and 0x20 a cancel is shifted to 1 and takes the building over instead. | `fate = 4` | `d2_ShowMessageBox` | `0x004d6dab` |
| 13 | What to do with the building | pick |  | Cutscene closed | The player picked the spare line (value 4). No branch handles 4, so no message is shown, no relation change is sent and the cutscene closes. |  | `io_ClearInputButtonFlags` `d2_DestroyForm` | `0x004d6d7e` |
| 14 | Computer family decides | automatic | `!aiCannotOwn` | Message 0x11a4: taken over | The computer family is able to run this kind of building and keeps it. Only the message is visible on this path; no owner change command was found here. | `fate = 1` | `d2_ShowMessageBox` | `0x004d70f4` |
| 15 | Computer family decides | automatic | `aiPick == 1` | Message 0x11a7: spared | The computer winner spares the conquered building. The die rolled 1. | `fate = 4` | `gm_RandomMod` `d2_ShowMessageBox` | `0x004d743f` |
| 16 | Computer family decides | automatic | `aiPick == 2` | Message 0x11a5: plundered | The computer winner plunders the conquered building. The die rolled 2. | `fate = 2` | `gm_RandomMod` `d2_ShowMessageBox` | `0x004d7152` |
| 17 | Computer family decides | automatic |  | Message 0x11a6: damaged | The computer winner damages the conquered building. This is the remaining result of the die. | `fate = 3` | `gm_RandomMod` `d2_ShowMessageBox` | `0x004d73c3` |
| 18 | Message 0x11a4: taken over | ok |  | Cutscene closed | The new owner is announced and the cutscene ends. |  | `io_ClearInputButtonFlags` `d2_DestroyForm` | `0x004d6a8f` |
| 19 | Message 0x11a5: plundered | ok |  | Last page | cm_RequestMoveCredits moves (0.07 + cut_RandMod(50) * 0.001) times party A's money, at most 640000 counted, from party A to party D. If both the conquered building (upgrade 0x2a or 0x116) and the combat building have a store, each good of the conquered store is listed with 80 to 99 percent of its amount (at least 1); only the client of cut_CombatActive sends the cm_SendSellObjekt moves. The page then shows the plunder text, and the money plus the season value of the goods is booked on the winner record and the combat building. |  | `cm_RequestMoveCredits` `cm_SendSellObjekt` `gm_GetEntityTableEntry` | `0x004d6afe` |
| 20 | Message 0x11a6: damaged | ok |  | Cutscene closed | Only on the client of cut_CombatActive: gm_AdjustGebaeudeCondition gets 0x14 - cut_RandMod(0x14), a positive 1 to 20. Damage callers of that function pass negative amounts and the repair action a positive one, so this choice raises the building condition by 1 to 20 points (capped at 100) instead of lowering it. |  | `gm_AdjustGebaeudeCondition` `io_ClearInputButtonFlags` `d2_DestroyForm` | `0x004d7400` |
| 21 | Message 0x11a7: spared | ok |  | Cutscene closed | For every person whose byte +0x164 maps (gm_MapEntityStatRange) to 0xa, 0xb or 0xc, cm_RequestCopyEntityData(party D id, person id, 6, 1) is sent: value 6, mode 1, the same request the blood feud uses with a negative value for relation changes. |  | `cm_RequestCopyEntityData` `io_ClearInputButtonFlags` `d2_DestroyForm` | `0x004d6dab` |
| 22 | Fighter payout | automatic |  | Last page | The paid sum is added to the takings of the building and the page stays up. |  | `gm_StartFilteredEntitySearch` | `0x004d7021` |
| 23 | Last page | next |  | Cutscene closed | The player closes the last page. |  | `io_ClearInputButtonFlags` `d2_DestroyForm` | `0x004d681a` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Function called | Game code opens this dialog. |
| `next` | Right click or button 2 | The player right clicks or presses the continue button to turn the page. |
| `pick` | Choice box answered | The winning player picks one of the offered fates for the building. |
| `ok` | Message box closed | The player acknowledges the message box. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `winnerD` | input | bool | 1 |  | Party D (cut_CombatDefenderEntity) won. Without a cancellation the side with more surviving fighters wins (D only if it has strictly more); if one party broke off, the other wins. |
| `flags` | input | int | 2 | 0 = nothing to settle, 1 = loot from the losers, 2 = a building was fought over, 4 = paid fight (arena style building) | Outcome flags of the fight (byte +0x7c of the combat record). |
| `localWon` | input | bool | 1 |  | The winning party D is the local player, so the player decides about the building. |
| `humanWinner` | input | bool | 1 |  | Party D is a player family (entity type 6 or 7). Computer families decide by themselves. |
| `arena` | input | bool | 0 |  | The building of the fight has prototype category 0x13, the kind that pays its fighters. |
| `choice` | input | int | 1 | 0 = box cancelled (right click, Esc or button 1), 1 = take over, 2 = plunder, 3 = damage, 4 = spare line | Value of d2_ShowMessageBox (selected line + 1, or 0 when the box is cancelled), plus 1 for building types 0x1e, 0x1f and 0x20. Only 1, 2, 3 and 0 have a branch: 0 spares the building, 4 (the spare line) settles nothing. |
| `aiCannotOwn` | input | bool | 0 |  | The computer family lacks the guild level for this building, or the building type is 0xb, 0xc or 0xd, so it cannot keep the building. |
| `aiPick` | input | int | 1 | 1 = spare, 2 = plunder, 3 = damage | gm_RandomMod(3) + 1, the die roll of a computer family that cannot keep the building. |
| `fate` | output | int | 0 | 0 = not decided here, 1 = taken over, 2 = plundered, 3 = damaged, 4 = spared | What happened to the building. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowCombatEndCutscene` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004d6170` | [`d2_ShowCombatEndCutscene.c`](../../../../src/Develop/Units/d2.v1/d2_ShowCombatEndCutscene.c) |

## Notes

- Reversed from the native GOLDTL code (status SIZE_MISMATCH); src references are native addresses. The C body in the repository mirrors the native control flow and was used as a reading aid.
- The global names cut_CombatAttackerEntity and cut_CombatDefenderEntity are not reliable role names: the "defender" is the party that receives a conquered building. The machine calls them party A and party D.
- All pages use the frame loop flags 0x7d6c6 and wait for a right click or dialog button action 2.
- For building types 0x1e, 0x1f and 0x20 the choice box has three lines and the answer is raised by one, so the first line means plunder, the third (spare) gives 4 and settles nothing, and a cancel gives 1 and takes the building over.
- Unverified: the exact address of the frame loop that serves the final wait after plunder and payout (the C labels it sync; 0x004d681a is the last frame loop call in the function), and how flags values with several bits set are ordered beyond the tests bit 1, then bit 2, then bit 4.
- GOLD (0x004d4d70, 4915 bytes) is 8 bytes shorter than GOLDTL and GOLDDETL (0x004c30c0); the difference was not located.
