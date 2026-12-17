# Building action target pickers

Generated from [`data/ui/ui-d2-target-select-launch.json`](../../data/ui/ui-d2-target-select-launch.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Orders and intrigue dialogs](map-ui-intrigue.md)

Entry points of building actions that first need a target. Each one refuses when the building's owner is blocked, then opens a picker with its own filter and hands the pick to its own follow up dialog. Afterwards the HUD is restored.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-target-select-launch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Building action target pickers](../../svg/ui/ui-d2-target-select-launch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No picker" as s0
    state "Owner check and routing" as s1
    state "City map picker" as s2
    state "Graveyard picker" as s3
    [*] --> s0
    s0 --> s1: start
    s1 --> s0: [blocked || !has_building]
    s1 --> s2: [action == 0]
    s1 --> s2: [action == 1]
    s1 --> s2: [action == 2 && is_town_watch]
    s1 --> s2: [action == 2]
    s1 --> s2: [action == 3]
    s1 --> s3: [action == 4]
    s1 --> s0
    s2 --> s0: picker-closed
    s3 --> s0: picker-closed
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No picker |  | initial | The building panel is in control. |  |
| Owner check and routing |  | choice | The owner check runs and the action picks its picker. |  |
| City map picker |  | normal | The scrollable city map is open as a target picker (see ui-d2-city-scroll-map-dialog). | [City scroll map dialog](ui-d2-city-scroll-map-dialog.md) |
| Graveyard picker |  | normal | The grave list of the graveyard is open. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No picker | start |  | Owner check and routing | An action entry point is called for a building. |  |  | `d2_StartEinbruchTargetSelect.c:33` |
| 1 | Owner check and routing | automatic | `blocked \|\| !has_building` | No picker | The owner is blocked or no building was given, so nothing opens. |  |  | `d2_StartEinbruchTargetSelect.c:33` |
| 2 | Owner check and routing | automatic | `action == 0` | City map picker | Einbruch: buildings matching filter 0xa07443b4 can be picked, title text 0x19e2, and the pick goes to d2_ConfirmEinbruch. |  | `d2_InitPlayerBar` `io_FormatTextBuffer` `d2_RunCityScrollMapDialog` `d2_ConfirmEinbruch` | `d2_StartEinbruchTargetSelect.c:47` |
| 3 | Owner check and routing | automatic | `action == 1` | City map picker | Raubzug: buildings matching filter 0xa07443a0 can be picked, title text 0x1a83, and the pick opens d2_OpenRaubzugDialog. |  | `d2_InitPlayerBar` `io_FormatTextBuffer` `d2_RunCityScrollMapDialog` `d2_OpenRaubzugDialog` | `d2_StartRaubzugTargetSelect.c:43` |
| 4 | Owner check and routing | automatic | `action == 2 && is_town_watch` | City map picker | Spy from a town watch building (category 0x13): filter 0x90010 without the extra flag, title text 0x19f6 'Which building do you want to scout?', then d2_ShowThievesGuildSpyDialog. |  | `d2_InitPlayerBar` `io_FormatTextBuffer` `d2_RunCityScrollMapDialog` `d2_ShowThievesGuildSpyDialog` | `d2_StartThievesGuildSpyPicker.c:41` |
| 5 | Owner check and routing | automatic | `action == 2` | City map picker | Spy from another building: filter 0xa7fd43b4 with category 0x20 in the extra word, title text 0x19f6, then d2_ShowThievesGuildSpyDialog. |  | `d2_InitPlayerBar` `io_FormatTextBuffer` `d2_RunCityScrollMapDialog` `d2_ShowThievesGuildSpyDialog` | `d2_StartThievesGuildSpyPicker.c:45` |
| 6 | Owner check and routing | automatic | `action == 3` | City map picker | Zollkasse: filter 0xa0744300, any size, and the pick goes to d2_SelectBetriebsPruefungTarget (business audit target). |  | `d2_InitPlayerBar` `d2_RunCityScrollMapDialog` `d2_SelectBetriebsPruefungTarget` | `d2_StartZollkasseTargetSelect.c:33` |
| 7 | Owner check and routing | automatic | `action == 4` | Graveyard picker | Grabpflege: the graveyard picker opens in mode 1 and the pick goes to d2_ConfirmGrabpflege. |  | `d2_RunGraveyardPickerDialog` `d2_ConfirmGrabpflege` | `d2_StartGrabpflege.c:21` |
| 8 | Owner check and routing | automatic |  | No picker | Unknown action value: nothing opens. |  |  | `d2_StartEinbruchTargetSelect.c:33` |
| 9 | City map picker | picker-closed |  | No picker | The HUD is restored and the object selection is cleared. |  | `d2_RestoreHudAfterDialog` `sv_ClearObjectSelection` | `d2_StartEinbruchTargetSelect.c:48` |
| 10 | Graveyard picker | picker-closed |  | No picker | Camera and UI mode are ended. |  | `d3_EndCameraAndUiMode` | `d2_StartGrabpflege.c:28` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | d2_Start...(building) | The player presses the action button in a building panel. |
| `picker-closed` | picker returns | The map or list picker and any follow up dialog have closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `action` | input | int | 0 | 0 = Einbruch (burglary), 1 = Raubzug (raid), 2 = Spy, 3 = Zollkasse (customs till), 4 = Grabpflege (grave care) | Which entry point was called. |
| `blocked` | input | bool | 0 |  | d2_CheckOwnerBlocked(building) is nonzero: the building's master runs the business and the player is told 'X is taking care of that!' (see character-script-flag). |
| `has_building` | input | bool | 1 |  | The building pointer is not null. |
| `is_town_watch` | input | bool | 0 |  | Spy only: the building's prototype category is 0x13, the town watch buildings (Guard House, Town Watch, Garrison in A_Geb.dat). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_StartEinbruchTargetSelect` | C source | RELOC | GOLDTL `0x005ad5a0` | [`d2_StartEinbruchTargetSelect.c`](../../../../src/Develop/Units/d2.v1/d2_StartEinbruchTargetSelect.c) |
| `d2_StartRaubzugTargetSelect` | C source | RELOC | GOLDTL `0x0059dc50` | [`d2_StartRaubzugTargetSelect.c`](../../../../src/Develop/Units/d2.v1/d2_StartRaubzugTargetSelect.c) |
| `d2_StartThievesGuildSpyPicker` | C source | RELOC | GOLDTL `0x005ad950` | [`d2_StartThievesGuildSpyPicker.c`](../../../../src/Develop/Units/d2.v1/d2_StartThievesGuildSpyPicker.c) |
| `d2_StartZollkasseTargetSelect` | C source | RELOC | GOLDTL `0x005afca0` | [`d2_StartZollkasseTargetSelect.c`](../../../../src/Develop/Units/d2.v1/d2_StartZollkasseTargetSelect.c) |
| `d2_StartGrabpflege` | C source | RELOC | GOLDTL `0x0058fb60` | [`d2_StartGrabpflege.c`](../../../../src/Develop/Units/d2.v1/d2_StartGrabpflege.c) |

## Notes

- The action variable is a modelling device; in the game these are five separate functions.
- The picker tests each building with gm_IsActionAllowedForEntity (0x005cfd00, RELOC), called from d2_BuildCityScrollMap. The filter word at request +8 has bit n set for building prototype category n; request +0xc holds categories 0x20 and up (value 1 is category 0x20). Decoded: Einbruch 0xa07443b4 = categories 2, 4, 5, 7, 8, 9, 0xe, 0x12, 0x14, 0x15, 0x16, 0x1d, 0x1f; Raubzug 0xa07443a0 = the same without 2 and 4; town watch spy 0x90010 = 4, 0x10, 0x13; other spy 0xa7fd43b4 = the Einbruch set plus 0x10, 0x13, 0x17 to 0x1a, and +0xc = 1 adds 0x20; Zollkasse 0xa0744300 = 8, 9, 0xe, 0x12, 0x14, 0x15, 0x16, 0x1d, 0x1f. Request kind is the owner rule: 6 accepts buildings owned by someone else, 7 also excludes the city (gm_CityEntity); 7 for Einbruch and Spy, 6 for Raubzug and Zollkasse, and id 0x727 in all four. Category names from the building prototype data (A_Geb.dat byte 0, names read from the game's text data): 2 houses, 4 thieves (Smugglers' Hole, Hide-Out, Thieves' Guild), 5 banks, 7 churches, 8 herb shops (Tinctury, Herb Shop, Alchemist's Parlour), 9 storage, 0xe perfumeries, 0x10 Robber Baron's Fortress, 0x12 smithies, 0x13 town watch, 0x14 stone masons, 0x15 joiners, 0x16 taverns, 0x17 to 0x1a the perfumers', smiths', stone masons' and joiners' guild houses, 0x1d graveyards, 0x1f camps (Vagabonds' Camp, Travelling Entertainers' Camp, Showmen's Camp), 0x20 tailors (Sewing-Room, Tailor's Workshop, Robe Maker's Workshop). The function and dialog names d2_StartThievesGuildSpyPicker and d2_ShowThievesGuildSpyDialog come from the source; the title text key is _MN_DIEBESGILDE_SPIONAGE (thieves' guild spying).
- d2_StartGrabpflege does not test for a null building.
