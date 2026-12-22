# Selection info panel buttons

Generated from [`data/ui/ui-d2-selection-panel-buttons.json`](../../data/ui/ui-d2-selection-panel-buttons.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md) / [Selection info panel](ui-d2-selection-info-panel.md)

Click routing for the three action buttons of the selection info panel: the top button (options or tech tree), the inventory button and the target picker button. Each handler is a nested modal call. The function also sets the enabled state of the inventory button every frame.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-selection-panel-buttons)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 6 | 13 | `d2_CurrentElementId` |

Reviewed: a second reader compared every transition with the code.

![Selection info panel buttons](../../svg/ui/ui-d2-selection-panel-buttons.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Waiting for a click" as s0
    state "In d2_RunTechTreeDialog" as s1
    state "In d2_RunGebaeudeOptionenDialog" as s2
    state "In d2_ShowGebaeudeOptions" as s3
    state "In d2_RunTradeInventoryPanel" as s4
    state "In d2_OpenTargetPicker" as s5
    [*] --> s0
    s0 --> s0: frame
    s0 --> s1: click-top [visited && flag10]
    s0 --> s2: click-top [interior && !sv_building]
    s0 --> s1: click-top [interior && flag10]
    s0 --> s3: click-top [selected && (cat == 3 || cat == 5) && flag10]
    s0 --> s2: click-top [selected]
    s0 --> s4: click-inventory [selected && !is_town && (cat == 1 || cat == 2 |…]
    s0 --> s5: click-picker [tut_80]
    s1 --> s0: returned
    s2 --> s0: returned
    s3 --> s0: returned
    s4 --> s0: returned
    s5 --> s0: returned
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for a click |  | initial | No handler is running. Clicks are tested once per frame. |  |
| In d2_RunTechTreeDialog |  | normal | Upgrade tree of the visited or interior building. |  |
| In d2_RunGebaeudeOptionenDialog |  | normal | Gebaeude (building) options dialog. |  |
| In d2_ShowGebaeudeOptions |  | normal | Nested call of d2_ShowGebaeudeOptions for a selected building of category 3 or 5. |  |
| In d2_RunTradeInventoryPanel |  | normal | Wrapped in d2_DispatchTutorialInput(0x12, building, 0 and 1, 0). Afterwards d2_SelectedBuilding is restored and d2_ResetUiInputAndBounds runs. |  |
| In d2_OpenTargetPicker |  | normal | Query with field 5 set to 4, wrapped in d2_DispatchTutorialInput(0xf, 0, 0 and 1, 0). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for a click | frame |  | Waiting for a click | Enable the inventory button unless a building is selected that lacks both queried entries. | `inv_enabled = !selected \|\| q_2a \|\| q_116` | `gm_QueryEntities` `d2_SetElementEnabled` | `0x0052f829` |
| 1 | Waiting for a click | click-top | `visited && flag10` | In d2_RunTechTreeDialog | Visited building with UI flag 0x10: open its tech tree. |  | `gm_GetEntityUiFlags` `d2_RunTechTreeDialog` | `0x0052f90b` |
| 2 | Waiting for a click | click-top | `interior && !sv_building` | In d2_RunGebaeudeOptionenDialog | Inside a building with no record picked: open the building options dialog. |  | `d2_RunGebaeudeOptionenDialog` | `0x0052f92d` |
| 3 | Waiting for a click | click-top | `interior && flag10` | In d2_RunTechTreeDialog | Second argument is the type word of the sv_SelectedBuilding record. |  | `d2_RunTechTreeDialog` | `0x0052f945` |
| 4 | Waiting for a click | click-top | `selected && (cat == 3 \|\| cat == 5) && flag10` | In d2_ShowGebaeudeOptions | Selected building of category 3 or 5 with UI flag 0x10: show its options. |  | `gm_GetBuildingTypeCategory` `gm_GetEntityUiFlags` `d2_ShowGebaeudeOptions` | `0x0052f99f` |
| 5 | Waiting for a click | click-top | `selected` | In d2_RunGebaeudeOptionenDialog | Any other selected building: open the building options dialog. |  | `d2_RunGebaeudeOptionenDialog` | `0x0052f9b3` |
| 6 | Waiting for a click | click-inventory | `selected && !is_town && (cat == 1 \|\| cat == 2 \|\| cat == 4 \|\| cat == 7 \|\| cat == 8 \|\| proto_special) && tut_400` | In d2_RunTradeInventoryPanel | Selected building with a trade inventory and the tutorial allows it: open the inventory panel. |  | `d2_TutorialAllowsFlag` `gm_GetEntityUiFlags` `d2_DispatchTutorialInput` `d2_RunTradeInventoryPanel` `d2_ResetUiInputAndBounds` | `0x0052fa8a` |
| 7 | Waiting for a click | click-picker | `tut_80` | In d2_OpenTargetPicker | The tutorial allows it: open the target picker. |  | `d2_TutorialAllowsFlag` `d2_DispatchTutorialInput` `d2_OpenTargetPicker` | `0x0052fb05` |
| 8 | In d2_RunTechTreeDialog | returned |  | Waiting for a click | The handler returned. The frame continues with the content refresh. |  |  | `0x0052fb18` |
| 9 | In d2_RunGebaeudeOptionenDialog | returned |  | Waiting for a click | The handler returned. The frame continues with the content refresh. |  |  | `0x0052fb18` |
| 10 | In d2_ShowGebaeudeOptions | returned |  | Waiting for a click | The handler returned. The frame continues with the content refresh. |  |  | `0x0052fb18` |
| 11 | In d2_RunTradeInventoryPanel | returned |  | Waiting for a click | The handler returned. The frame continues with the content refresh. |  |  | `0x0052fb18` |
| 12 | In d2_OpenTargetPicker | returned |  | Waiting for a click | The handler returned. The frame continues with the content refresh. |  |  | `0x0052fb18` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | Frame without a button click | A frame passes while a building is selected and the player does not click one of the three buttons. |
| `click-top` | Click d2_InfoPanelTopButtonId | main_LoopFlags has mask 0x2000, d2_DialogButtonAction != -1 and d2_CurrentElementId is the button. |
| `click-inventory` | Click d2_InfoPanelInventoryBtnId | Same conditions for the inventory button. |
| `click-picker` | Click d2_InfoPanelPickerBtnId | Same conditions for the picker button. |
| `returned` | Handler returns | The player has closed the screen that the button opened. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `visited` | input | bool | 0 |  | d2_VisitedBuilding != 0. |
| `interior` | input | bool | 0 |  | d2_InteriorBuilding != 0. |
| `sv_building` | input | bool | 0 |  | sv_SelectedBuilding != 0. |
| `selected` | input | bool | 0 |  | d2_SelectedBuilding != 0. |
| `flag10` | input | bool | 0 |  | Mask 0x10 of gm_GetEntityUiFlags for the building the branch uses (stored in d2_ScratchEntityUiFlags). |
| `cat` | input | int | 0 | 0..8 | gm_GetBuildingTypeCategory of the selected building's type. |
| `is_town` | input | bool | 0 |  | Selected building type byte is 0x47. |
| `proto_special` | input | bool | 0 |  | First byte of the selected building's Gebaeude prototype is 0x10 or 0x1e. |
| `tut_400` | input | bool | 1 |  | d2_TutorialAllowsFlag(0x400) == 1. |
| `tut_80` | input | bool | 1 |  | d2_TutorialAllowsFlag(0x80) == 1. |
| `q_2a` | input | bool | 0 |  | gm_QueryEntities(selected+0x5d, 2, 6, 0, 0x2a) found an entry: the selected building holds a goods store object of type 0x2a. |
| `q_116` | input | bool | 0 |  | gm_QueryEntities(selected+0x5d, 2, 6, 0, 0x116) found an entry: the selected building holds a storage room (Lagerraum) object of type 0x116. |
| `inv_enabled` | output | bool | 1 |  | Enabled state of d2_InfoPanelInventoryBtnId. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateSelectionPanels` | native disassembly | NEAR_MATCHING | GOLDTL `0x0052f7b0` | [`d2_UpdateSelectionPanels.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateSelectionPanels.c) |

## Notes

- Read from the GOLDTL bytes (0x0052f7d7 to 0x0052fb18); the C body is SIZE_MISMATCH. The native test order is top button, then inventory button, then picker button; each needs mask 0x2000 in main_LoopFlags and d2_DialogButtonAction != -1.
- flag10 stands for one value per branch. Natively the top button path computes the flags for the visited building, the interior building (or its Objekt record when sv_SelectedBuilding is set) or the selected building, and recomputes them for the selected building before the category test at 0x0052f97d.
- With no visited, interior or selected building the top button does nothing (0x0052f8d5).
- The inventory handler stores gm_GetEntityUiFlags of the selected building in d2_SelectedEntityUiFlags (0x7746d8) before opening the panel.
- The query options are 6 (search child containers too) and 0 with an object type id (gm_QueryEntities.c, RELOC). 0x2a and 0x116 are the two kinds of goods store object in a building: gm_CollectBuildingStock (0x0050cce0, RELOC) reads the stock from the 0x2a object, else from the 0x116 object, and for 0x116 lists every good. he_RunRaubzug.c:315 and 397 show the text "Leider besitzt Ihr keinen Lagerraum" (no storage room) when the raider's home has no 0x116 object. So the inventory button is enabled only for a building with a goods store.
- After any handler the function continues with d2_UpdateSelectionPanel and the snapshot compare of ui-d2-selection-info-panel.
