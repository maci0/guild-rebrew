# Trade route stop editor

Generated from [`data/ui/ui-d2-route-point-edit-dialog.json`](../../data/ui/ui-d2-route-point-edit-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Trade route editor (cart route map)](ui-d2-trade-route-editor.md)

Modal form misc/routing_edit_point for one stop of a trade route. It shows up to three upper and three lower ware slots, creates the slot widgets each frame for any slot whose ware is set, lets the player pick another ware by clicking a slot icon, and offers Close and Remove. Remove is disabled while the route has one stop or fewer; it unlinks the stop, rebuilds the stop markers and closes. On a normal close the slider values are written back as slot quantities.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-route-point-edit-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 6 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Trade route stop editor](../../svg/ui/ui-d2-route-point-edit-dialog.svg)

```mermaid
stateDiagram-v2
    state "Editing" as s0
    state "Choosing upper slot ware" as s1
    state "Choosing lower slot ware" as s2
    state "Close requested" as s3
    state "Stop removed" as s4
    state "Closed" as s5
    [*] --> s0
    s0 --> s0: frame [clicked == 0]
    s0 --> s3: frame [clicked == 1]
    s0 --> s1: frame [clicked == 3]
    s1 --> s0: [ware_changed]
    s1 --> s0: [!ware_changed]
    s0 --> s2: frame [clicked == 4]
    s2 --> s0
    s0 --> s4: frame [clicked == 2]
    s3 --> s5: closed [write_back]
    s4 --> s5: closed
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Editing |  | initial | The form is open and the route stop markers are hidden. Each frame enables Remove, creates missing ware slot widgets and copies each slot slider value into its counter. |  |
| Choosing upper slot ware |  | normal | The form is hidden while d2_ChooseRoutingGood (building type 0x0a) or d2_ShowRoutingChooseGoodDialog runs for an upper slot. |  |
| Choosing lower slot ware |  | normal | The form is hidden while d2_RunChooseRoutingGoodDialog runs for a lower slot. |  |
| Close requested |  | normal | d2_DialogCloseRequested is set; the frame loop returns 0 on its next call. |  |
| Stop removed |  | normal | The stop was unlinked and freed, the radio slots and markers were rebuilt from the remaining list, and close was requested. The route_point local ends at 0. |  |
| Closed |  | final | The form is destroyed and the route stop markers are shown again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Editing | frame | `clicked == 0` | Editing | Remove is disabled while the route has at most one stop. A slot whose widget id is -1 and whose ware is set gets its widgets with the stored quantity, at least 1. | `remove_enabled = !(has_head && points <= 1)` | `rt_CountRoutePoints` `d2_SetElementEnabled` `d2_CreateRouteWareSlot` `d2_SetElementValue` `d2_GetControlValue` | `d2_EditRoutePointDialog:96` |
| 1 | Editing | frame | `clicked == 1` | Close requested | Close button or right click. | `write_back = 1` |  | `d2_EditRoutePointDialog:93` |
| 2 | Editing | frame | `clicked == 3` | Choosing upper slot ware | An upper slot icon was clicked. |  | `d2_SetFormControlsEnabled` | `d2_EditRoutePointDialog:170` |
| 3 | Choosing upper slot ware | automatic | `ware_changed` | Editing | The new ware is stored and the slot's three widgets are destroyed, so the next frame recreates them for the new ware. |  | `d2_DestroyElementTriple` `d2_SetFormControlsEnabled` | `d2_EditRoutePointDialog:179` |
| 4 | Choosing upper slot ware | automatic | `!ware_changed` | Editing | The same ware was picked; the slot is left as it was. |  | `d2_SetFormControlsEnabled` | `d2_EditRoutePointDialog:178` |
| 5 | Editing | frame | `clicked == 4` | Choosing lower slot ware | A lower slot icon was clicked. |  | `d2_SetFormControlsEnabled` | `d2_EditRoutePointDialog:169` |
| 6 | Choosing lower slot ware | automatic |  | Editing | The chosen ware is stored in the lower slot. The slot widgets are not destroyed, so a slot that already had widgets keeps them for the old ware until the dialog is reopened. |  | `d2_SetFormControlsEnabled` | `d2_EditRoutePointDialog:184` |
| 7 | Editing | frame | `clicked == 2` | Stop removed | The stop's radio slot is cleared, the list head moves on when the stop was the head, the node is freed, all radio slots are cleared and the markers are rebuilt for the remaining stops; the first one is selected. | `write_back = 0` | `d2_FindRadioSlotByValue` `d2_ClearRoutePointSlot` `d2_ResetRouteRadioGroup` `d2_BuildRadioGroupFromSlots` `m_UnlinkAndFreeNode` `d2_AddRoutePointMarker` `d2_SelectRadioGroup` | `d2_EditRoutePointDialog:189` |
| 8 | Close requested | closed | `write_back` | Closed | Every slot with widgets copies its slider value into the stop's quantity, then the form is destroyed. |  | `d2_GetControlValue` `d2_DestroyForm` `d2_SetFormControlsEnabled` | `d2_EditRoutePointDialog:218` |
| 9 | Stop removed | closed |  | Closed | The freed stop is not written to because route_point is 0 after the marker rebuild loop. |  | `d2_DestroyForm` `d2_SetFormControlsEnabled` | `d2_EditRoutePointDialog:230` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | MASTER returns nonzero | One frame of the modal loop. |
| `closed` | MASTER returns 0 | The frame loop ended because d2_DialogCloseRequested was set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `points` | input | int | 2 | 0.. | rt_CountRoutePoints of the active route list head. |
| `has_head` | input | bool | 1 |  | d2_ActiveRouteListHead is not 0. |
| `clicked` | input | int | 0 | 0 = nothing or another control, 1 = close button or right click, 2 = remove button, 3 = upper slot icon, 4 = lower slot icon | What the frame's click hit, derived from io_RightButtonReleased, d2_DialogButtonAction and d2_CurrentElementId. |
| `ware_changed` | input | bool | 0 |  | The ware picked in the upper slot chooser differs from the slot's previous ware. |
| `remove_enabled` | output | bool | 1 |  | Enabled state given to the Remove button each frame. |
| `write_back` | output | bool | 0 |  | Slot quantities are copied from the sliders into the route stop when the dialog ends. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_EditRoutePointDialog` | native disassembly | EXACT | GOLDTL `0x004bf1b0` | [`routes.c`](../../../../src/Develop/DieGildeAddOn/auxillary/routes.c) |
| `d2_ResetElementTriple` | C source | EXACT | GOLDTL `0x004bf1a0` | [`routes.c`](../../../../src/Develop/DieGildeAddOn/auxillary/routes.c) |

## Notes

- The dialog returns at once without a form when the stop's target table or owner record is not found (d2_EditRoutePointDialog:30).
- The DirectDraw dialog verifies as RELOC in both Gold editions. Keeping the save-loader declaration beside its caller and removing the unused control type restore the native order of the two stack reloads.
- The number of slot icons (1, 2 or 3) follows the owner record type minus 0x134.
- Native check of GOLDTL 0x4bf1b0: the call sequence matches the C, including d2_DestroyElementTriple only on the upper slot path (0x4bf737) and no destroy after d2_RunChooseRoutingGoodDialog (0x4bf74c).
