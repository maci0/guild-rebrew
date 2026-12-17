# Selection info panel

Generated from [`data/ui/ui-d2-selection-info-panel.json`](../../data/ui/ui-d2-selection-info-panel.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

Which info panel form the in-world HUD shows for the current selection. Every frame eight selection values are compared with their snapshots. On a difference, or when the dirty flag is set, the panel is destroyed and the first matching opener builds the new one.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-selection-info-panel)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 10 | 26 | `d2_InfoPanelFormId` |

Reviewed: a second reader compared every transition with the code.

![Selection info panel](../../svg/ui/ui-d2-selection-info-panel.svg)

```mermaid
stateDiagram-v2
    state "-1 No panel" as s0
    state "Standard panel" as s1
    state "Gebaeude (building) panel" as s2
    state "Item panel" as s3
    state "Person panel" as s4
    state "Person group panel" as s5
    state "Transporter (cart) panel" as s6
    state "Destroy and pick opener" as s7
    state "Store snapshots, second opener" as s8
    state "Result" as s9
    [*] --> s0
    s0 --> s7: frame [hud_ok && (dirty || item != p_item || person !=…]
    s1 --> s7: frame [hud_ok && (dirty || item != p_item || person !=…]
    s2 --> s7: frame [hud_ok && (dirty || item != p_item || person !=…]
    s3 --> s7: frame [hud_ok && (dirty || item != p_item || person !=…]
    s4 --> s7: frame [hud_ok && (dirty || item != p_item || person !=…]
    s5 --> s7: frame [hud_ok && (dirty || item != p_item || person !=…]
    s6 --> s7: frame [hud_ok && (dirty || item != p_item || person !=…]
    s7 --> s8: [item == 1 && count == 0 && person == 0]
    s7 --> s8: [!focused && !guard_flag && count == 0 && !sv_bu…]
    s7 --> s8: [!focused && !guard_flag && count == 0]
    s7 --> s8: [count == 0]
    s7 --> s8: [person == p_person && count == p_count]
    s7 --> s8: [count ＞ 1]
    s7 --> s8
    s8 --> s9: [!focused && interior == 0 && !visited]
    s8 --> s9: [(item != 0 || sv_building) && form == 0]
    s8 --> s9: [!selected_building && interior == 0]
    s8 --> s9: [form == 0]
    s8 --> s9
    s9 --> s0: [form == 0]
    s9 --> s1: [form == 1]
    s9 --> s2: [form == 2]
    s9 --> s3: [form == 3]
    s9 --> s4: [form == 4]
    s9 --> s5: [form == 5]
    s9 --> s6
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| -1 No panel | `-1` | initial | d2_InfoPanelFormId is -1: no info panel is shown. |  |
| Standard panel |  | normal | Form panel_infopanel_standard with the build and target picker buttons. Nothing is selected and the player is outside. | [Selection info panel buttons](ui-d2-selection-panel-buttons.md) |
| Gebaeude (building) panel |  | normal | Form panel_infopanel_gebaeude for the selected building or the building the player is inside. | [Selection info panel content refresh](ui-d2-selection-panel-refresh.md) |
| Item panel |  | normal | Form panel_infopanel_gebaeude filled by d2_ShowGebaeudeItemInfoPanel for the selected item or the sv_SelectedBuilding record. |  |
| Person panel |  | normal | Form panel_infopanel_personen for one person. |  |
| Person group panel |  | normal | d2_OpenPersonInfoPanel(0) for more than one selected person. |  |
| Transporter (cart) panel |  | normal | Form panel_infopanel_transporter. |  |
| Destroy and pick opener |  | choice | d2_DestroySelectionPanel has run. Entry: `form = 0`. |  |
| Store snapshots, second opener |  | choice | Transient: all snapshots take the current values, then the item and building openers are tried. Entry: `p_item = item`, `p_person = person`, `p_count = count`, `p_guard = guard_flag`, `p_sv = sv_building`, `p_sel = selected_building`, `p_int = interior`, `p_vis = visited`, `dirty = 0`. |  |
| Result |  | choice | Transient: enter the state of the panel this rebuild opened. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | -1 No panel | frame | `hud_ok && (dirty \|\| item != p_item \|\| person != p_person \|\| count != p_count \|\| guard_flag != p_guard \|\| sv_building != p_sv \|\| selected_building != p_sel \|\| interior != p_int \|\| visited != p_vis)` | Destroy and pick opener | A snapshot differs or the dirty flag is set: clear the flag and destroy the panel. |  | `d2_UpdateSelectionPanel` `d2_DestroySelectionPanel` | `0x0052fbad` |
| 1 | Standard panel | frame | `hud_ok && (dirty \|\| item != p_item \|\| person != p_person \|\| count != p_count \|\| guard_flag != p_guard \|\| sv_building != p_sv \|\| selected_building != p_sel \|\| interior != p_int \|\| visited != p_vis)` | Destroy and pick opener | A snapshot differs or the dirty flag is set: clear the flag and destroy the panel. |  | `d2_UpdateSelectionPanel` `d2_DestroySelectionPanel` | `0x0052fbad` |
| 2 | Gebaeude (building) panel | frame | `hud_ok && (dirty \|\| item != p_item \|\| person != p_person \|\| count != p_count \|\| guard_flag != p_guard \|\| sv_building != p_sv \|\| selected_building != p_sel \|\| interior != p_int \|\| visited != p_vis)` | Destroy and pick opener | A snapshot differs or the dirty flag is set: clear the flag and destroy the panel. |  | `d2_UpdateSelectionPanel` `d2_DestroySelectionPanel` | `0x0052fbad` |
| 3 | Item panel | frame | `hud_ok && (dirty \|\| item != p_item \|\| person != p_person \|\| count != p_count \|\| guard_flag != p_guard \|\| sv_building != p_sv \|\| selected_building != p_sel \|\| interior != p_int \|\| visited != p_vis)` | Destroy and pick opener | A snapshot differs or the dirty flag is set: clear the flag and destroy the panel. |  | `d2_UpdateSelectionPanel` `d2_DestroySelectionPanel` | `0x0052fbad` |
| 4 | Person panel | frame | `hud_ok && (dirty \|\| item != p_item \|\| person != p_person \|\| count != p_count \|\| guard_flag != p_guard \|\| sv_building != p_sv \|\| selected_building != p_sel \|\| interior != p_int \|\| visited != p_vis)` | Destroy and pick opener | A snapshot differs or the dirty flag is set: clear the flag and destroy the panel. |  | `d2_UpdateSelectionPanel` `d2_DestroySelectionPanel` | `0x0052fbad` |
| 5 | Person group panel | frame | `hud_ok && (dirty \|\| item != p_item \|\| person != p_person \|\| count != p_count \|\| guard_flag != p_guard \|\| sv_building != p_sv \|\| selected_building != p_sel \|\| interior != p_int \|\| visited != p_vis)` | Destroy and pick opener | A snapshot differs or the dirty flag is set: clear the flag and destroy the panel. |  | `d2_UpdateSelectionPanel` `d2_DestroySelectionPanel` | `0x0052fbad` |
| 6 | Transporter (cart) panel | frame | `hud_ok && (dirty \|\| item != p_item \|\| person != p_person \|\| count != p_count \|\| guard_flag != p_guard \|\| sv_building != p_sv \|\| selected_building != p_sel \|\| interior != p_int \|\| visited != p_vis)` | Destroy and pick opener | A snapshot differs or the dirty flag is set: clear the flag and destroy the panel. |  | `d2_UpdateSelectionPanel` `d2_DestroySelectionPanel` | `0x0052fbad` |
| 7 | Destroy and pick opener | automatic | `item == 1 && count == 0 && person == 0` | Store snapshots, second opener | A Transporter item alone is selected: open the cart panel. | `form = 6` | `d2_OpenTransporterInfoPanel` | `0x0052fbe9` |
| 8 | Destroy and pick opener | automatic | `!focused && !guard_flag && count == 0 && !sv_building && person == 0` | Store snapshots, second opener | d2_OpenBuildingInfoPanel opens the standard panel outside, the Gebaeude panel inside an own building and nothing inside a foreign or visited building. | `form = interior == 0 ? (visited ? 0 : 1) : (interior == 1 ? 2 : 0)` | `d2_OpenBuildingInfoPanel` | `0x0052fc15` |
| 9 | Destroy and pick opener | automatic | `!focused && !guard_flag && count == 0` | Store snapshots, second opener | A person or building record is set but the count is 0: nothing opens in the first phase. |  |  | `0x0052fc0f` |
| 10 | Destroy and pick opener | automatic | `count == 0` | Store snapshots, second opener | Guard flag or focus set and the count is 0: skip the first phase. |  |  | `0x0052fc1e` |
| 11 | Destroy and pick opener | automatic | `person == p_person && count == p_count` | Store snapshots, second opener | Same person and count as the snapshot: no person panel is opened. |  |  | `0x0052fc2e` |
| 12 | Destroy and pick opener | automatic | `count > 1` | Store snapshots, second opener | Several persons selected: open the group panel. | `form = 5` | `d2_OpenPersonInfoPanel` | `0x0052fc36` |
| 13 | Destroy and pick opener | automatic |  | Store snapshots, second opener | One person selected: open its panel, store the person snapshot and refresh once. | `form = 4` | `d2_OpenPersonInfoPanel` `d2_UpdateSelectionPanel` | `0x0052fc41` |
| 14 | Store snapshots, second opener | automatic | `!focused && interior == 0 && !visited` | Result | Outside any building and nothing focused: the snapshots are stored and the function returns. |  |  | `0x0052fca4` |
| 15 | Store snapshots, second opener | automatic | `(item != 0 \|\| sv_building) && form == 0` | Result | The item is used when set, otherwise the sv_SelectedBuilding record (0x0052fd64). | `form = 3` | `d2_ShowGebaeudeItemInfoPanel` `d2_UpdateSelectionPanel` | `0x0052fd41` |
| 16 | Store snapshots, second opener | automatic | `!selected_building && interior == 0` | Result | No selected or interior building: the function returns. |  |  | `0x0052fd82` |
| 17 | Store snapshots, second opener | automatic | `form == 0` | Result | Argument is d2_SelectedBuilding when set, otherwise d2_InteriorBuilding. | `form = 2` | `d2_ShowBuildingInfoPanel` `d2_UpdateSelectionPanel` | `0x0052fdc2` |
| 18 | Store snapshots, second opener | automatic |  | Result | A form already exists; the opener keeps it. |  | `d2_ShowBuildingInfoPanel` `d2_UpdateSelectionPanel` | `0x0052fdc2` |
| 19 | Result | automatic | `form == 0` | -1 No panel | Enter the state of the opened panel. |  |  | `0x0052fcd4` |
| 20 | Result | automatic | `form == 1` | Standard panel | Enter the state of the opened panel. |  |  | `0x0052fc58` |
| 21 | Result | automatic | `form == 2` | Gebaeude (building) panel | Enter the state of the opened panel. |  |  | `0x0052fc58` |
| 22 | Result | automatic | `form == 3` | Item panel | Enter the state of the opened panel. |  |  | `0x0052fc58` |
| 23 | Result | automatic | `form == 4` | Person panel | Enter the state of the opened panel. |  |  | `0x0052fc58` |
| 24 | Result | automatic | `form == 5` | Person group panel | Enter the state of the opened panel. |  |  | `0x0052fc58` |
| 25 | Result | automatic |  | Transporter (cart) panel | Enter the state of the opened panel. |  |  | `0x0052fc58` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d2_UpdateSelectionPanels() | One HUD frame (d2_UpdateBuildingCameraAndUi) or the call from d2_RestoreHudAfterDialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hud_ok` | input | bool | 1 |  | d2_PlayerBarFormId == -1 and gm_InWorldHud != 0. Otherwise the function returns at once. |
| `item` | input | int | 0 | 0 = none, 1 = Transporter (prototype kind 0x1d), 2 = other Objekt | d2_SelectedItem. |
| `person` | input | int | 0 | 0..3 | d2_SelectedPerson, 0 for none. |
| `count` | input | int | 0 | 0..8 | sv_SelectedPersonCount. |
| `guard_flag` | input | bool | 0 |  | Low byte of sv_SelectionGuardFlag. |
| `focused` | input | bool | 0 |  | d3_FocusedEntityObject != 0. |
| `sv_building` | input | bool | 0 |  | sv_SelectedBuilding != 0 (an Objekt record picked inside a building). |
| `selected_building` | input | bool | 0 |  | d2_SelectedBuilding != 0. |
| `interior` | input | int | 0 | 0 = none, 1 = own building, 2 = foreign building | d2_InteriorBuilding. |
| `visited` | input | bool | 0 |  | d2_VisitedBuilding != 0. |
| `dirty` | input | bool | 0 |  | d2_SelectionPanelDirty. Set to 1 by d2_DestroyAllHudPanels, cleared by the rebuild. |
| `form` | internal | int | 0 | 0 = none, 1 = standard, 2 = Gebaeude, 3 = item, 4 = person, 5 = group, 6 = Transporter | Panel opened by this rebuild. |
| `p_item` | internal | int | 0 |  | Snapshot d2_LastSelectedItem. |
| `p_person` | internal | int | 0 |  | Snapshot d2_PrevSelectedPerson. |
| `p_count` | internal | int | 0 |  | Snapshot d2_PrevSelectedCount. |
| `p_guard` | internal | bool | 0 |  | Snapshot at 0x774790. |
| `p_sv` | internal | bool | 0 |  | Snapshot d2_PrevSelectedBuilding. |
| `p_sel` | internal | bool | 0 |  | Snapshot d2_LastSelectedBuilding. |
| `p_int` | internal | int | 0 |  | Snapshot d2_PrevInteriorBuilding. |
| `p_vis` | internal | bool | 0 |  | Snapshot d2_PrevVisitedBuilding. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateSelectionPanels` | native disassembly | NEAR_MATCHING | GOLDTL `0x0052f7b0` | [`d2_UpdateSelectionPanels.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateSelectionPanels.c) |

## Sub-machines

- [Selection info panel buttons](ui-d2-selection-panel-buttons.md): Click routing for the three action buttons of the selection info panel: the top button (options or tech tree), the inventory button and the target picker button. Each handler is a nested modal call. The function also sets the enabled state of the inventory button every frame.
- [Selection info panel content refresh](ui-d2-selection-panel-refresh.md): Routes the per frame content refresh of the open info panel by what is selected: a building, a person or a Transporter (cart). Each branch rewrites the panel text and owns the four slot icon elements.

## Notes

- The C body is SIZE_MISMATCH on GOLDTL, GOLDDETL and GOLD. The compare chain (0x0052fb1d to 0x0052fba1), the opener choice (0x0052fbb2 to 0x0052fc53) and the snapshot stores (0x0052fc6a to 0x0052fdd1) were read from the GOLDTL bytes and agree with the C.
- Every opener returns without action when d2_InfoPanelFormId is not -1, so only the first successful opener of a rebuild creates the form. The form values of the first phase follow d2_OpenBuildingInfoPanel.c:50 to 67.
- Openers can decline for reasons not modelled here: d2_OpenTransporterInfoPanel needs gm_ResolveParentEntity to succeed, d2_ShowGebaeudeItemInfoPanel skips item types 0x92 to 0x97 and 0x2db. The panel then stays closed, or the second phase opens another one.
- When the rebuild is caused by the dirty flag alone and a person is still selected, the person branch at 0x0052fc2e opens nothing because person and count equal their snapshots. d2_DestroyAllHudPanels (0x00527420) sets the dirty flag 0x6a2524 but does not reset the snapshots; the GOLDTL image references the person snapshot 0x77478c and the count snapshot 0x774794 only inside this function.
- All snapshot stores write the current values. The path at 0x0052fca4 writes 0 to the interior and visited snapshots, which equals their current values on that path. d2_LastFocusedEntityObject (0x774648) is stored but never compared in this function.
- The five openers are called only from this function. A selected building reaches d2_ShowBuildingInfoPanel only through the second phase, which needs d3_FocusedEntityObject, an interior building or a visited building; otherwise the first phase opens the standard panel.
- The model applies the second phase test at 0x0052fd0d with the first phase result; natively it reads d2_InfoPanelFormId == -1.
