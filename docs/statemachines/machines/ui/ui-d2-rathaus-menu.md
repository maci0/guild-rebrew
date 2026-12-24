# Rathaus menu loop

Generated from [`data/ui/ui-d2-rathaus-menu.json`](../../data/ui/ui-d2-rathaus-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu in the Rathaus (town hall) main room. Tutorial permission bits 0x200, 0x400 and 0x800 gate the three entries. Clicks open the building purchase info, the Tagesordnung (agenda) dialog or the office candidates menu. A debug key opens the tax statistics.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-rathaus-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Rathaus menu loop](../../svg/ui/ui-d2-rathaus-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: key-14 [cheat]
    s1 --> s1: click-geb-kaufen [tut_200]
    s1 --> s1: click-tagesordnung [tut_400]
    s1 --> s1: click-amt-info [tut_800]
    s1 --> s2: loop-end
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not on display. Nothing runs until the game calls the function. |  |
| Menu loop |  | normal | The room is on screen. The player can click its objects and contact points, each of which opens its own dialog. Frame mask 0x67fff. |  |
| Closed |  | final | The screen is gone and control returns to the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | The player enters the main hall of the Rathaus (town hall). | `opened = 0` | `d2_ClearStatusTextSlots` | `d2_RunRathausMenu.c:20` |
| 1 | Menu loop | key-14 | `cheat` | Menu loop | Developer shortcut: with the all entities controllable cheat on, the key with scancode 0x14 opens the tax statistics. | `opened = 4` | `d2_ShowTaxStatistics` | `d2_RunRathausMenu.c:41` |
| 2 | Menu loop | click-geb-kaufen | `tut_200` | Menu loop | Opens the list of buildings the town has for sale. | `opened = 1` | `d2_OpenRathausGebInfo` | `d2_RunRathausMenu.c:45` |
| 3 | Menu loop | click-tagesordnung | `tut_400` | Menu loop | Opens the agenda of the next council session. | `opened = 2` | `d2_OpenTagesordnungDialog` | `d2_RunRathausMenu.c:48` |
| 4 | Menu loop | click-amt-info | `tut_800` | Menu loop | Opens the menu that shows the town offices and their candidates. | `opened = 3` | `d2_RunAmtCandidatesMenu` | `d2_RunRathausMenu.c:51` |
| 5 | Menu loop | loop-end |  | Closed | The player leaves the town hall. |  |  | `d2_RunRathausMenu.c:21` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunRathausMenu() | The game opens this screen for the player. The call blocks until the screen is closed. |
| `click-geb-kaufen` | Click contact_GEB_KAUFEN | The player clicks Gebaeude kaufen (buy a building). |
| `click-tagesordnung` | Click contact_TAGESORDNUNG | The player clicks Tagesordnung (agenda). |
| `click-amt-info` | Click contact_AMT_INFO | The player clicks Amt Info (office information). |
| `key-14` | Key scancode 0x14 | io_LastKeyScancode is 0x14. Tested before the click, independent of sv_ClickedObjekt. |
| `loop-end` | main_RunFrameLoop returns 0 | The player leaves the room or the game closes the screen, so the frame loop ends. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tut_200` | input | bool | 1 |  | d2_IsTutorialActionAllowed(0x200) == 1. Enables contact_GEB_KAUFEN. |
| `tut_400` | input | bool | 1 |  | d2_IsTutorialActionAllowed(0x400) == 1. Enables contact_TAGESORDNUNG. |
| `tut_800` | input | bool | 1 |  | d2_IsTutorialActionAllowed(0x800) == 1. Enables contact_AMT_INFO. |
| `cheat` | input | bool | 0 |  | gm_AllEntitiesControllable is nonzero. |
| `opened` | output | int | 0 | 0 = none, 1 = d2_OpenRathausGebInfo, 2 = d2_OpenTagesordnungDialog, 3 = d2_RunAmtCandidatesMenu, 4 = d2_ShowTaxStatistics | Last dialog started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunRathausMenu` | C source | RELOC | GOLDTL `0x005a91b0` | [`d2_RunRathausMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunRathausMenu.c) |
