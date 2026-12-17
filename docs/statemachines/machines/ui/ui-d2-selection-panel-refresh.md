# Selection info panel content refresh

Generated from [`data/ui/ui-d2-selection-panel-refresh.json`](../../data/ui/ui-d2-selection-panel-refresh.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md) / [Selection info panel](ui-d2-selection-info-panel.md)

Routes the per frame content refresh of the open info panel by what is selected: a building, a person or a Transporter (cart). Each branch rewrites the panel text and owns the four slot icon elements.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-selection-panel-refresh)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 6 | 36 |  |

Reviewed: a second reader compared every transition with the code.

![Selection info panel content refresh](../../svg/ui/ui-d2-selection-panel-refresh.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No panel, nothing done" as s0
    state "Building branch" as s1
    state "Own single person branch" as s2
    state "Other person or group branch" as s3
    state "Transporter branch" as s4
    state "Nothing to show" as s5
    [*] --> s0
    s0 --> s0: refresh [!form]
    s0 --> s1: refresh [building_ready]
    s0 --> s2: refresh [person && own_single]
    s0 --> s3: refresh [person]
    s0 --> s4: refresh [transporter_win && item == 1]
    s0 --> s5: refresh
    s1 --> s0: refresh [!form]
    s1 --> s1: refresh [building_ready]
    s1 --> s2: refresh [person && own_single]
    s1 --> s3: refresh [person]
    s1 --> s4: refresh [transporter_win && item == 1]
    s1 --> s5: refresh
    s2 --> s0: refresh [!form]
    s2 --> s1: refresh [building_ready]
    s2 --> s2: refresh [person && own_single]
    s2 --> s3: refresh [person]
    s2 --> s4: refresh [transporter_win && item == 1]
    s2 --> s5: refresh
    s3 --> s0: refresh [!form]
    s3 --> s1: refresh [building_ready]
    s3 --> s2: refresh [person && own_single]
    s3 --> s3: refresh [person]
    s3 --> s4: refresh [transporter_win && item == 1]
    s3 --> s5: refresh
    s4 --> s0: refresh [!form]
    s4 --> s1: refresh [building_ready]
    s4 --> s2: refresh [person && own_single]
    s4 --> s3: refresh [person]
    s4 --> s4: refresh [transporter_win && item == 1]
    s4 --> s5: refresh
    s5 --> s0: refresh [!form]
    s5 --> s1: refresh [building_ready]
    s5 --> s2: refresh [person && own_single]
    s5 --> s3: refresh [person]
    s5 --> s4: refresh [transporter_win && item == 1]
    s5 --> s5: refresh
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No panel, nothing done |  | initial | d2_InfoPanelFormId is -1 and the function returns at once. |  |
| Building branch |  | normal | Name line, mood gauge 0 to 100 and the work progress of the building icon. | [Building panel work icon](ui-d2-building-panel-work-icon.md) |
| Own single person branch |  | normal | Health line, up to four gear icons from d2_GetEntityGearIcons (images for ids 0xdf to 0x3ba) and the portrait progress of the person's current action. |  |
| Other person or group branch |  | normal | Health line only when the count is below 2. The four slot icons are destroyed. |  |
| Transporter branch |  | normal | Load gauge from item+0x12, owner line, one image and amount label per cargo entry (x from 3 in steps of 0x20 while below 0x83). A click on d2_InfoPanelTradeRouteBtnId runs d2_RunTradeRouteEditor first. |  |
| Nothing to show |  | normal | The slot icons are destroyed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No panel, nothing done | refresh | `!form` | No panel, nothing done | No panel form: the function returns at once. |  |  | `0x0052ea4d` |
| 1 | No panel, nothing done | refresh | `building_ready` | Building branch | A building is selected and its gauge and icon exist: refresh the building panel. |  | `gm_GetEntityMood` `d2_SetForm` `io_AppendText` `d2_SetElementValue` | `0x0052ea79` |
| 2 | No panel, nothing done | refresh | `person && own_single` | Own single person branch | Own single person: rebuild the gear icons and update the action progress. |  | `d2_DestroyElement` `d2_GetEntityGearIcons` `d2_AddWindowImage` `d2_AddElementToWindow` | `0x0052ef4f` |
| 3 | No panel, nothing done | refresh | `person` | Other person or group branch | Foreign person or a group: destroy the slot icons. |  | `d2_DestroyElement` | `0x0052f47c` |
| 4 | No panel, nothing done | refresh | `transporter_win && item == 1` | Transporter branch | Transporter selected and its window exists: rebuild the cargo list. |  | `d2_RunTradeRouteEditor` `d2_ClearWindowChildren` `d2_AddWindowImage` `d2_ShowTxt` | `0x0052f50d` |
| 5 | No panel, nothing done | refresh |  | Nothing to show | Nothing matches: destroy the slot icons. |  | `d2_DestroyElement` | `0x0052f6dd` |
| 6 | Building branch | refresh | `!form` | No panel, nothing done | No panel form: the function returns at once. |  |  | `0x0052ea4d` |
| 7 | Building branch | refresh | `building_ready` | Building branch | A building is selected and its gauge and icon exist: refresh the building panel. |  | `gm_GetEntityMood` `d2_SetForm` `io_AppendText` `d2_SetElementValue` | `0x0052ea79` |
| 8 | Building branch | refresh | `person && own_single` | Own single person branch | Own single person: rebuild the gear icons and update the action progress. |  | `d2_DestroyElement` `d2_GetEntityGearIcons` `d2_AddWindowImage` `d2_AddElementToWindow` | `0x0052ef4f` |
| 9 | Building branch | refresh | `person` | Other person or group branch | Foreign person or a group: destroy the slot icons. |  | `d2_DestroyElement` | `0x0052f47c` |
| 10 | Building branch | refresh | `transporter_win && item == 1` | Transporter branch | Transporter selected and its window exists: rebuild the cargo list. |  | `d2_RunTradeRouteEditor` `d2_ClearWindowChildren` `d2_AddWindowImage` `d2_ShowTxt` | `0x0052f50d` |
| 11 | Building branch | refresh |  | Nothing to show | Nothing matches: destroy the slot icons. |  | `d2_DestroyElement` | `0x0052f6dd` |
| 12 | Own single person branch | refresh | `!form` | No panel, nothing done | No panel form: the function returns at once. |  |  | `0x0052ea4d` |
| 13 | Own single person branch | refresh | `building_ready` | Building branch | A building is selected and its gauge and icon exist: refresh the building panel. |  | `gm_GetEntityMood` `d2_SetForm` `io_AppendText` `d2_SetElementValue` | `0x0052ea79` |
| 14 | Own single person branch | refresh | `person && own_single` | Own single person branch | Own single person: rebuild the gear icons and update the action progress. |  | `d2_DestroyElement` `d2_GetEntityGearIcons` `d2_AddWindowImage` `d2_AddElementToWindow` | `0x0052ef4f` |
| 15 | Own single person branch | refresh | `person` | Other person or group branch | Foreign person or a group: destroy the slot icons. |  | `d2_DestroyElement` | `0x0052f47c` |
| 16 | Own single person branch | refresh | `transporter_win && item == 1` | Transporter branch | Transporter selected and its window exists: rebuild the cargo list. |  | `d2_RunTradeRouteEditor` `d2_ClearWindowChildren` `d2_AddWindowImage` `d2_ShowTxt` | `0x0052f50d` |
| 17 | Own single person branch | refresh |  | Nothing to show | Nothing matches: destroy the slot icons. |  | `d2_DestroyElement` | `0x0052f6dd` |
| 18 | Other person or group branch | refresh | `!form` | No panel, nothing done | No panel form: the function returns at once. |  |  | `0x0052ea4d` |
| 19 | Other person or group branch | refresh | `building_ready` | Building branch | A building is selected and its gauge and icon exist: refresh the building panel. |  | `gm_GetEntityMood` `d2_SetForm` `io_AppendText` `d2_SetElementValue` | `0x0052ea79` |
| 20 | Other person or group branch | refresh | `person && own_single` | Own single person branch | Own single person: rebuild the gear icons and update the action progress. |  | `d2_DestroyElement` `d2_GetEntityGearIcons` `d2_AddWindowImage` `d2_AddElementToWindow` | `0x0052ef4f` |
| 21 | Other person or group branch | refresh | `person` | Other person or group branch | Foreign person or a group: destroy the slot icons. |  | `d2_DestroyElement` | `0x0052f47c` |
| 22 | Other person or group branch | refresh | `transporter_win && item == 1` | Transporter branch | Transporter selected and its window exists: rebuild the cargo list. |  | `d2_RunTradeRouteEditor` `d2_ClearWindowChildren` `d2_AddWindowImage` `d2_ShowTxt` | `0x0052f50d` |
| 23 | Other person or group branch | refresh |  | Nothing to show | Nothing matches: destroy the slot icons. |  | `d2_DestroyElement` | `0x0052f6dd` |
| 24 | Transporter branch | refresh | `!form` | No panel, nothing done | No panel form: the function returns at once. |  |  | `0x0052ea4d` |
| 25 | Transporter branch | refresh | `building_ready` | Building branch | A building is selected and its gauge and icon exist: refresh the building panel. |  | `gm_GetEntityMood` `d2_SetForm` `io_AppendText` `d2_SetElementValue` | `0x0052ea79` |
| 26 | Transporter branch | refresh | `person && own_single` | Own single person branch | Own single person: rebuild the gear icons and update the action progress. |  | `d2_DestroyElement` `d2_GetEntityGearIcons` `d2_AddWindowImage` `d2_AddElementToWindow` | `0x0052ef4f` |
| 27 | Transporter branch | refresh | `person` | Other person or group branch | Foreign person or a group: destroy the slot icons. |  | `d2_DestroyElement` | `0x0052f47c` |
| 28 | Transporter branch | refresh | `transporter_win && item == 1` | Transporter branch | Transporter selected and its window exists: rebuild the cargo list. |  | `d2_RunTradeRouteEditor` `d2_ClearWindowChildren` `d2_AddWindowImage` `d2_ShowTxt` | `0x0052f50d` |
| 29 | Transporter branch | refresh |  | Nothing to show | Nothing matches: destroy the slot icons. |  | `d2_DestroyElement` | `0x0052f6dd` |
| 30 | Nothing to show | refresh | `!form` | No panel, nothing done | No panel form: the function returns at once. |  |  | `0x0052ea4d` |
| 31 | Nothing to show | refresh | `building_ready` | Building branch | A building is selected and its gauge and icon exist: refresh the building panel. |  | `gm_GetEntityMood` `d2_SetForm` `io_AppendText` `d2_SetElementValue` | `0x0052ea79` |
| 32 | Nothing to show | refresh | `person && own_single` | Own single person branch | Own single person: rebuild the gear icons and update the action progress. |  | `d2_DestroyElement` `d2_GetEntityGearIcons` `d2_AddWindowImage` `d2_AddElementToWindow` | `0x0052ef4f` |
| 33 | Nothing to show | refresh | `person` | Other person or group branch | Foreign person or a group: destroy the slot icons. |  | `d2_DestroyElement` | `0x0052f47c` |
| 34 | Nothing to show | refresh | `transporter_win && item == 1` | Transporter branch | Transporter selected and its window exists: rebuild the cargo list. |  | `d2_RunTradeRouteEditor` `d2_ClearWindowChildren` `d2_AddWindowImage` `d2_ShowTxt` | `0x0052f50d` |
| 35 | Nothing to show | refresh |  | Nothing to show | Nothing matches: destroy the slot icons. |  | `d2_DestroyElement` | `0x0052f6dd` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `refresh` | d2_UpdateSelectionPanel() | Called by d2_UpdateSelectionPanels each frame and after each opener. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `form` | input | bool | 1 |  | d2_InfoPanelFormId != -1. |
| `building_ready` | input | bool | 0 |  | d2_SelectedBuilding != 0, d2_CurrentValueBar != -1 and d2_InfoPanelBuildingIconId != -1. |
| `person` | input | bool | 0 |  | d2_SelectedPerson != 0. |
| `own_single` | input | bool | 0 |  | The person's employer building (+0x16c) belongs to the local player and sv_SelectedPersonCount is below 2. |
| `transporter_win` | input | bool | 0 |  | d2_TransporterPanelWinId != -1. |
| `item` | input | int | 0 | 0 = none, 1 = Transporter (prototype kind 0x1d), 2 = other Objekt | d2_SelectedItem. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateSelectionPanel` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0052ea30` | [`d2_UpdateSelectionPanel.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateSelectionPanel.c) |

## Sub-machines

- [Building panel work icon](ui-d2-building-panel-work-icon.md): The work marker (element 0x4ff) on the building info panel shows that the selected building is being renovated, built or upgraded, or that one of its rooms is. It is created when one of four work flags is set and a matching Handlung (action) record exists, and destroyed when no flag is set.

## Notes

- The C body is SIZE_MISMATCH on GOLDTL, GOLDDETL and GOLD. The branch tests, the slot icon loops and the constants below were read from the GOLDTL bytes (3289 bytes) and agree with the C. The progress ratios were checked instruction by instruction and agree too: the building icon (0x0052eb5a to 0x0052ee31) uses elapsed / total minutes for actions 0x1c, 0x1e and 0x1f without a zero test, and for action 0xd uses +0xc8 / +0xc4 from phase 4 on, at least 0.01, or 0.05 when no action exists (constants 0x662b10 and 0x6640e8). The person portrait (0x0052f028 to 0x0052f426) skips the division when the total is 0.0 (0x6628a8) and then keeps 0; the 0.01 constant is 0x662910.
- Portrait progress of an own person by the kind byte of its action record (+0x17c), read at 0x0052f028 to 0x0052f3d9: 0x8f, 0x16 elapsed from +0x44 to +0xb8; 0x40 phase (+0x70) below 2 gives 0.01, phase 2 runs from +0x44 to +0x52; 0x61 eight hours from +0xc4; 0x43 0x18 (24) hours from +0x44; 0x62 phase below 4 gives 0.01, phase 4 runs 0x60 (96) hours from +0x44; 0x65 phase below 2 gives 0.01, otherwise 0x18 (24) hours; 0x48 phase below 1 gives 0.01, phase 1 runs from +0x44 to +0xcc; 0x6c from +0x44 to +0xb4. Other kinds give 0. This is a pure mapping and has no machine of its own.
- A transporter window with a selected item that is not a Transporter (0x0052f507) also ends in the cleared state after the icons are destroyed.
- The trade route click needs d2_InfoPanelTradeRouteBtnId != -1, d2_DialogButtonAction != -1, the button as current element and bit 0x2000 of main_LoopFlags (0x0052f50d to 0x0052f531).
