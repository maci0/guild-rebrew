# Room menus, room types below 0x100

Generated from [`data/game-rules/gebaeude-room-menus-low.json`](../../data/game-rules/gebaeude-room-menus-low.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Buildings, goods and the market](map-game-rules-economy.md) / [Gebaeude (building) visit](gebaeude-visit.md) / [Room menu dispatcher](gebaeude-visit-room-dispatch.md)

Half of the room type switch in gm_RunGebaeudeVisit: which interior menu opens for room types below 0x100 (residence rooms, tavern table, church, dungeon, guard rooms, workshops).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gebaeude-room-menus-low)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 30 | 56 | `*(u16*) room_object` |

Reviewed: a second reader compared every transition with the code.

![Room menus, room types below 0x100](../../svg/game-rules/gebaeude-room-menus-low.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Switch on room type" as s1
    state "0x13 CharacterActionsHud" as s2
    state "0x14 SabotageActionsHud" as s3
    state "0x16 WeinschrankMenu" as s4
    state "0x15 RhetoricActionsHud" as s5
    state "0x17 SocialActionsHud" as s6
    state "0x18 GeliebteHud" as s7
    state "0x1f WirtshausTableMenu" as s8
    state "0x74 TutorialSchmiedeHud" as s9
    state "0x85 TischlereiInteriorHud" as s10
    state "0xcf MixingProductionMenu" as s11
    state "0xd6 IdleBuildingInterior0xd6" as s12
    state "0xdd AlchemistCreatureHud" as s13
    state "0x9b SteinmetzMenu" as s14
    state "0xa5 BankContactMenu" as s15
    state "0xe5 / 0xe6 KircheMenu" as s16
    state "0xf0 KircheAltarMenu" as s17
    state "0xb7 KerkerplanHotspot" as s18
    state "0xba KerkermeisterMenu" as s19
    state "0xbb IdleBuildingInterior0xbb" as s20
    state "0x54 RaeuberlagerMenu" as s21
    state "0x4d IdleBuildingInterior0x4d" as s22
    state "0x5c WachstubeMenu" as s23
    state "0x60 WachstubeRegenMenu" as s24
    state "0x65 KerkerZelleMenu" as s25
    state "0xf2 BeichtstuhlMenu" as s26
    state "0xf7 SchreibstubeMenu" as s27
    state "Not in this range" as s28
    state "Menu returned" as s29
    [*] --> s0
    s0 --> s1: enter-room
    s29 --> s1: enter-room
    s1 --> s2: [room == 0x13]
    s2 --> s29: leave-room
    s1 --> s3: [room == 0x14]
    s3 --> s29: leave-room
    s1 --> s4: [room == 0x16]
    s4 --> s29: leave-room
    s1 --> s5: [room == 0x15]
    s5 --> s29: leave-room
    s1 --> s6: [room == 0x17]
    s6 --> s29: leave-room
    s1 --> s7: [room == 0x18]
    s7 --> s29: leave-room
    s1 --> s8: [room == 0x1f]
    s8 --> s29: leave-room
    s1 --> s9: [room == 0x74]
    s9 --> s29: leave-room
    s1 --> s10: [room == 0x85]
    s10 --> s29: leave-room
    s1 --> s11: [room == 0xcf]
    s11 --> s29: leave-room
    s1 --> s12: [room == 0xd6]
    s12 --> s29: leave-room
    s1 --> s13: [room == 0xdd]
    s13 --> s29: leave-room
    s1 --> s14: [room == 0x9b]
    s14 --> s29: leave-room
    s1 --> s15: [room == 0xa5]
    s15 --> s29: leave-room
    s1 --> s16: [room == 0xe5 || room == 0xe6]
    s16 --> s29: leave-room
    s1 --> s17: [room == 0xf0]
    s17 --> s29: leave-room
    s1 --> s18: [room == 0xb7]
    s18 --> s29: leave-room
    s1 --> s19: [room == 0xba]
    s19 --> s29: leave-room
    s1 --> s20: [room == 0xbb]
    s20 --> s29: leave-room
    s1 --> s21: [room == 0x54]
    s21 --> s29: leave-room
    s1 --> s22: [room == 0x4d]
    s22 --> s29: leave-room
    s1 --> s23: [room == 0x5c]
    s23 --> s29: leave-room
    s1 --> s24: [room == 0x60]
    s24 --> s29: leave-room
    s1 --> s25: [room == 0x65]
    s25 --> s29: leave-room
    s1 --> s26: [room == 0xf2]
    s26 --> s29: leave-room
    s1 --> s27: [room == 0xf7]
    s27 --> s29: leave-room
    s1 --> s28
    s28 --> s29
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No room menu of this range is open. |  |
| Switch on room type |  | choice | The room object type decides which menu the player gets. |  |
| 0x13 CharacterActionsHud | `0x13` | normal | The player is in character actions of the residence; d2_RunCharacterActionsHud runs its HUD until the player moves on. |  |
| 0x14 SabotageActionsHud | `0x14` | normal | The player is in sabotage actions; d2_RunSabotageActionsHud runs its HUD until the player moves on. |  |
| 0x16 WeinschrankMenu | `0x16` | normal | The player is in the Weinschrank (wine cabinet); d2_RunWeinschrankMenu runs its HUD until the player moves on. |  |
| 0x15 RhetoricActionsHud | `0x15` | normal | The player is in rhetoric actions; d2_RunRhetoricActionsHud runs its HUD until the player moves on. |  |
| 0x17 SocialActionsHud | `0x17` | normal | The player is in social actions; d2_RunSocialActionsHud runs its HUD until the player moves on. |  |
| 0x18 GeliebteHud | `0x18` | normal | The player is in the Geliebte (lover); d2_RunGeliebteHud runs its HUD until the player moves on. |  |
| 0x1f WirtshausTableMenu | `0x1f` | normal | The player is in a Wirtshaus (tavern) table; d2_RunWirtshausTableMenu runs its HUD until the player moves on. |  |
| 0x74 TutorialSchmiedeHud | `0x74` | normal | The player is in the tutorial Schmiede (smithy); d2_RunTutorialSchmiedeHud runs its HUD until the player moves on. |  |
| 0x85 TischlereiInteriorHud | `0x85` | normal | The player is in the Tischlerei (joinery); d2_RunTischlereiInteriorHud runs its HUD until the player moves on. |  |
| 0xcf MixingProductionMenu | `0xcf` | normal | The player is in a mixing production room; d2_RunMixingProductionMenu runs its HUD until the player moves on. |  |
| 0xd6 IdleBuildingInterior0xd6 | `0xd6` | normal | The player is in a room without actions (type 0xd6); d2_RunIdleBuildingInterior0xd6 runs its HUD until the player moves on. |  |
| 0xdd AlchemistCreatureHud | `0xdd` | normal | The player is in the alchemist creature room; d2_RunAlchemistCreatureHud runs its HUD until the player moves on. |  |
| 0x9b SteinmetzMenu | `0x9b` | normal | The player is in the Steinmetz (stonemason); d2_RunSteinmetzMenu runs its HUD until the player moves on. |  |
| 0xa5 BankContactMenu | `0xa5` | normal | The player is in the bank counter; d2_RunBankContactMenu runs its HUD until the player moves on. |  |
| 0xe5 / 0xe6 KircheMenu | `0xe5, 0xe6` | normal | The player is in the Kirche (church) nave; d2_RunKircheMenu runs its HUD until the player moves on. |  |
| 0xf0 KircheAltarMenu | `0xf0` | normal | The player is in the church altar; d2_RunKircheAltarMenu runs its HUD until the player moves on. |  |
| 0xb7 KerkerplanHotspot | `0xb7` | normal | The player is in the Kerker (dungeon) plan; d2_RunKerkerplanHotspot runs its HUD until the player moves on. |  |
| 0xba KerkermeisterMenu | `0xba` | normal | The player is in the Kerkermeister (jailer); d2_RunKerkermeisterMenu runs its HUD until the player moves on. |  |
| 0xbb IdleBuildingInterior0xbb | `0xbb` | normal | The player is in a room without actions (type 0xbb); d2_RunIdleBuildingInterior0xbb runs its HUD until the player moves on. |  |
| 0x54 RaeuberlagerMenu | `0x54` | normal | The player is in the Raeuberlager (robber camp); d2_RunRaeuberlagerMenu runs its HUD until the player moves on. |  |
| 0x4d IdleBuildingInterior0x4d | `0x4d` | normal | The player is in a room without actions (type 0x4d); d2_RunIdleBuildingInterior0x4d runs its HUD until the player moves on. |  |
| 0x5c WachstubeMenu | `0x5c` | normal | The player is in the Wachstube (guard room); d2_RunWachstubeMenu runs its HUD until the player moves on. |  |
| 0x60 WachstubeRegenMenu | `0x60` | normal | The player is in the guard room recovery spot; d2_RunWachstubeRegenMenu runs its HUD until the player moves on. |  |
| 0x65 KerkerZelleMenu | `0x65` | normal | The player is in a dungeon cell; d2_RunKerkerZelleMenu runs its HUD until the player moves on. |  |
| 0xf2 BeichtstuhlMenu | `0xf2` | normal | The player is in the Beichtstuhl (confessional); d2_RunBeichtstuhlMenu runs its HUD until the player moves on. |  |
| 0xf7 SchreibstubeMenu | `0xf7` | normal | The player is in the Schreibstube (scriptorium); d2_RunSchreibstubeMenu runs its HUD until the player moves on. |  |
| Not in this range |  | choice | The room type belongs to the other half of the switch or to the default case. |  |
| Menu returned |  | normal | Control is back in the visit loop, which cleans up the room scene. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | enter-room |  | Switch on room type | The visit loop reaches a room of this range. |  |  | `gm_RunGebaeudeVisit.c:218` |
| 1 | Menu returned | enter-room |  | Switch on room type | The visit loop reaches the next room of this range. |  |  | `gm_RunGebaeudeVisit.c:218` |
| 2 | Switch on room type | automatic | `room == 0x13` | 0x13 CharacterActionsHud | Room type 0x13 is character actions of the residence. |  | `d2_RunCharacterActionsHud` | `gm_RunGebaeudeVisit.c:219` |
| 3 | 0x13 CharacterActionsHud | leave-room |  | Menu returned | The player leaves character actions of the residence for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:220` |
| 4 | Switch on room type | automatic | `room == 0x14` | 0x14 SabotageActionsHud | Room type 0x14 is sabotage actions. |  | `d2_RunSabotageActionsHud` | `gm_RunGebaeudeVisit.c:222` |
| 5 | 0x14 SabotageActionsHud | leave-room |  | Menu returned | The player leaves sabotage actions for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:223` |
| 6 | Switch on room type | automatic | `room == 0x16` | 0x16 WeinschrankMenu | Room type 0x16 is the Weinschrank (wine cabinet). |  | `d2_RunWeinschrankMenu` | `gm_RunGebaeudeVisit.c:225` |
| 7 | 0x16 WeinschrankMenu | leave-room |  | Menu returned | The player leaves the Weinschrank (wine cabinet) for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:226` |
| 8 | Switch on room type | automatic | `room == 0x15` | 0x15 RhetoricActionsHud | Room type 0x15 is rhetoric actions. |  | `d2_RunRhetoricActionsHud` | `gm_RunGebaeudeVisit.c:228` |
| 9 | 0x15 RhetoricActionsHud | leave-room |  | Menu returned | The player leaves rhetoric actions for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:229` |
| 10 | Switch on room type | automatic | `room == 0x17` | 0x17 SocialActionsHud | Room type 0x17 is social actions. |  | `d2_RunSocialActionsHud` | `gm_RunGebaeudeVisit.c:231` |
| 11 | 0x17 SocialActionsHud | leave-room |  | Menu returned | The player leaves social actions for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:232` |
| 12 | Switch on room type | automatic | `room == 0x18` | 0x18 GeliebteHud | Room type 0x18 is the Geliebte (lover). |  | `d2_RunGeliebteHud` | `gm_RunGebaeudeVisit.c:234` |
| 13 | 0x18 GeliebteHud | leave-room |  | Menu returned | The player leaves the Geliebte (lover) for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:235` |
| 14 | Switch on room type | automatic | `room == 0x1f` | 0x1f WirtshausTableMenu | Room type 0x1f is a Wirtshaus (tavern) table. |  | `d2_RunWirtshausTableMenu` | `gm_RunGebaeudeVisit.c:237` |
| 15 | 0x1f WirtshausTableMenu | leave-room |  | Menu returned | The player leaves a Wirtshaus (tavern) table for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:238` |
| 16 | Switch on room type | automatic | `room == 0x74` | 0x74 TutorialSchmiedeHud | Room type 0x74 is the tutorial Schmiede (smithy). |  | `d2_RunTutorialSchmiedeHud` | `gm_RunGebaeudeVisit.c:240` |
| 17 | 0x74 TutorialSchmiedeHud | leave-room |  | Menu returned | The player leaves the tutorial Schmiede (smithy) for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:241` |
| 18 | Switch on room type | automatic | `room == 0x85` | 0x85 TischlereiInteriorHud | Room type 0x85 is the Tischlerei (joinery). |  | `d2_RunTischlereiInteriorHud` | `gm_RunGebaeudeVisit.c:243` |
| 19 | 0x85 TischlereiInteriorHud | leave-room |  | Menu returned | The player leaves the Tischlerei (joinery) for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:244` |
| 20 | Switch on room type | automatic | `room == 0xcf` | 0xcf MixingProductionMenu | Room type 0xcf is a mixing production room. |  | `d2_RunMixingProductionMenu` | `gm_RunGebaeudeVisit.c:246` |
| 21 | 0xcf MixingProductionMenu | leave-room |  | Menu returned | The player leaves a mixing production room for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:247` |
| 22 | Switch on room type | automatic | `room == 0xd6` | 0xd6 IdleBuildingInterior0xd6 | Room type 0xd6 is a room without actions (type 0xd6). |  | `d2_RunIdleBuildingInterior0xd6` | `gm_RunGebaeudeVisit.c:249` |
| 23 | 0xd6 IdleBuildingInterior0xd6 | leave-room |  | Menu returned | The player leaves a room without actions (type 0xd6) for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:250` |
| 24 | Switch on room type | automatic | `room == 0xdd` | 0xdd AlchemistCreatureHud | Room type 0xdd is the alchemist creature room. |  | `d2_RunAlchemistCreatureHud` | `gm_RunGebaeudeVisit.c:252` |
| 25 | 0xdd AlchemistCreatureHud | leave-room |  | Menu returned | The player leaves the alchemist creature room for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:253` |
| 26 | Switch on room type | automatic | `room == 0x9b` | 0x9b SteinmetzMenu | Room type 0x9b is the Steinmetz (stonemason). |  | `d2_RunSteinmetzMenu` | `gm_RunGebaeudeVisit.c:255` |
| 27 | 0x9b SteinmetzMenu | leave-room |  | Menu returned | The player leaves the Steinmetz (stonemason) for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:256` |
| 28 | Switch on room type | automatic | `room == 0xa5` | 0xa5 BankContactMenu | Room type 0xa5 is the bank counter. |  | `d2_RunBankContactMenu` | `gm_RunGebaeudeVisit.c:258` |
| 29 | 0xa5 BankContactMenu | leave-room |  | Menu returned | The player leaves the bank counter for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:259` |
| 30 | Switch on room type | automatic | `room == 0xe5 \|\| room == 0xe6` | 0xe5 / 0xe6 KircheMenu | Room type 0xe5 or 0xe6 is the Kirche (church) nave. |  | `d2_RunKircheMenu` | `gm_RunGebaeudeVisit.c:261` |
| 31 | 0xe5 / 0xe6 KircheMenu | leave-room |  | Menu returned | The player leaves the Kirche (church) nave for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:263` |
| 32 | Switch on room type | automatic | `room == 0xf0` | 0xf0 KircheAltarMenu | Room type 0xf0 is the church altar. |  | `d2_RunKircheAltarMenu` | `gm_RunGebaeudeVisit.c:265` |
| 33 | 0xf0 KircheAltarMenu | leave-room |  | Menu returned | The player leaves the church altar for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:266` |
| 34 | Switch on room type | automatic | `room == 0xb7` | 0xb7 KerkerplanHotspot | Room type 0xb7 is the Kerker (dungeon) plan. |  | `d2_RunKerkerplanHotspot` | `gm_RunGebaeudeVisit.c:268` |
| 35 | 0xb7 KerkerplanHotspot | leave-room |  | Menu returned | The player leaves the Kerker (dungeon) plan for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:269` |
| 36 | Switch on room type | automatic | `room == 0xba` | 0xba KerkermeisterMenu | Room type 0xba is the Kerkermeister (jailer). |  | `d2_RunKerkermeisterMenu` | `gm_RunGebaeudeVisit.c:271` |
| 37 | 0xba KerkermeisterMenu | leave-room |  | Menu returned | The player leaves the Kerkermeister (jailer) for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:272` |
| 38 | Switch on room type | automatic | `room == 0xbb` | 0xbb IdleBuildingInterior0xbb | Room type 0xbb is a room without actions (type 0xbb). |  | `d2_RunIdleBuildingInterior0xbb` | `gm_RunGebaeudeVisit.c:274` |
| 39 | 0xbb IdleBuildingInterior0xbb | leave-room |  | Menu returned | The player leaves a room without actions (type 0xbb) for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:275` |
| 40 | Switch on room type | automatic | `room == 0x54` | 0x54 RaeuberlagerMenu | Room type 0x54 is the Raeuberlager (robber camp). |  | `d2_RunRaeuberlagerMenu` | `gm_RunGebaeudeVisit.c:277` |
| 41 | 0x54 RaeuberlagerMenu | leave-room |  | Menu returned | The player leaves the Raeuberlager (robber camp) for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:278` |
| 42 | Switch on room type | automatic | `room == 0x4d` | 0x4d IdleBuildingInterior0x4d | Room type 0x4d is a room without actions (type 0x4d). |  | `d2_RunIdleBuildingInterior0x4d` | `gm_RunGebaeudeVisit.c:280` |
| 43 | 0x4d IdleBuildingInterior0x4d | leave-room |  | Menu returned | The player leaves a room without actions (type 0x4d) for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:281` |
| 44 | Switch on room type | automatic | `room == 0x5c` | 0x5c WachstubeMenu | Room type 0x5c is the Wachstube (guard room). |  | `d2_RunWachstubeMenu` | `gm_RunGebaeudeVisit.c:283` |
| 45 | 0x5c WachstubeMenu | leave-room |  | Menu returned | The player leaves the Wachstube (guard room) for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:284` |
| 46 | Switch on room type | automatic | `room == 0x60` | 0x60 WachstubeRegenMenu | Room type 0x60 is the guard room recovery spot. |  | `d2_RunWachstubeRegenMenu` | `gm_RunGebaeudeVisit.c:286` |
| 47 | 0x60 WachstubeRegenMenu | leave-room |  | Menu returned | The player leaves the guard room recovery spot for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:287` |
| 48 | Switch on room type | automatic | `room == 0x65` | 0x65 KerkerZelleMenu | Room type 0x65 is a dungeon cell. |  | `d2_RunKerkerZelleMenu` | `gm_RunGebaeudeVisit.c:289` |
| 49 | 0x65 KerkerZelleMenu | leave-room |  | Menu returned | The player leaves a dungeon cell for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:290` |
| 50 | Switch on room type | automatic | `room == 0xf2` | 0xf2 BeichtstuhlMenu | Room type 0xf2 is the Beichtstuhl (confessional). |  | `d2_RunBeichtstuhlMenu` | `gm_RunGebaeudeVisit.c:292` |
| 51 | 0xf2 BeichtstuhlMenu | leave-room |  | Menu returned | The player leaves the Beichtstuhl (confessional) for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:293` |
| 52 | Switch on room type | automatic | `room == 0xf7` | 0xf7 SchreibstubeMenu | Room type 0xf7 is the Schreibstube (scriptorium). |  | `d2_RunSchreibstubeMenu` | `gm_RunGebaeudeVisit.c:316` |
| 53 | 0xf7 SchreibstubeMenu | leave-room |  | Menu returned | The player leaves the Schreibstube (scriptorium) for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:317` |
| 54 | Switch on room type | automatic |  | Not in this range | No case of this range matches the room type. |  |  | `gm_RunGebaeudeVisit.c:346` |
| 55 | Not in this range | automatic |  | Menu returned | The room is handled by the sibling machine or by the default interior. |  |  | `gm_RunGebaeudeVisit.c:346` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter-room` | Room scene ready | gm_RunGebaeudeVisit reaches its switch. |
| `leave-room` | Room HUD returns | The player picked another room or the exit. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `room` | input | int | 19 | 0..767 | Type id of the room object the player is in. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_RunGebaeudeVisit` | C source | RELOC | GOLDTL `0x005a76b0` | [`gm_RunGebaeudeVisit.c`](../../../../src/Develop/DieGildeAddOn/game/gm_RunGebaeudeVisit.c) |

## Notes

- The glosses of the room menus come from the callee names; the menus themselves belong to the UI slice.
