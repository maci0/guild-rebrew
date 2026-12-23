# Rathaus (town hall) building sale list

Generated from [`data/ui/ui-d2-rathaus-geb-info.json`](../../data/ui/ui-d2-rathaus-geb-info.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal list of buildings that are flagged for sale (state flag mask 2) and have a type 0x1b action. The list is rebuilt whenever a listed building's state flags change. A click on a foreign building the player can afford enters it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-rathaus-geb-info)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Rathaus (town hall) building sale list](../../svg/ui/ui-d2-rathaus-geb-info.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Rebuild rows" as s1
    state "List shown" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2
    s2 --> s1: flags-changed
    s2 --> s2: row-click [!own_building && stock_ok]
    s2 --> s2: row-click [!own_building]
    s2 --> s2: row-click
    s2 --> s2: right-click
    s2 --> s3: [close_requested]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Rebuild rows |  | choice | Clears the window children and scans buildings and type 0x1b actions. |  |
| List shown |  | normal | The player sees the buildings that are currently for sale in the town hall and can click one to visit it. |  |
| Closed |  | final | The dialog is gone and control is back with the caller. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Rebuild rows | The player opens the building sale list in the Rathaus (town hall). The empty list frame is centered on screen. |  | `d2_LoadForm` `d2_CenterDialogWindows` | `d2_OpenRathausGebInfo.c:61` |
| 1 | Rebuild rows | automatic |  | List shown | The rows are filled with every building that is flagged for sale, so the list matches the current market. | `refresh = 0` | `d2_ClearWindowChildren` `gm_StartFilteredEntitySearch` `he_StartHandlungSearch` `d2_GetWindowListItem` | `d2_OpenRathausGebInfo.c:74` |
| 2 | List shown | flags-changed |  | Rebuild rows | A listed building changed its state, for example it was sold. The list is rebuilt so the player never sees stale rows. | `refresh = 1` |  | `d2_OpenRathausGebInfo.c:108` |
| 3 | List shown | row-click | `!own_building && stock_ok` | List shown | The player clicks a building that belongs to someone else and has enough money for it. The game takes the player into that building. | `entered = 1` | `gm_CheckEntityStock` `d2_EnterBuildingObjekt` | `d2_OpenRathausGebInfo.c:119` |
| 4 | List shown | row-click | `!own_building` | List shown | The player clicks a foreign building but has less money than its price (action +0xb0). gm_CheckEntityStock shows message 0x75 and the list stays. |  | `gm_CheckEntityStock` | `d2_OpenRathausGebInfo.c:121` |
| 5 | List shown | row-click |  | List shown | The player clicks one of their own buildings. Nothing happens. |  |  | `d2_OpenRathausGebInfo.c:120` |
| 6 | List shown | right-click |  | List shown | The player right-clicks to leave the list. The camera and UI mode are restored and the list closes at the end of this frame. | `close_requested = 1` | `d3_EndCameraAndUiMode` | `d2_OpenRathausGebInfo.c:113` |
| 7 | List shown | automatic | `close_requested` | Closed | The frame loop sees the close request. The dialog is removed from the screen and control returns to the caller. |  | `d2_DestroyForm` | `d2_OpenRathausGebInfo.c:130` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenRathausGebInfo() | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `flags-changed` | A listed building's state flags changed | rows[i].flags differs from the word at +0x5a. |
| `row-click` | Row button pressed | Player input: row button pressed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `refresh` | internal | bool | 1 |  | Local flag. 1 forces a rebuild of the rows on the next frame. |
| `own_building` | input | bool | 0 |  | The clicked row's owner slot is the local player. |
| `stock_ok` | input | bool | 1 |  | gm_CheckEntityStock(player, price, town) returned nonzero. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |
| `entered` | output | bool | 0 |  | d2_EnterBuildingObjekt was called for a row. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenRathausGebInfo` | C source | RELOC | GOLDTL `0x005a8e20` | [`d2_OpenRathausGebInfo.c`](../../../../src/Develop/Units/d2.v1/d2_OpenRathausGebInfo.c) |

## Notes

- The row click does not set d2_DialogCloseRequested here. Whether d2_EnterBuildingObjekt closes the dialog is decided in that function.
- rows holds 128 entries and the rebuild loop has no bound check.
