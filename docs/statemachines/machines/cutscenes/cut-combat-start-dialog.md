# Combat start dialog and ransom offer

Generated from [`data/cutscenes/cut-combat-start-dialog.json`](../../data/cutscenes/cut-combat-start-dialog.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md)

The form cutscenes\combat_start shown before a fight. A human aggressor confirms or calls off the attack. In a cart raid the victim may then hand over 10, 50 or 90 percent of the goods instead of fighting; the aggressor accepts by a dice roll. A computer victim decides by dice.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-combat-start-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 9 | 18 |  |

![Combat start dialog and ransom offer](../../svg/cutscenes/cut-combat-start-dialog.svg)

```mermaid
stateDiagram-v2
    state "Open form" as s0
    state "Aggressor confirms" as s1
    state "Who answers" as s2
    state "Victim's ransom page" as s3
    state "Computer victim decides" as s4
    state "Aggressor weighs the offer" as s5
    state "Fight" as s6
    state "Called off" as s7
    state "Bought off" as s8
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
    s3 --> s8: right-click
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
| Aggressor confirms |  | normal | The human aggressor reads what is attacked (cart count, guard hint and skill estimate for a raid, building and owner otherwise) and party one's fighters are drawn. |  |
| Who answers |  | choice | Decides whether a ransom offer follows. |  |
| Victim's ransom page |  | normal | The human victim sees the cart goods and three amounts computed as 10, 50 and 80 percent of their seasonal value, plus a fight line. |  |
| Computer victim decides |  | choice | A computer owner rolls whether and how much to offer. |  |
| Aggressor weighs the offer |  | choice | The dice decide whether the offer is enough. |  |
| Fight |  | final | The form closes and the battle follows. |  |
| Called off |  | final | The aggressor leaves without a fight. |  |
| Bought off |  | final | Goods changed hands and nobody fights. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Open form | automatic | `raider_human` | Aggressor confirms | A human aggressor must confirm first. |  | `d2_LoadForm` `d2_DrawCombatParticipants` | `cut_RunCombatStartDialog.c:94` |
| 1 | Open form | automatic |  | Who answers | A computer aggressor never backs out. |  |  | `cut_RunCombatStartDialog.c:167` |
| 2 | Aggressor confirms | accept |  | Who answers | The aggressor wants to fight. | `answer = 1` |  | `cut_RunCombatStartDialog.c:154` |
| 3 | Aggressor confirms | decline |  | Called off | The aggressor backs out; the fight is marked resolved. | `resolved = 1`<br>`answer = 0` |  | `cut_RunCombatStartDialog.c:158` |
| 4 | Who answers | automatic | `(flags & 1) && victim_human` | Victim's ransom page | A raided human cart owner may bargain. |  | `d2_DrawPartyStoreItems` `gm_GetSeasonPrice` | `cut_RunCombatStartDialog.c:167` |
| 5 | Who answers | automatic | `flags & 1` | Computer victim decides | A raided computer cart owner decides by dice. |  |  | `cut_RunCombatStartDialog.c:310` |
| 6 | Who answers | automatic |  | Fight | Building attacks and ambushes have no bargaining. |  | `d2_DestroyForm` | `cut_RunCombatStartDialog.c:355` |
| 7 | Victim's ransom page | pay10 |  | Aggressor weighs the offer | The victim offers a tenth. | `offer = 10` |  | `cut_RunCombatStartDialog.c:275` |
| 8 | Victim's ransom page | pay50 |  | Aggressor weighs the offer | The victim offers half. | `offer = 50` |  | `cut_RunCombatStartDialog.c:278` |
| 9 | Victim's ransom page | pay90 |  | Aggressor weighs the offer | The victim offers the largest amount. The page shows 80 percent, the code hands over 90. | `offer = 90` |  | `cut_RunCombatStartDialog.c:281` |
| 10 | Victim's ransom page | fight | `escorts > 0` | Fight | The victim chooses to fight. | `answer = 1` |  | `cut_RunCombatStartDialog.c:268` |
| 11 | Victim's ransom page | right-click |  | Bought off | The page is closed by right click. The return value is 0 but cut_CombatResolved stays clear. | `answer = 0` |  | `cut_RunCombatStartDialog.c:262` |
| 12 | Computer victim decides | automatic | `(escorts == 0 \|\| ai_roll5 > escort_level) && ai_roll4 == 0` | Aggressor weighs the offer | No escorts, or the 0..4 roll is above the escort level: offer 10 percent. | `offer = 10` |  | `cut_RunCombatStartDialog.c:327` |
| 13 | Computer victim decides | automatic | `(escorts == 0 \|\| ai_roll5 > escort_level) && ai_roll4 == 1` | Aggressor weighs the offer | Same test, roll 1: offer 90 percent. | `offer = 90` |  | `cut_RunCombatStartDialog.c:330` |
| 14 | Computer victim decides | automatic | `escorts == 0 \|\| ai_roll5 > escort_level` | Aggressor weighs the offer | Same test, roll 2 or 3: offer 50 percent. | `offer = 50` |  | `cut_RunCombatStartDialog.c:333` |
| 15 | Computer victim decides | automatic |  | Fight | The computer owner trusts its escort and fights. | `answer = 1` |  | `cut_RunCombatStartDialog.c:324` |
| 16 | Aggressor weighs the offer | automatic | `accept_roll + 10 <= offer` | Bought off | Accepted. The carts are plundered at the offered share and a human victim reads message 0x1142. | `resolved = 1`<br>`plundered = 1`<br>`answer = 0` | `cut_PlunderBuildingCarts` `d2_ShowMessageBox` | `cut_RunCombatStartDialog.c:283` |
| 17 | Aggressor weighs the offer | automatic |  | Fight | Refused. A human victim reads message 0x1143; for a computer victim the amount is set to -1. | `answer = 1`<br>`plundered = victim_human ? 0 : -1` | `d2_ShowMessageBox` | `cut_RunCombatStartDialog.c:298` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `accept` | aggressor confirms | The accept button (action 2 in GOLDTL and GOLDDETL, 0 in GOLD). |
| `decline` | aggressor calls it off | Button action 1 or a right click. |
| `pay10` | offer 10 percent | The victim clicks the first ransom line. |
| `pay50` | offer 50 percent | The victim clicks the second ransom line. |
| `pay90` | offer the third amount | The victim clicks the third ransom line. |
| `fight` | refuse to pay | The victim clicks the fight line (hidden when there are no escorts). |
| `right-click` | right click | The victim closes the offer page without choosing. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flags` | input | int | 1 | 1 = cart raid, 2 = building attack, 4 = mountain pass ambush | Fight type byte at cutscene +0x7c. |
| `raider_human` | input | bool | 1 |  | Party one (the aggressor) has entity kind 6, a human player. |
| `victim_human` | input | bool | 0 |  | Party two (the attacked side) has entity kind 6, a human player. |
| `escorts` | input | int | 2 | 0..16 | Number of fighters in party two's team list (+0x80). |
| `escort_level` | input | int | 0 | 0..4 | Field +0x110 of the cutscene. Dialog texts treat it as whether the carts are guarded; a computer victim fights when a 0..4 roll is not above it. |
| `ai_roll5` | input | int | 0 | 0..4 | gm_RandomMod(5) of the computer victim. |
| `ai_roll4` | input | int | 0 | 0..3 | gm_RandomMod(4) that picks the computer victim's offer. |
| `accept_roll` | input | int | 0 | 0..89 | gm_RandomMod(90). The offer is accepted when roll + 10 is not above the offered percent. |
| `offer` | internal | int | 0 | 10 = smallest offer, 50 = half, 90 = nearly all | Percent of the cart goods offered as ransom. |
| `resolved` | output | bool | 0 |  | cut_CombatResolved: no battle will be fought. |
| `plundered` | output | int | 0 | -1..1 | cut_PlunderedAmount. 1 here stands for the value returned by cut_PlunderBuildingCarts, -1 for a refused computer offer. |
| `answer` | output | int | 1 | 0 = no fight, 1 = fight | Return value: 1 fight, 0 no fight. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_RunCombatStartDialog` | C source | RELOC | GOLDTL `0x004d5940` | [`cut_RunCombatStartDialog.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunCombatStartDialog.c) |

## Notes

- Symbol names and roles disagree: cut_CombatDefenderEntity is the party at cutscene +0x34 whose team list is +0xc0, spawns at dummy_OFFENSE_ENTRY and receives the plunder, so it acts as the aggressor. cut_CombatAttackerEntity (+0x38, team list +0x80, dummy_DEFENSE_ENTRY) is the party under attack. The machines call them party one (aggressor) and party two (attacked).
- The ransom page prints 10, 50 and 80 percent of the goods value (cut_RunCombatStartDialog.c:242) but the third line hands over 90 percent (line 281). Acceptance chances are 1 in 90, 41 in 90 and 81 in 90.
- After a right click on the ransom page the function returns 0 without setting cut_CombatResolved, so the caller still runs the battle round. The state name bought_off is kept only for the return value.
- The return value is ignored by cut_RunCombatCutscene; only cut_CombatResolved and cut_PlunderedAmount are read.
- Text ids 0x112e to 0x1143 were not read from the string table; meanings come from their arguments.
- GOLD uses button action 0 for accept, GOLDTL and GOLDDETL use 2.
