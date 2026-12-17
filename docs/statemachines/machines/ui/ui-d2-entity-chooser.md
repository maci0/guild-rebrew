# City map building chooser

Generated from [`data/ui/ui-d2-entity-chooser.json`](../../data/ui/ui-d2-entity-chooser.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

HUD handler for the city map button, the compass button and key scancode 0x32. It opens the scrollable city map, lets the player pick a building and then either moves the camera to it or requests entry into it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-entity-chooser)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 6 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![City map building chooser](../../svg/ui/ui-d2-entity-chooser.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "HUD" as s0
    state "City map open" as s1
    state "What to do with the pick" as s2
    state "Camera moved to the building" as s3
    state "Building entry requested" as s4
    state "No action" as s5
    [*] --> s0
    s0 --> s0: tick [!trigger]
    s0 --> s1: tick
    s1 --> s5: closed [!picked]
    s1 --> s2: closed
    s2 --> s4: [inside && is_kontor]
    s2 --> s4: [inside]
    s2 --> s4: [is_kontor && may_use]
    s2 --> s5: [is_kontor]
    s2 --> s3: [!visiting]
    s2 --> s4
    s3 --> [*]
    s4 --> [*]
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| HUD |  | initial | The player is in the world or interior HUD. |  |
| City map open |  | normal | The scrollable city map is shown in pick mode with title text 0x71f. | [City scroll map dialog](ui-d2-city-scroll-map-dialog.md) |
| What to do with the pick |  | choice | Depends on where the player is and on the picked building's type. |  |
| Camera moved to the building |  | final | In the town view the camera jumps to the picked building. |  |
| Building entry requested |  | final | d2_EnterBuildingObjekt was called for the picked building. | [Building entry request](ui-d2-enter-building-objekt.md) |
| No action |  | final | Nothing was picked or the building may not be used. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | HUD | tick | `!trigger` | HUD | Neither the key nor one of the two buttons was used. |  |  | `d2_HandleEntityChooser.c:32` |
| 1 | HUD | tick |  | City map open | The player asked for the city map. |  | `d2_RunCityScrollMapDialog` | `d2_HandleEntityChooser.c:44` |
| 2 | City map open | closed | `!picked` | No action | The map was closed without a pick, or selection is locked. |  |  | `d2_HandleEntityChooser.c:45` |
| 3 | City map open | closed |  | What to do with the pick | The player picked a building on the city map. The game now decides whether to move the camera there or to enter it. |  |  | `d2_HandleEntityChooser.c:48` |
| 4 | What to do with the pick | automatic | `inside && is_kontor` | Building entry requested | From inside a building the player goes to a Kontor's main room 0xfd. |  | `d2_EnterBuildingObjekt` | `d2_HandleEntityChooser.c:50` |
| 5 | What to do with the pick | automatic | `inside` | Building entry requested | From inside a building the player goes to the picked building without a room id (-1). |  | `d2_EnterBuildingObjekt` | `d2_HandleEntityChooser.c:53` |
| 6 | What to do with the pick | automatic | `is_kontor && may_use` | Building entry requested | A Kontor the player may use is entered directly at its main room. |  | `d2_EnterBuildingObjekt` | `d2_HandleEntityChooser.c:58` |
| 7 | What to do with the pick | automatic | `is_kontor` | No action | A Kontor the player may not use is ignored. |  |  | `d2_HandleEntityChooser.c:60` |
| 8 | What to do with the pick | automatic | `!visiting` | Camera moved to the building | In the town view other buildings are only shown, not entered. |  | `d3_FocusCameraOnEntity` | `d2_HandleEntityChooser.c:63` |
| 9 | What to do with the pick | automatic |  | Building entry requested | While visiting a building the player switches to the picked one at its stored room id. |  | `d2_EnterBuildingObjekt` | `d2_HandleEntityChooser.c:66` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | d2_HandleEntityChooser() | The HUD loop calls the handler once per frame to look for the map key or a click on the map buttons. |
| `closed` | Map dialog returns | The player closed the city map, with or without picking a building. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `trigger` | input | bool | 0 |  | Scancode 0x32 was the last key, or the left button was pressed on the city map or compass button. |
| `picked` | input | bool | 1 |  | The map dialog returned a building and sv_SelectionGuardFlag is 0. |
| `inside` | input | bool | 0 |  | d2_InteriorBuilding is not 0. |
| `visiting` | input | bool | 0 |  | d2_VisitedBuilding is not 0. |
| `is_kontor` | input | bool | 0 |  | gm_CheckEntityType is nonzero and the building type is 0x47. |
| `may_use` | input | bool | 1 |  | gm_GetEntityUiFlags(local player, building) has mask 1 set. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_HandleEntityChooser` | C source | RELOC | GOLDTL `0x00599f90` | [`d2_HandleEntityChooser.c`](../../../../src/Develop/Units/d2.v1/d2_HandleEntityChooser.c) |

## Notes

- RELOC in GOLD (0x00591250), GOLDDETL (0x0057f2b0) and GOLDTL (323 bytes).
- Scancode 0x32 is the M key on a standard layout. The key name is not stated in the code.
