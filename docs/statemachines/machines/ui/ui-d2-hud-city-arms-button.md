# HUD city coat of arms button

Generated from [`data/ui/ui-d2-hud-city-arms-button.json`](../../data/ui/ui-d2-hud-city-arms-button.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md)

The town HUD shows the coat of arms of the active town as a button that opens the city statistics dialog. d2_RefreshTownView creates it while no building is open and destroys it inside buildings or when the HUD is rebuilt; d2_DestroyHudOverlay removes it with the rest of the HUD.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-hud-city-arms-button)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 6 | `d2_HudCityStatsButtonId` |

Reviewed: a second reader compared every transition with the code.

![HUD city coat of arms button](../../svg/ui/ui-d2-hud-city-arms-button.svg)

```mermaid
stateDiagram-v2
    state "No button (id -1)" as s0
    state "Button created" as s1
    [*] --> s0
    s0 --> s1: refresh [!in_building && arms_found]
    s0 --> s1: refresh [!in_building && !arms_found]
    s1 --> s1: refresh [!rebuild && !in_building]
    s1 --> s0: refresh [in_building]
    s1 --> s1: refresh [rebuild && !in_building]
    s1 --> s0: destroy-hud
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No button (id -1) |  | initial | No coat of arms button exists. |  |
| Button created |  | normal | The button sits at viewport width - 0x6e, y 0x5b, with flags 0x43 and value 1; the town name is drawn under it each refresh. A click opens d2_RunStadtStatistikDialog. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No button (id -1) | refresh | `!in_building && arms_found` | Button created | The button is created from the town's own coat of arms resource. |  | `d2_FindResourceByName` `d2_CreateElement` | `0x00528b08` |
| 1 | No button (id -1) | refresh | `!in_building && !arms_found` | Button created | Without a town specific resource the button uses resource 0x5b1. |  | `d2_FindResourceByName` `d2_CreateElement` | `0x00528b1a` |
| 2 | Button created | refresh | `!rebuild && !in_building` | Button created | The help text at +0xcc is copied from the help string table when io_OptPanelHelp is on and cleared otherwise. |  |  | `0x00528b74` |
| 3 | Button created | refresh | `in_building` | No button (id -1) | Opening a building removes the button. |  | `d2_DestroyElement` | `0x00528c3f` |
| 4 | Button created | refresh | `rebuild && !in_building` | Button created | A rebuild refresh destroys the button with the other HUD buttons and creates it again in the same call. |  | `d2_DestroyElement` `d2_CreateElement` | `0x0052806c` |
| 5 | Button created | destroy-hud |  | No button (id -1) | The HUD overlay teardown destroys the button. |  | `d2_DestroyElement` | `d2_DestroyHudOverlay.c:25` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `refresh` | d2_RefreshTownView(flags) | Per-frame refresh of the town HUD; it returns at once unless the local player's slot kind is 6. |
| `destroy-hud` | d2_DestroyHudOverlay() | The whole HUD overlay is torn down. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_building` | input | bool | 0 |  | d2_VisitedBuilding or d2_InteriorBuilding is set: the player is looking into a building. |
| `rebuild` | input | bool | 0 |  | Bit 0 of the refreshFlags argument: destroy the HUD buttons so they are created again. |
| `arms_found` | input | bool | 1 |  | d2_FindResourceByName found _STADTWAPPEN_<town name in upper case> (format "_STADTWAPPEN_%s" at 0x6a2e38) for gm_ActiveTownIndex. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RefreshTownView` | native disassembly | RELOC | GOLDTL `0x00527f60` | [`d2_RefreshTownView.c`](../../../../src/Develop/Units/d2.v1/d2_RefreshTownView.c) |
| `d2_DestroyHudOverlay` | C source | RELOC | GOLDDETL `0x005104f0` | [`d2_DestroyHudOverlay.c`](../../../../src/Develop/Units/d2.v1/d2_DestroyHudOverlay.c) |

## Notes

- The click is handled in main_RunFrameLoop (game/main_RunFrameLoop.c:689), see app-hud-button-dispatch.
- d2_SetHudVisibility and d2_UpdateHudVisibility enable or hide the existing button without changing its id.
- d2_RefreshTownView was SIZE_MISMATCH when this was read, so the refresh transitions cite native GOLDTL code: rebuild destroy at 0x0052806c (refreshFlags mask 1 tested at 0x00528034), building test at 0x00528a66, create at 0x00528a80-0x00528b6e, help text from 0x00528b74, destroy at 0x00528c3f. The C (d2_RefreshTownView.c:160, 344-377) has the same logic.
