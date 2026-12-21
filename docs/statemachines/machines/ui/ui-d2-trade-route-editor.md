# Trade route editor (cart route map)

Generated from [`data/ui/ui-d2-trade-route-editor.json`](../../data/ui/ui-d2-trade-route-editor.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Map dialog that edits the route of a cart. It works on a clone of the route list, lets the player pick a town on the scroll map and add it as a route point, edit the selected point or open the routing settings, and on exit sends the route or clears it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-trade-route-editor)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 8 | 18 | `d2_SelectedRoutePointObj` |

Reviewed: a second reader compared every transition with the code.

![Trade route editor (cart route map)](../../svg/ui/ui-d2-trade-route-editor.svg)

```mermaid
stateDiagram-v2
    state "Entry" as s0
    state "Returned∶ no cart" as s1
    state "Map open∶ no free town selected" as s2
    state "Map open∶ free town selected" as s3
    state "In d2_RunRoutingSettingsDialog" as s4
    state "In d2_EditRoutePointDialog" as s5
    state "Loop ended" as s6
    state "Map dialog destroyed" as s7
    [*] --> s0
    s0 --> s1: call [!haveObj]
    s0 --> s2: call [hadRoute]
    s0 --> s2: call
    s2 --> s3: map-click [!townOnRoute]
    s3 --> s3: map-click [!townOnRoute]
    s2 --> s2: map-click [townOnRoute]
    s3 --> s2: map-click [townOnRoute]
    s3 --> s2: btn-add
    s2 --> s5: btn-edit [radioSel]
    s5 --> s2: returned
    s2 --> s4: btn-settings
    s3 --> s4: btn-settings
    s4 --> s2: returned [!townPicked]
    s4 --> s3: returned [townPicked]
    s2 --> s6: rmb
    s3 --> s6: rmb
    s6 --> s7: [points ＞ 1]
    s6 --> s7
    s1 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Entry |  | initial | The player opens the route planner for a cart. |  |
| Returned: no cart |  | final | No cart was given, so no map opens. |  |
| Map open: no free town selected |  | normal | First button (edit) enabled, second (add) disabled. Loop flags 0x657c7. Map dragging is enabled while tp_d2_SelectedControl is 0. |  |
| Map open: free town selected |  | normal | Second button (add) enabled, first (edit) disabled. |  |
| In d2_RunRoutingSettingsDialog |  | normal | The player edits the general routing options of the cart. |  |
| In d2_EditRoutePointDialog |  | normal | The player edits what the cart does at the selected stop. |  |
| Loop ended |  | choice | The map is closing and the edited route is written back to the cart. |  |
| Map dialog destroyed |  | final | d2_DestroyMapDialog, the radio group is cleared and the working list freed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Entry | call | `!haveObj` | Returned: no cart | There is no cart to plan a route for. |  |  | `0x004bfe05` |
| 1 | Entry | call | `hadRoute` | Map open: no free town selected | One marker per existing route point. |  | `rt_CloneRoutePoints` `d2_InitLandkarteDialog` `d2_BuildCityScrollMap` `d2_AddRoutePointMarker` `d2_LayoutCenteredButtonRow` | `0x004bff51` |
| 2 | Entry | call |  | Map open: no free town selected | No route yet: field +0x33 is set and a first point is created with target cart field +0x1c and the cart id (+2) in its first field. | `points = 1`<br>`routeFlag = 1` | `cm_BeginPacketFieldDelta` `cm_AppendCommandSyncField` `cm_SendSetAttribute` `rt_AllocRoutePoint` `d2_AddRoutePointMarker` `d2_SelectRadioGroup` | `0x004bfed2` |
| 3 | Map open: no free town selected | map-click | `!townOnRoute` | Map open: free town selected | The player clicks a town that is not yet a stop; it becomes the candidate for a new stop. | `townPicked = 1` | `d2_UpdateCityScrollMap` | `0x004c00b3` |
| 4 | Map open: free town selected | map-click | `!townOnRoute` | Map open: free town selected | The player clicks a different town that is not yet a stop. |  | `d2_UpdateCityScrollMap` | `0x004c00b3` |
| 5 | Map open: no free town selected | map-click | `townOnRoute` | Map open: no free town selected | The radio slot of that route point is selected instead. |  | `gm_SearchTable67` `d2_SelectRadioGroup` | `0x004c0134` |
| 6 | Map open: free town selected | map-click | `townOnRoute` | Map open: no free town selected | The player clicks a town that is already a stop, so that stop is selected instead. | `townPicked = 0` | `gm_SearchTable67` `d2_SelectRadioGroup` | `0x004c0134` |
| 7 | Map open: free town selected | btn-add |  | Map open: no free town selected | The candidate town is appended to the route as a new stop. | `points++`<br>`townPicked = 0` | `rt_AllocRoutePoint` `d2_AddRoutePointMarker` `d2_SelectRadioGroup` | `0x004c006a` |
| 8 | Map open: no free town selected | btn-edit | `radioSel` | In d2_EditRoutePointDialog | The player opens the orders for the selected stop. |  | `d2_EditRoutePointDialog` | `0x004c004d` |
| 9 | In d2_EditRoutePointDialog | returned |  | Map open: no free town selected | The player has finished editing the stop and sees the route map again. |  |  | `0x004c004d` |
| 10 | Map open: no free town selected | btn-settings |  | In d2_RunRoutingSettingsDialog | The player opens the routing options. |  | `d2_RunRoutingSettingsDialog` | `0x004c0008` |
| 11 | Map open: free town selected | btn-settings |  | In d2_RunRoutingSettingsDialog | The player opens the routing options. |  | `d2_RunRoutingSettingsDialog` | `0x004c0008` |
| 12 | In d2_RunRoutingSettingsDialog | returned | `!townPicked` | Map open: no free town selected | The routing options have closed. |  |  | `0x004c0008` |
| 13 | In d2_RunRoutingSettingsDialog | returned | `townPicked` | Map open: free town selected | The routing options have closed; the candidate town is still selected. |  |  | `0x004c0008` |
| 14 | Map open: no free town selected | rmb |  | Loop ended | The player right clicks to finish planning. |  |  | `0x004bffca` |
| 15 | Map open: free town selected | rmb |  | Loop ended | The player right clicks to finish planning. |  |  | `0x004bffca` |
| 16 | Loop ended | automatic | `points > 1` | Map dialog destroyed | The route has at least two stops, so it is sent to the server and the cart will drive it. | `sentRoute = 1` | `rt_CountRoutePoints` `cm_SendSetObjektRoute` `d2_DestroyMapDialog` `d2_ClearRadioGroup` `rt_FreeRoutePoints` | `0x004c01be` |
| 17 | Loop ended | automatic |  | Map dialog destroyed | A route with fewer than 2 points is cleared and field +0x33 reset. | `routeFlag = 0` | `cm_SendClearObjektResources` `cm_BeginPacketFieldDelta` `cm_AppendCommandSyncField` `cm_SendSetAttribute` `d2_DestroyMapDialog` `d2_ClearRadioGroup` `rt_FreeRoutePoints` | `0x004c01cd` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `btn-settings` | Third button: routing settings | The player presses the routing options button. |
| `btn-edit` | First button: edit route point | The player presses the button that edits the selected stop. |
| `btn-add` | Second button: add route point | The player presses the button that adds the selected town as a stop. |
| `map-click` | Left press on a town marker of the map | The player presses the left button on a town marker. |
| `returned` | Nested dialog returns | A nested dialog has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `haveObj` | input | bool | 1 |  | The cart argument is not null. |
| `points` | internal | int | 1 | 0..8 | Route points in the working list. |
| `hadRoute` | input | bool | 0 |  | rt_CloneRoutePoints returned a list. |
| `townPicked` | internal | bool | 0 |  | d2_SelectedRoutePointObj is set: a town without a route point is selected on the map. |
| `townOnRoute` | input | bool | 0 |  | The clicked town already belongs to one of the 8 radio slots (gm_SearchTable67 of the point target matches). |
| `radioSel` | input | bool | 1 |  | The radio group has a selected slot (value is not -1). |
| `routeFlag` | output | int | 0 |  | Byte written to cart field +0x33 through a sync field delta. |
| `sentRoute` | output | bool | 0 |  | cm_SendSetObjektRoute ran. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunTradeRouteEditor` | native disassembly | NEAR_MATCHING | GOLDTL `0x004bfe00` | [`d2_RunTradeRouteEditor.c`](../../../../src/Develop/Units/d2.v1/d2_RunTradeRouteEditor.c) |

## Sub-machines

- [Building marker in the trade route editor](ui-d2-trade-route-map-marker.md): Highlight of one building marker on the route map. A building is lit while it is the one the player just picked or while it is a stop of the route being edited.
- [Stop number on the trade route map](ui-d2-trade-route-stop-number.md): Number badge of one of up to eight route stops. The picture is swapped when the stop's place in the route changes, for example after an earlier stop was deleted.
- [Trade route stop editor](ui-d2-route-point-edit-dialog.md): Modal form misc/routing_edit_point for one stop of a trade route. It shows up to three upper and three lower ware slots, creates the slot widgets each frame for any slot whose ware is set, lets the player pick another ware by clicking a slot icon, and offers Close and Remove. Remove is disabled while the route has one stop or fewer; it unlinks the stop, rebuilds the stop markers and closes. On a normal close the slider values are written back as slot quantities.

## Notes

- Transitions were read from the GOLDTL native code (function status SIZE_MISMATCH); the C body in the repository agrees with the native control flow where it was compared.
- Route points can be removed inside d2_EditRoutePointDialog; the points counter here does not model that.
- d2_UpdateRouteMapControlStates, d2_UpdateAllRoutePointImages and d2_PollRadioSlots run every frame.
- Only GOLDTL and GOLDDETL (0x004ad980) have this function in functions.tsv.
