# Room menus, room types 0x100 and above

Generated from [`data/game-rules/gebaeude-room-menus-high.json`](../../data/game-rules/gebaeude-room-menus-high.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Buildings, goods and the market](map-game-rules-economy.md) / [Gebaeude (building) visit](gebaeude-visit.md) / [Room menu dispatcher](gebaeude-visit-room-dispatch.md)

Half of the room type switch in gm_RunGebaeudeVisit: which interior menu opens for room types from 0x100 (town hall, guild hall, customs, tavern host, brewery, alchemist, tailor, residence extras).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gebaeude-room-menus-high)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 20 | 36 | `*(u16*) room_object` |

Reviewed: a second reader compared every transition with the code.

![Room menus, room types 0x100 and above](../../svg/game-rules/gebaeude-room-menus-high.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Switch on room type" as s1
    state "0x118 ParfumerieProductionMenu" as s2
    state "0x120 WirtshausContactMenu" as s3
    state "0x12e BrauenMenu" as s4
    state "0x10e RathausMenu" as s5
    state "0x110 RathausCouncilMenu" as s6
    state "0x114 StadtkasseMenu" as s7
    state "0x137 ZunftLevel2Menu" as s8
    state "0x138 ZunftPreismanipMenu" as s9
    state "0x139 ZunftMenu" as s10
    state "0x145 WachhofRegenMenu" as s11
    state "0x146 ZollamtMenu" as s12
    state "0x14c RazziaWacheMenu" as s13
    state "0x24b AlchemistMenu" as s14
    state "0x29e SchneiderMenu" as s15
    state "0x266 DomizilKabinettMenu" as s16
    state "0x256 DomizilKanoneMenu" as s17
    state "Not in this range" as s18
    state "Menu returned" as s19
    [*] --> s0
    s0 --> s1: enter-room
    s19 --> s1: enter-room
    s1 --> s2: [room == 0x118]
    s2 --> s19: leave-room
    s1 --> s3: [room == 0x120]
    s3 --> s19: leave-room
    s1 --> s4: [room == 0x12e]
    s4 --> s19: leave-room
    s1 --> s5: [room == 0x10e]
    s5 --> s19: leave-room
    s1 --> s6: [room == 0x110]
    s6 --> s19: leave-room
    s1 --> s7: [room == 0x114]
    s7 --> s19: leave-room
    s1 --> s8: [room == 0x137]
    s8 --> s19: leave-room
    s1 --> s9: [room == 0x138]
    s9 --> s19: leave-room
    s1 --> s10: [room == 0x139]
    s10 --> s19: leave-room
    s1 --> s11: [room == 0x145]
    s11 --> s19: leave-room
    s1 --> s12: [room == 0x146]
    s12 --> s19: leave-room
    s1 --> s13: [room == 0x14c]
    s13 --> s19: leave-room
    s1 --> s14: [room == 0x24b]
    s14 --> s19: leave-room
    s1 --> s15: [room == 0x29e]
    s15 --> s19: leave-room
    s1 --> s16: [room == 0x266]
    s16 --> s19: leave-room
    s1 --> s17: [room == 0x256]
    s17 --> s19: leave-room
    s1 --> s18
    s18 --> s19
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No room menu of this range is open. |  |
| Switch on room type |  | choice | The room object type decides which menu the player gets. |  |
| 0x118 ParfumerieProductionMenu | `0x118` | normal | The player is in the perfumery production room; d2_RunParfumerieProductionMenu runs its HUD until the player moves on. |  |
| 0x120 WirtshausContactMenu | `0x120` | normal | The player is in the tavern host; d2_RunWirtshausContactMenu runs its HUD until the player moves on. |  |
| 0x12e BrauenMenu | `0x12e` | normal | The player is in the brewing room; d2_RunBrauenMenu runs its HUD until the player moves on. |  |
| 0x10e RathausMenu | `0x10e` | normal | The player is in the Rathaus (town hall) hall; d2_RunRathausMenu runs its HUD until the player moves on. |  |
| 0x110 RathausCouncilMenu | `0x110` | normal | The player is in the town hall council chamber; d2_RunRathausCouncilMenu runs its HUD until the player moves on. |  |
| 0x114 StadtkasseMenu | `0x114` | normal | The player is in the Stadtkasse (town treasury); d2_RunStadtkasseMenu runs its HUD until the player moves on. |  |
| 0x137 ZunftLevel2Menu | `0x137` | normal | The player is in the Zunft (guild) hall, second level; d2_RunZunftLevel2Menu runs its HUD until the player moves on. |  |
| 0x138 ZunftPreismanipMenu | `0x138` | normal | The player is in guild price manipulation; d2_RunZunftPreismanipMenu runs its HUD until the player moves on. |  |
| 0x139 ZunftMenu | `0x139` | normal | The player is in the guild hall; d2_RunZunftMenu runs its HUD until the player moves on. |  |
| 0x145 WachhofRegenMenu | `0x145` | normal | The player is in the Wachhof (guard yard) recovery spot; d2_RunWachhofRegenMenu runs its HUD until the player moves on. |  |
| 0x146 ZollamtMenu | `0x146` | normal | The player is in the Zollamt (customs office); d2_RunZollamtMenu runs its HUD until the player moves on. |  |
| 0x14c RazziaWacheMenu | `0x14c` | normal | The player is in the Razzia (raid) guard; d2_RunRazziaWacheMenu runs its HUD until the player moves on. |  |
| 0x24b AlchemistMenu | `0x24b` | normal | The player is in the alchemist; d2_RunAlchemistMenu runs its HUD until the player moves on. |  |
| 0x29e SchneiderMenu | `0x29e` | normal | The player is in the Schneider (tailor); d2_RunSchneiderMenu runs its HUD until the player moves on. |  |
| 0x266 DomizilKabinettMenu | `0x266` | normal | The player is in the Domizil (residence) cabinet; d2_RunDomizilKabinettMenu runs its HUD until the player moves on. |  |
| 0x256 DomizilKanoneMenu | `0x256` | normal | The player is in the residence cannon; d2_RunDomizilKanoneMenu runs its HUD until the player moves on. |  |
| Not in this range |  | choice | The room type belongs to the other half of the switch or to the default case. |  |
| Menu returned |  | normal | Control is back in the visit loop, which cleans up the room scene. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | enter-room |  | Switch on room type | The visit loop reaches a room of this range. |  |  | `gm_RunGebaeudeVisit.c:220` |
| 1 | Menu returned | enter-room |  | Switch on room type | The visit loop reaches the next room of this range. |  |  | `gm_RunGebaeudeVisit.c:220` |
| 2 | Switch on room type | automatic | `room == 0x118` | 0x118 ParfumerieProductionMenu | Room type 0x118 is the perfumery production room. |  | `d2_RunParfumerieProductionMenu` | `gm_RunGebaeudeVisit.c:297` |
| 3 | 0x118 ParfumerieProductionMenu | leave-room |  | Menu returned | The player leaves the perfumery production room for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:298` |
| 4 | Switch on room type | automatic | `room == 0x120` | 0x120 WirtshausContactMenu | Room type 0x120 is the tavern host. |  | `d2_RunWirtshausContactMenu` | `gm_RunGebaeudeVisit.c:300` |
| 5 | 0x120 WirtshausContactMenu | leave-room |  | Menu returned | The player leaves the tavern host for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:301` |
| 6 | Switch on room type | automatic | `room == 0x12e` | 0x12e BrauenMenu | Room type 0x12e is the brewing room. |  | `d2_RunBrauenMenu` | `gm_RunGebaeudeVisit.c:303` |
| 7 | 0x12e BrauenMenu | leave-room |  | Menu returned | The player leaves the brewing room for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:304` |
| 8 | Switch on room type | automatic | `room == 0x10e` | 0x10e RathausMenu | Room type 0x10e is the Rathaus (town hall) hall. |  | `d2_RunRathausMenu` | `gm_RunGebaeudeVisit.c:306` |
| 9 | 0x10e RathausMenu | leave-room |  | Menu returned | The player leaves the Rathaus (town hall) hall for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:307` |
| 10 | Switch on room type | automatic | `room == 0x110` | 0x110 RathausCouncilMenu | Room type 0x110 is the town hall council chamber. |  | `d2_RunRathausCouncilMenu` | `gm_RunGebaeudeVisit.c:309` |
| 11 | 0x110 RathausCouncilMenu | leave-room |  | Menu returned | The player leaves the town hall council chamber for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:310` |
| 12 | Switch on room type | automatic | `room == 0x114` | 0x114 StadtkasseMenu | Room type 0x114 is the Stadtkasse (town treasury). |  | `d2_RunStadtkasseMenu` | `gm_RunGebaeudeVisit.c:312` |
| 13 | 0x114 StadtkasseMenu | leave-room |  | Menu returned | The player leaves the Stadtkasse (town treasury) for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:313` |
| 14 | Switch on room type | automatic | `room == 0x137` | 0x137 ZunftLevel2Menu | Room type 0x137 is the Zunft (guild) hall, second level. |  | `d2_RunZunftLevel2Menu` | `gm_RunGebaeudeVisit.c:315` |
| 15 | 0x137 ZunftLevel2Menu | leave-room |  | Menu returned | The player leaves the Zunft (guild) hall, second level for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:316` |
| 16 | Switch on room type | automatic | `room == 0x138` | 0x138 ZunftPreismanipMenu | Room type 0x138 is guild price manipulation. |  | `d2_RunZunftPreismanipMenu` | `gm_RunGebaeudeVisit.c:321` |
| 17 | 0x138 ZunftPreismanipMenu | leave-room |  | Menu returned | The player leaves guild price manipulation for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:322` |
| 18 | Switch on room type | automatic | `room == 0x139` | 0x139 ZunftMenu | Room type 0x139 is the guild hall. |  | `d2_RunZunftMenu` | `gm_RunGebaeudeVisit.c:324` |
| 19 | 0x139 ZunftMenu | leave-room |  | Menu returned | The player leaves the guild hall for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:325` |
| 20 | Switch on room type | automatic | `room == 0x145` | 0x145 WachhofRegenMenu | Room type 0x145 is the Wachhof (guard yard) recovery spot. |  | `d2_RunWachhofRegenMenu` | `gm_RunGebaeudeVisit.c:327` |
| 21 | 0x145 WachhofRegenMenu | leave-room |  | Menu returned | The player leaves the Wachhof (guard yard) recovery spot for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:328` |
| 22 | Switch on room type | automatic | `room == 0x146` | 0x146 ZollamtMenu | Room type 0x146 is the Zollamt (customs office). |  | `d2_RunZollamtMenu` | `gm_RunGebaeudeVisit.c:330` |
| 23 | 0x146 ZollamtMenu | leave-room |  | Menu returned | The player leaves the Zollamt (customs office) for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:331` |
| 24 | Switch on room type | automatic | `room == 0x14c` | 0x14c RazziaWacheMenu | Room type 0x14c is the Razzia (raid) guard. |  | `d2_RunRazziaWacheMenu` | `gm_RunGebaeudeVisit.c:333` |
| 25 | 0x14c RazziaWacheMenu | leave-room |  | Menu returned | The player leaves the Razzia (raid) guard for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:334` |
| 26 | Switch on room type | automatic | `room == 0x24b` | 0x24b AlchemistMenu | Room type 0x24b is the alchemist. |  | `d2_RunAlchemistMenu` | `gm_RunGebaeudeVisit.c:336` |
| 27 | 0x24b AlchemistMenu | leave-room |  | Menu returned | The player leaves the alchemist for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:337` |
| 28 | Switch on room type | automatic | `room == 0x29e` | 0x29e SchneiderMenu | Room type 0x29e is the Schneider (tailor). |  | `d2_RunSchneiderMenu` | `gm_RunGebaeudeVisit.c:339` |
| 29 | 0x29e SchneiderMenu | leave-room |  | Menu returned | The player leaves the Schneider (tailor) for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:340` |
| 30 | Switch on room type | automatic | `room == 0x266` | 0x266 DomizilKabinettMenu | Room type 0x266 is the Domizil (residence) cabinet. |  | `d2_RunDomizilKabinettMenu` | `gm_RunGebaeudeVisit.c:342` |
| 31 | 0x266 DomizilKabinettMenu | leave-room |  | Menu returned | The player leaves the Domizil (residence) cabinet for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:343` |
| 32 | Switch on room type | automatic | `room == 0x256` | 0x256 DomizilKanoneMenu | Room type 0x256 is the residence cannon. |  | `d2_RunDomizilKanoneMenu` | `gm_RunGebaeudeVisit.c:345` |
| 33 | 0x256 DomizilKanoneMenu | leave-room |  | Menu returned | The player leaves the residence cannon for another room or the exit. |  |  | `gm_RunGebaeudeVisit.c:346` |
| 34 | Switch on room type | automatic |  | Not in this range | No case of this range matches the room type. |  |  | `gm_RunGebaeudeVisit.c:348` |
| 35 | Not in this range | automatic |  | Menu returned | The room is handled by the sibling machine or by the default interior. |  |  | `gm_RunGebaeudeVisit.c:348` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter-room` | Room scene ready | gm_RunGebaeudeVisit reaches its switch. |
| `leave-room` | Room HUD returns | The player picked another room or the exit. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `room` | input | int | 270 | 0..767 | Type id of the room object the player is in. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_RunGebaeudeVisit` | C source | RELOC | GOLDTL `0x005a76b0` | [`gm_RunGebaeudeVisit.c`](../../../../src/Develop/DieGildeAddOn/game/gm_RunGebaeudeVisit.c) |

## Notes

- The glosses of the room menus come from the callee names; the menus themselves belong to the UI slice.
