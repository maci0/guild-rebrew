# Wirtshaus (tavern) contact menu

Generated from [`data/ui/ui-d2-wirtshaus-contact-menu.json`](../../data/ui/ui-d2-wirtshaus-contact-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Public places and guild houses](map-ui-places.md)

Frame loop of the tavern guest view. Offers dice game, regulars table and dark corner, and has two debug hotkeys.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-wirtshaus-contact-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 6 | 10 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Wirtshaus (tavern) contact menu](../../svg/ui/ui-d2-wirtshaus-contact-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Frame loop∶ hotspots registered" as s0
    state "In d2_ShowWirtshausDialog" as s1
    state "In d2_OpenStammtischDialog" as s2
    state "In d2_OpenDunkleEcke" as s3
    state "In d2_OpenDunkleEcke" as s4
    state "HUD loop ended" as s5
    [*] --> s0
    s0 --> s1: click-wuerfel
    s1 --> s0: returned
    s0 --> s2: click-stammtisch
    s2 --> s0: returned
    s0 --> s3: click-ecke
    s3 --> s0: returned
    s0 --> s4: click-key17 [debugKeys]
    s4 --> s0: returned
    s0 --> s5: exit
    s0 --> s0: key12 [debugKeys]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Frame loop: hotspots registered |  | initial | The player is in the room and can click the labelled objects and contact points. Each frame registers the status text hotspots and compares sv_ClickedObjekt with the returned handles. Loop flags 0x67fff. |  |
| In d2_ShowWirtshausDialog |  | normal | The player is inside the screen opened by d2_ShowWirtshausDialog. The room HUD is suspended until that screen ends. | [Wirtshaus dice partner chance](ui-d2-wirtshaus-dice-partner-chance.md) |
| In d2_OpenStammtischDialog |  | normal | The player is inside the screen opened by d2_OpenStammtischDialog. The room HUD is suspended until that screen ends. |  |
| In d2_OpenDunkleEcke |  | normal | The player is inside the screen opened by d2_OpenDunkleEcke. The room HUD is suspended until that screen ends. |  |
| In d2_OpenDunkleEcke |  | normal | The player is inside the screen opened by d2_OpenDunkleEcke. The room HUD is suspended until that screen ends. |  |
| HUD loop ended |  | final | The player has left this room view; the hotspots no longer exist. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Frame loop: hotspots registered | click-wuerfel |  | In d2_ShowWirtshausDialog | The player clicked contact_WUERFELSPIEL (dice game) while it is offered, so the game opens d2_ShowWirtshausDialog on top of the room view. | `opened = 1` | `d2_ShowWirtshausDialog` | `d2_RunWirtshausContactMenu.c:65` |
| 1 | In d2_ShowWirtshausDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWirtshausContactMenu.c:65` |
| 2 | Frame loop: hotspots registered | click-stammtisch |  | In d2_OpenStammtischDialog | The player clicked contact_STAMMTISCH (regulars table) while it is offered, so the game opens d2_OpenStammtischDialog on top of the room view. | `opened = 2` | `d2_OpenStammtischDialog` | `d2_RunWirtshausContactMenu.c:68` |
| 3 | In d2_OpenStammtischDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWirtshausContactMenu.c:68` |
| 4 | Frame loop: hotspots registered | click-ecke |  | In d2_OpenDunkleEcke | The player clicked ob_DUNKLE_ECKE (dark corner) while it is offered, so the game opens d2_OpenDunkleEcke on top of the room view. | `opened = 3` | `d2_OpenDunkleEcke` | `d2_RunWirtshausContactMenu.c:71` |
| 5 | In d2_OpenDunkleEcke | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWirtshausContactMenu.c:71` |
| 6 | Frame loop: hotspots registered | click-key17 | `debugKeys` | In d2_OpenDunkleEcke | The player clicked debug key scancode 0x17 while it is offered, so the game opens d2_OpenDunkleEcke on top of the room view. | `opened = 4` | `d2_OpenDunkleEcke` | `d2_RunWirtshausContactMenu.c:130` |
| 7 | In d2_OpenDunkleEcke | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWirtshausContactMenu.c:130` |
| 8 | Frame loop: hotspots registered | exit |  | HUD loop ended | The frame loop reports that the room view is finished, for example because the player walked out or another screen took over. |  |  | `d2_RunWirtshausContactMenu.c:58` |
| 9 | Frame loop: hotspots registered | key12 | `debugKeys` | Frame loop: hotspots registered | Developer hotkey: with debug keys enabled it starts action 0x74 between the player and the tavern target without any dialog. Action 0x74 is the evidence hunt bought at the Dunkle Ecke (dark corner), see actions/action-dunkle-ecke. | `sent74++` | `cm_SendCopyEntityData` | `d2_RunWirtshausContactMenu.c:75` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exit` | main_RunFrameLoop returns 0 | The frame loop ends (the player leaves the room or a close was requested). |
| `click-wuerfel` | Click contact_WUERFELSPIEL (dice game) | The player clicks the room object or contact point contact_WUERFELSPIEL (dice game). |
| `click-stammtisch` | Click contact_STAMMTISCH (regulars table) | The player clicks the room object or contact point contact_STAMMTISCH (regulars table). |
| `click-ecke` | Click ob_DUNKLE_ECKE (dark corner) | The player clicks the room object or contact point ob_DUNKLE_ECKE (dark corner). |
| `click-key17` | Click debug key scancode 0x17 | The player clicks the room object or contact point debug key scancode 0x17. io_LastKeyScancode == 0x17 while main_DebugHotkeysEnabled is set. |
| `returned` | Nested handler returns | The dialog opened from a hotspot has closed. |
| `key12` | Debug key scancode 0x12 | Sends a command record of type 0x74, the evidence hunt of the Dunkle Ecke (flag 2, target id, actor id), through cm_SendCopyEntityData. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `debugKeys` | input | bool | 0 |  | main_DebugHotkeysEnabled. |
| `sent74` | output | int | 0 |  | Number of evidence hunts (command type 0x74) sent by the debug key. |
| `opened` | output | int | 0 |  | Index (1-based, in click test order) of the last handler started from a click; 0 before the first click. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunWirtshausContactMenu` | C source | RELOC | GOLDTL `0x005a2db0` | [`d2_RunWirtshausContactMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunWirtshausContactMenu.c) |

## Sub-machines

- [Wirtshaus dice partner chance](ui-d2-wirtshaus-dice-partner-chance.md): When the player opens the dice table in the Wirtshaus (tavern), d2_ShowWirtshausDialog decides whether a guest offers a game of 17. The chance is a float at +0x5c of the player's dynasty record (gm_GetEntityTableEntry, 16 records of 0xac bytes at 0x0085a0a0). gm_BeginPlayerTurn resets it to 1.0 at the start of every round, so the first visit from 12:00 on with a wealth of at least 10000 always gets an offer. Each visit from 12:00 on then lowers it to x * 0.66 - 0.1 after an offer or x * 0.66 - 0.02 without one.

## Notes

- d2_OpenContactEinkaufPanel(target) runs at the top of every frame.
