# Zunft (guild) level 2 menu

Generated from [`data/ui/ui-d2-zunft-level2-menu.json`](../../data/ui/ui-d2-zunft-level2-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Public places and guild houses](map-ui-places.md)

Frame loop of the guild hall that offers contact_ZUNFTLEVEL2 only while amt_CanUpgradeBuildingTier2 accepts the local player.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-zunft-level2-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 3 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Zunft (guild) level 2 menu](../../svg/ui/ui-d2-zunft-level2-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Frame loop∶ hotspots registered" as s0
    state "In d2_StartZunftLevel2Action" as s1
    state "HUD loop ended" as s2
    [*] --> s0
    s0 --> s1: click-level2 [canTier2]
    s1 --> s0: returned
    s0 --> s2: exit
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Frame loop: hotspots registered |  | initial | The player is in the room and can click the labelled objects and contact points. Each frame registers the status text hotspots and compares sv_ClickedObjekt with the returned handles. Loop flags 0x67fff. |  |
| In d2_StartZunftLevel2Action |  | normal | The player is inside the screen opened by d2_StartZunftLevel2Action. The room HUD is suspended until that screen ends. |  |
| HUD loop ended |  | final | The player has left this room view; the hotspots no longer exist. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Frame loop: hotspots registered | click-level2 | `canTier2` | In d2_StartZunftLevel2Action | The player clicked contact_ZUNFTLEVEL2 while it is offered, so the game opens d2_StartZunftLevel2Action on top of the room view. | `opened = 1` | `d2_StartZunftLevel2Action` | `d2_RunZunftLevel2Menu.c:33` |
| 1 | In d2_StartZunftLevel2Action | returned |  | Frame loop: hotspots registered | That screen has closed and the room hotspots react to clicks again. |  |  | `d2_RunZunftLevel2Menu.c:33` |
| 2 | Frame loop: hotspots registered | exit |  | HUD loop ended | The frame loop reports that the room view is finished, for example because the player walked out or another screen took over. |  |  | `d2_RunZunftLevel2Menu.c:27` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exit` | main_RunFrameLoop returns 0 | The frame loop ends (the player leaves the room or a close was requested). |
| `click-level2` | Click contact_ZUNFTLEVEL2 | The player clicks the room object or contact point contact_ZUNFTLEVEL2. |
| `returned` | Nested handler returns | The dialog opened from a hotspot has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `canTier2` | input | bool | 1 |  | amt_CanUpgradeBuildingTier2(local player record) != 0. |
| `opened` | output | int | 0 |  | Index (1-based, in click test order) of the last handler started from a click; 0 before the first click. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunZunftLevel2Menu` | C source | RELOC | GOLDTL `0x005aad40` | [`d2_RunZunftLevel2Menu.c`](../../../../src/Develop/Units/d2.v1/d2_RunZunftLevel2Menu.c) |

## Notes

- The locals that hold hotspot handles start at 0 and keep the last registered handle. A click only matches a handle that was registered in this or an earlier frame, so the guards here use the flag test of the registering frame.
