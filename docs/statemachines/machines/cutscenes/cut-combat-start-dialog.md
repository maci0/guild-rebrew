# Combat start dialog and escape offer

Generated from [`data/cutscenes/cut-combat-start-dialog.json`](../../data/cutscenes/cut-combat-start-dialog.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md)

The form cutscenes\combat_start shown before a fight. A human aggressor confirms or calls off the attack. In a cart raid the victim may then leave 10, 50 or 90 percent of the goods behind to escape instead of fighting; a dice roll decides whether the escape works. A computer victim decides by dice.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-combat-start-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 9 | 18 |  |

Reviewed: a second reader compared every transition with the code.

![Combat start dialog and escape offer](../../svg/cutscenes/cut-combat-start-dialog.svg)

```mermaid
stateDiagram-v2
    state "Open form" as s0
    state "Aggressor confirms" as s1
    state "Who answers" as s2
    state "Victim's escape page" as s3
    state "Computer victim decides" as s4
    state "Escape roll" as s5
    state "Fight" as s6
    state "Called off" as s7
    state "Escaped" as s8
    [*] --> s0
    s0 --> s1: [raider_human]
    s0 --> s2
    s1 --> s2: accept
    s1 --> s7: decline
    s2 --> s3: [(flags & 1) && victim_human]
    s2 --> s4: [flags & 1]
    s2 --> s6
    s3 --> s5: pay10
    s3 --> s5: pay50
    s3 --> s5: pay90
    s3 --> s6: fight [escorts ＞ 0]
    s3 --> s6: right-click
    s4 --> s5: [(escorts == 0 || ai_roll5 ＞ escort_level) && ai…]
    s4 --> s5: [(escorts == 0 || ai_roll5 ＞ escort_level) && ai…]
    s4 --> s5: [escorts == 0 || ai_roll5 ＞ escort_level]
    s4 --> s6
    s5 --> s8: [accept_roll + 10 ≤ offer]
    s5 --> s6
    s6 --> [*]
    s7 --> [*]
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Open form |  | initial, choice | The form is loaded and centered; cut_CombatResolved is cleared. |  |
| Aggressor confirms |  | normal | The human aggressor reads what is attacked and answers Yes or No: a cart raid shows 0x112e "A transport rumbles past..." with the cart count, escort hint and escort training, then 0x1133 "Do you want to try to take away goods?"; a building attack shows 0x1138/0x113a "On the attack!"; an ambush shows 0x113b/0x113c, a meeting with the rival's robbers at the town gates. Party one's fighters are drawn. |  |
| Who answers |  | choice | Decides whether the victim gets an escape choice. |  |
| Victim's escape page |  | normal | The human victim reads 0x113d "Your transport is under attack!", sees the cart goods and picks from 0x1141 "What do you want to do?": leave goods worth 10, 50 or 80 percent of their seasonal value behind, or fight. |  |
| Computer victim decides |  | choice | A computer owner rolls whether and how much to offer. |  |
| Escape roll |  | choice | The dice decide whether the lightened carts get away. |  |
| Fight |  | final | The form closes and the battle follows. |  |
| Called off |  | final | The aggressor leaves without a fight. |  |
| Escaped |  | final | The carts got away; the dropped goods go to the aggressor and nobody fights. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Open form | automatic | `raider_human` | Aggressor confirms | A human aggressor must confirm first. |  | `d2_LoadForm` `d2_DrawCombatParticipants` | `cut_RunCombatStartDialog.c:92` |
| 1 | Open form | automatic |  | Who answers | A computer aggressor never backs out. |  | `d2_LoadForm` `gm_StartFilteredEntitySearch` `cut_GetBuildingCombatType` | `cut_RunCombatStartDialog.c:165` |
| 2 | Aggressor confirms | accept |  | Who answers | The aggressor wants to fight. | `answer = 1` |  | `cut_RunCombatStartDialog.c:152` |
| 3 | Aggressor confirms | decline |  | Called off | The aggressor backs out; the fight is marked resolved. | `resolved = 1`<br>`answer = 0` |  | `cut_RunCombatStartDialog.c:156` |
| 4 | Who answers | automatic | `(flags & 1) && victim_human` | Victim's escape page | A raided human cart owner may try to escape. |  | `gm_QueryEntities` `gm_SearchTable67` `gm_GetScaledEntitySkill` `d2_DrawPartyStoreItems` `gm_FindRecordById` `gm_CalcEntityInventoryStats` `gm_GetSeasonPrice` `d2_SetSlotVisibility` | `cut_RunCombatStartDialog.c:165` |
| 5 | Who answers | automatic | `flags & 1` | Computer victim decides | A raided computer cart owner decides by dice. |  | `gm_RandomMod` | `cut_RunCombatStartDialog.c:308` |
| 6 | Who answers | automatic |  | Fight | Building attacks and ambushes have no escape choice. |  | `d2_DestroyForm` | `cut_RunCombatStartDialog.c:353` |
| 7 | Victim's escape page | pay10 |  | Escape roll | The victim drops a tenth of the goods. | `offer = 10` |  | `cut_RunCombatStartDialog.c:273` |
| 8 | Victim's escape page | pay50 |  | Escape roll | The victim drops half of the goods. | `offer = 50` |  | `cut_RunCombatStartDialog.c:276` |
| 9 | Victim's escape page | pay90 |  | Escape roll | The victim drops the largest share. The page shows 80 percent, the code hands over 90. | `offer = 90` |  | `cut_RunCombatStartDialog.c:279` |
| 10 | Victim's escape page | fight | `escorts > 0` | Fight | The victim chooses to fight. | `answer = 1` |  | `cut_RunCombatStartDialog.c:266` |
| 11 | Victim's escape page | right-click |  | Fight | The page is closed by right click without a choice. The return value is 0, but cut_CombatResolved stays clear, so the battle is fought. | `answer = 0` |  | `cut_RunCombatStartDialog.c:260` |
| 12 | Computer victim decides | automatic | `(escorts == 0 \|\| ai_roll5 > escort_level) && ai_roll4 == 0` | Escape roll | No escorts, or the 0..4 roll is above the escort level: drop 10 percent. | `offer = 10` |  | `cut_RunCombatStartDialog.c:325` |
| 13 | Computer victim decides | automatic | `(escorts == 0 \|\| ai_roll5 > escort_level) && ai_roll4 == 1` | Escape roll | Same test, roll 1: drop 90 percent. | `offer = 90` |  | `cut_RunCombatStartDialog.c:328` |
| 14 | Computer victim decides | automatic | `escorts == 0 \|\| ai_roll5 > escort_level` | Escape roll | Same test, roll 2 or 3: drop 50 percent. | `offer = 50` |  | `cut_RunCombatStartDialog.c:331` |
| 15 | Computer victim decides | automatic |  | Fight | The computer owner trusts its escort and fights. | `answer = 1` |  | `cut_RunCombatStartDialog.c:322` |
| 16 | Escape roll | automatic | `accept_roll + 10 <= offer` | Escaped | The escape works. The carts lose the dropped share to the aggressor and a human victim reads 0x1142 "The escape is successful!". | `resolved = 1`<br>`plundered = 1`<br>`answer = 0` | `gm_RandomMod` `gm_StartFilteredEntitySearch` `io_FormatTextBuffer` `d2_ShowMessageBox` `cut_PlunderBuildingCarts` | `cut_RunCombatStartDialog.c:281` |
| 17 | Escape roll | automatic |  | Fight | The escape fails and the fight follows. A human victim reads 0x1143 "The load is too heavy!"; for a computer victim the amount is set to -1. | `answer = 1`<br>`plundered = victim_human ? 0 : -1` | `gm_RandomMod` `io_FormatTextBuffer` `d2_ShowMessageBox` | `cut_RunCombatStartDialog.c:296` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `accept` | aggressor confirms | The accept button (action 2 in GOLDTL and GOLDDETL, 0 in GOLD). |
| `decline` | aggressor calls it off | Button action 1 or a right click. |
| `pay10` | leave a few goods | The victim clicks the first line of text 0x1141, "Leave a few goods to the value of %T". |
| `pay50` | leave some goods | The victim clicks the second line, "Leave some goods to the value of %T". |
| `pay90` | leave a lot of goods | The victim clicks the third line, "Leave a lot of goods to the value of %T". |
| `fight` | refuse to pay | The victim clicks the fourth line of text 0x1141, the fight choice (hidden when there are no escorts). |
| `right-click` | right click | The victim closes the offer page without choosing. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flags` | input | int | 1 | 1 = cart raid, 2 = building attack, 4 = mountain pass ambush | Fight type byte at cutscene +0x7c. |
| `raider_human` | input | bool | 1 |  | Party one (the aggressor) has entity kind 6, a human player. |
| `victim_human` | input | bool | 0 |  | Party two (the attacked side) has entity kind 6, a human player. |
| `escorts` | input | int | 2 | 0..16 | Number of fighters in party two's team list (+0x80). |
| `escort_level` | input | int | 0 | 0..4 | Field +0x110 of the cutscene: nonzero when the carts travel with an escort. The aggressor reads 0x1134 "an escort!" or 0x1135 "no escort to be seen", the victim 0x113e (escort goes for his weapons) or 0x113f (no escort). A computer victim fights when a 0..4 roll is not above it. |
| `ai_roll5` | input | int | 0 | 0..4 | gm_RandomMod(5) of the computer victim. |
| `ai_roll4` | input | int | 0 | 0..3 | gm_RandomMod(4) that picks the computer victim's offer. |
| `accept_roll` | input | int | 0 | 0..89 | gm_RandomMod(90). The escape works when roll + 10 is not above the offered percent. |
| `offer` | internal | int | 0 | 10 = a few goods, 50 = some goods, 90 = a lot of goods | Percent of the cart goods left behind to escape. |
| `resolved` | output | bool | 0 |  | cut_CombatResolved: no battle will be fought. |
| `plundered` | output | int | 0 | -1..1 | cut_PlunderedAmount. 1 here stands for the value returned by cut_PlunderBuildingCarts, -1 for a refused computer offer. |
| `answer` | output | int | 1 | 0 = no fight, 1 = fight | Return value: 1 fight, 0 no fight. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_RunCombatStartDialog` | C source | RELOC | GOLDTL `0x004d5940` | [`cut_RunCombatStartDialog.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunCombatStartDialog.c) |

## Notes

- Symbol names and roles disagree: cut_CombatDefenderEntity is the party at cutscene +0x34 whose team list is +0xc0, spawns at dummy_OFFENSE_ENTRY and receives the plunder, so it acts as the aggressor. cut_CombatAttackerEntity (+0x38, team list +0x80, dummy_DEFENSE_ENTRY) is the party under attack. The machines call them party one (aggressor) and party two (attacked).
- The escape page prints 10, 50 and 80 percent of the goods value (cut_RunCombatStartDialog.c:240) but the third line hands over 90 percent (line 281). Acceptance chances are 1 in 90, 41 in 90 and 81 in 90.
- After a right click on the escape page the function returns 0 without setting cut_CombatResolved, so the caller still runs the battle round; the model sends this path to the battle state.
- The return value is ignored by cut_RunCombatCutscene; only cut_CombatResolved and cut_PlunderedAmount are read.
- Texts 0x112e to 0x1143 were read from the game's text data (Text_K_Kampf, keys _K_B1_EVENT_* for the aggressor and _K_B2A_* for the victim). The victim's choices are worded as leaving goods behind to escape, not as a ransom; 0x1131 and 0x113e name the escort training from 0x1128..0x112c (very poorly .. excellently).
- GOLD uses button action 0 for accept, GOLDTL and GOLDDETL use 2.
