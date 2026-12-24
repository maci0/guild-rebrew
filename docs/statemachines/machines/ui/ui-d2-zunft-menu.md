# Zunft (guild) menu

Generated from [`data/ui/ui-d2-zunft-menu.json`](../../data/ui/ui-d2-zunft-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Public places and guild houses](map-ui-places.md)

Frame loop of the guild hall. The guild cash box is always offered. contact_ZUNFTLEVEL3 needs amt_CheckHighOfficeEligibility and a text id chosen once from the player byte +0x169.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-zunft-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 5 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Zunft (guild) menu](../../svg/ui/ui-d2-zunft-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Frame loop∶ hotspots registered" as s0
    state "In d2_RunGildenkasseDialog" as s1
    state "In d2_RunHighOfficePrivilegeDialog" as s2
    state "HUD loop ended" as s3
    [*] --> s0
    s0 --> s1: click-kasse
    s1 --> s0: returned
    s0 --> s2: click-level3 [eligible && (lvl ≥ 0x1e && lvl ≤ 0x21)]
    s2 --> s0: returned
    s0 --> s3: exit
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Frame loop: hotspots registered |  | initial | The player is in the room and can click the labelled objects and contact points. Each frame registers the status text hotspots and compares sv_ClickedObjekt with the returned handles. Loop flags 0x67fff. |  |
| In d2_RunGildenkasseDialog |  | normal | The player is inside the screen opened by d2_RunGildenkasseDialog. The room HUD is suspended until that screen ends. |  |
| In d2_RunHighOfficePrivilegeDialog |  | normal | The player is inside the screen opened by d2_RunHighOfficePrivilegeDialog. The room HUD is suspended until that screen ends. |  |
| HUD loop ended |  | final | The player has left this room view; the hotspots no longer exist. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Frame loop: hotspots registered | click-kasse |  | In d2_RunGildenkasseDialog | The player clicked ob_ZUNFTKASSE (guild cash box) while it is offered, so the game opens d2_RunGildenkasseDialog on top of the room view. | `opened = 1` | `d2_RunGildenkasseDialog` | `d2_RunZunftMenu.c:47` |
| 1 | In d2_RunGildenkasseDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunZunftMenu.c:47` |
| 2 | Frame loop: hotspots registered | click-level3 | `eligible && (lvl >= 0x1e && lvl <= 0x21)` | In d2_RunHighOfficePrivilegeDialog | The player clicked contact_ZUNFTLEVEL3 while it is offered, so the game opens d2_RunHighOfficePrivilegeDialog on top of the room view. | `opened = 2` | `d2_RunHighOfficePrivilegeDialog` | `d2_RunZunftMenu.c:50` |
| 3 | In d2_RunHighOfficePrivilegeDialog | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunZunftMenu.c:50` |
| 4 | Frame loop: hotspots registered | exit |  | HUD loop ended | The frame loop reports that the room view is finished, for example because the player walked out or another screen took over. |  |  | `d2_RunZunftMenu.c:38` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exit` | main_RunFrameLoop returns 0 | The frame loop ends (the player leaves the room or a close was requested). |
| `click-kasse` | Click ob_ZUNFTKASSE (guild cash box) | The player clicks the room object or contact point ob_ZUNFTKASSE (guild cash box). |
| `click-level3` | Click contact_ZUNFTLEVEL3 | The player clicks the room object or contact point contact_ZUNFTLEVEL3. Text id by player byte +0x169: 0x1e gives 0x167c, 0x1f and 0x21 give 0x166a, 0x20 gives 0x1674. Any other value leaves id 0 and the hotspot is not registered. |
| `returned` | Nested handler returns | The dialog opened from a hotspot has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `eligible` | input | bool | 1 |  | amt_CheckHighOfficeEligibility(local player record) != 0. |
| `lvl` | input | int | 30 |  | Byte +0x169 of the local player record, read once before the loop. |
| `opened` | output | int | 0 |  | Index (1-based, in click test order) of the last handler started from a click; 0 before the first click. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunZunftMenu` | C source | RELOC | GOLDTL `0x005aadd0` | [`d2_RunZunftMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunZunftMenu.c) |

## Notes

- The locals that hold hotspot handles start at 0 and keep the last registered handle. A click only matches a handle that was registered in this or an earlier frame, so the guards here use the flag test of the registering frame.
- The loop registers itself under the address of d2_RunZunftLevel2Menu, not its own.
