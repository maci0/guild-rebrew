# Wirtshaus (tavern) table menu

Generated from [`data/ui/ui-d2-wirtshaus-table-menu.json`](../../data/ui/ui-d2-wirtshaus-table-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Public places and guild houses](map-ui-places.md)

Frame loop of the owner view of the tavern. Before the loop it shows the language specific card table object. With UI flag 0x200 it offers transport, storage, master certificate and the card table.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-wirtshaus-table-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 6 | 9 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Wirtshaus (tavern) table menu](../../svg/ui/ui-d2-wirtshaus-table-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Frame loop∶ hotspots registered" as s0
    state "In ob_TransportNormal" as s1
    state "In ob_Lager" as s2
    state "In d2_OpenMeisterbriefDialog" as s3
    state "In d3_SelectTavernCardTableCity" as s4
    state "HUD loop ended" as s5
    [*] --> s0
    s0 --> s1: click-transport [(uiFlags & 0x200) != 0]
    s1 --> s0: returned
    s0 --> s2: click-lager [(uiFlags & 0x200) != 0]
    s2 --> s0: returned
    s0 --> s3: click-meister [(uiFlags & 0x200) != 0]
    s3 --> s0: returned
    s0 --> s4: click-tisch [(uiFlags & 0x200) != 0]
    s4 --> s0: returned
    s0 --> s5: exit
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Frame loop: hotspots registered |  | initial | The player can click the room's labelled objects and contact points. Each frame registers the status text hotspots and compares sv_ClickedObjekt with the returned handles. Loop flags 0x67fff. |  |
| In ob_TransportNormal |  | normal | The player is inside the screen opened by ob_TransportNormal. The room HUD is suspended until that screen ends. |  |
| In ob_Lager |  | normal | The player is inside the screen opened by ob_Lager. The room HUD is suspended until that screen ends. |  |
| In d2_OpenMeisterbriefDialog |  | normal | The player is inside the screen opened by d2_OpenMeisterbriefDialog. The room HUD is suspended until that screen ends. |  |
| In d3_SelectTavernCardTableCity |  | normal | The player is inside the screen opened by d3_SelectTavernCardTableCity. The room HUD is suspended until that screen ends. |  |
| HUD loop ended |  | final | The player has left this room view; the hotspots no longer exist. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Frame loop: hotspots registered | click-transport | `(uiFlags & 0x200) != 0` | In ob_TransportNormal | The player clicked contact_TRANSPORT while it is offered, so the game opens ob_TransportNormal on top of the room view. | `opened = 1` | `ob_TransportNormal` | `d2_RunWirtshausTableMenu:87` |
| 1 | In ob_TransportNormal | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWirtshausTableMenu:87` |
| 2 | Frame loop: hotspots registered | click-lager | `(uiFlags & 0x200) != 0` | In ob_Lager | The player clicked contact_LAGER (storage) while it is offered, so the game opens ob_Lager on top of the room view. | `opened = 2` | `ob_Lager` | `d2_RunWirtshausTableMenu:91` |
| 3 | In ob_Lager | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWirtshausTableMenu:91` |
| 4 | Frame loop: hotspots registered | click-meister | `(uiFlags & 0x200) != 0` | In d2_OpenMeisterbriefDialog | The player clicked ob_MEISTERBRIEF (master certificate) while it is offered, so the game opens d2_OpenMeisterbriefDialog on top of the room view. | `opened = 3` | `d2_OpenMeisterbriefDialog` | `d2_RunWirtshausTableMenu:94` |
| 5 | In d2_OpenMeisterbriefDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWirtshausTableMenu:94` |
| 6 | Frame loop: hotspots registered | click-tisch | `(uiFlags & 0x200) != 0` | In d3_SelectTavernCardTableCity | The player clicked ob_KARTENTISCH (card table) while it is offered, so the game opens d3_SelectTavernCardTableCity on top of the room view. | `opened = 4` | `d3_SelectTavernCardTableCity` | `d2_RunWirtshausTableMenu:98` |
| 7 | In d3_SelectTavernCardTableCity | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunWirtshausTableMenu:98` |
| 8 | Frame loop: hotspots registered | exit |  | HUD loop ended | The frame loop reports that the room view is finished, for example because the player walked out or another screen took over. |  |  | `d2_RunWirtshausTableMenu:102` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exit` | main_RunFrameLoop returns 0 | The frame loop ends (the player leaves the room or a close was requested). |
| `click-transport` | Click contact_TRANSPORT | The player clicks the room object or contact point contact_TRANSPORT. After the transport panel returns, sv_ClickedObjekt is read again and tested against the other three handles in the same frame. |
| `click-lager` | Click contact_LAGER (storage) | The player clicks the room object or contact point contact_LAGER (storage). |
| `click-meister` | Click ob_MEISTERBRIEF (master certificate) | The player clicks the room object or contact point ob_MEISTERBRIEF (master certificate). |
| `click-tisch` | Click ob_KARTENTISCH (card table) | The player clicks the room object or contact point ob_KARTENTISCH (card table). The table object pick_mask is set to 0 for the call and back to 1 after it. |
| `returned` | Nested handler returns | The dialog opened from a hotspot has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `uiFlags` | input | int | 1536 |  | d2_SelectedEntityUiFlags. Mask 0x200 gates the registration of all four hotspots; mask 0x400 is not read here. |
| `opened` | output | int | 0 |  | Index (1-based, in click test order) of the last handler started from a click; 0 before the first click. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunWirtshausTableMenu` | C source | EXACT | GOLDTL `0x005a3820` | [`produktion.c`](../../../../src/Develop/DieGildeAddOn/windows/produktion.c) |

## Notes

- The locals holding hotspot handles start at 0 and keep the last registered handle. A click only matches a handle registered in this or an earlier frame, so the guards here use the flag test of the registering frame.
- Setup (d2_RunWirtshausTableMenu:26-57): both ob_KARTENTISCH_germ and ob_KARTENTISCH are hidden, then language 0 shows ob_KARTENTISCH_germ (falling back to ob_KARTENTISCH) and other languages show ob_KARTENTISCH.
- GOLDDETL registers the fourth hotspot with the literal ob_KARTENTISCH; GOLDTL passes the name copied for the current language. GOLDTL native size is 530 bytes, GOLDDETL 426.
