# Info panel slot (right side panel)

Generated from [`data/ui/ui-d2-info-panel-open.json`](../../data/ui/ui-d2-info-panel-open.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

The right edge of the HUD has one info panel slot. d2_InfoPanelFormId holds the form shown there or -1. Three open functions modelled here fill the slot only while it is empty, and d2_DestroySelectionPanel empties it. d2_ShowBuildingInfoPanel and d2_ShowGebaeudeItemInfoPanel also load panel\infopanel_gebaeude into the same slot when it is empty; they are not modelled here.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-info-panel-open)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 5 | 22 | `d2_InfoPanelFormId` |

Reviewed: a second reader compared every transition with the code.

![Info panel slot (right side panel)](../../svg/ui/ui-d2-info-panel-open.svg)

```mermaid
stateDiagram-v2
    state "No panel" as s0
    state "Standard panel" as s1
    state "Gebaeude (building) panel" as s2
    state "Personen (person) panel" as s3
    state "Transporter (cart) panel" as s4
    [*] --> s0
    s0 --> s1: open-building [!interior && !visiting]
    s0 --> s2: open-building [interior && own_building]
    s0 --> s0: open-building
    s0 --> s3: open-person
    s0 --> s4: open-transporter [has_parent]
    s0 --> s0: open-transporter
    s1 --> s1: open-building
    s1 --> s1: open-person
    s1 --> s1: open-transporter
    s1 --> s0: destroy
    s2 --> s2: open-building
    s2 --> s2: open-person
    s2 --> s2: open-transporter
    s2 --> s0: destroy
    s3 --> s3: open-building
    s3 --> s3: open-person
    s3 --> s3: open-transporter
    s3 --> s0: destroy
    s4 --> s4: open-building
    s4 --> s4: open-person
    s4 --> s4: open-transporter
    s4 --> s0: destroy
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No panel | `-1` | initial | The slot is empty. The right edge of the HUD shows nothing. |  |
| Standard panel |  | normal | Form panel\infopanel_standard with the build and picker buttons, shown on the town map. |  |
| Gebaeude (building) panel |  | normal | Form panel\infopanel_gebaeude for the player's own building the camera is in. |  |
| Personen (person) panel |  | normal | Form panel\infopanel_personen for the selected person or group. |  |
| Transporter (cart) panel |  | normal | Form panel\infopanel_transporter for the selected cart. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No panel | open-building | `!interior && !visiting` | Standard panel | The player is on the town map and in no building. The standard panel with the build button and the picker button appears. |  | `d2_LoadForm` `d2_CreateWindowTextButton` | `d2_OpenBuildingInfoPanel.c:55` |
| 1 | No panel | open-building | `interior && own_building` | Gebaeude (building) panel | The player is inside one of their own buildings. The panel shows owner, building name, picture and a mood gauge. Building type 0x1e gets a planting button, others the picker button. |  | `gm_GetEntityMood` `d2_LoadForm` `io_AppendText` `d2_AddWindowValueGauge` `d2_CreateWindowTextButton` | `d2_OpenBuildingInfoPanel.c:65` |
| 2 | No panel | open-building |  | No panel | The player visits a foreign building or one without interior data. No panel is shown. |  |  | `d2_OpenBuildingInfoPanel.c:53` |
| 3 | No panel | open-person |  | Personen (person) panel | The player selected one or more persons. For a single person the panel shows name, health in percent, a relation gauge and the portrait. For several it shows only the count. |  | `d2_LoadForm` `gm_GetEntityRelation` `gm_GetEntityHealthRatio` `d2_AddWindowValueGauge` `d2_AddElementToWindow` | `d2_OpenPersonInfoPanel.c:130` |
| 4 | No panel | open-transporter | `has_parent` | Transporter (cart) panel | The player selected a cart. The panel shows its owner, type picture and a condition gauge. The owner also gets a trade route button. |  | `gm_ResolveParentEntity` `d2_LoadForm` `d2_AddWindowValueGauge` `d2_CreateWindowTextButton` | `d2_OpenTransporterInfoPanel.c:61` |
| 5 | No panel | open-transporter |  | No panel | The cart has no owning building record, so no panel is shown. |  |  | `d2_OpenTransporterInfoPanel.c:60` |
| 6 | Standard panel | open-building |  | Standard panel | A panel is already on screen (the outdoor build panel), so the request is ignored. |  |  | `d2_OpenBuildingInfoPanel.c:48` |
| 7 | Standard panel | open-person |  | Standard panel | A panel is already on screen (the outdoor build panel), so the request is ignored. |  |  | `d2_OpenPersonInfoPanel.c:127` |
| 8 | Standard panel | open-transporter |  | Standard panel | A panel is already on screen (the outdoor build panel), so the request is ignored. |  |  | `d2_OpenTransporterInfoPanel.c:58` |
| 9 | Standard panel | destroy |  | No panel | The selection changed or was cleared. The outdoor build panel is removed and all its button ids are forgotten. |  | `d2_DestroyElement` `d2_DestroyForm` | `d2_DestroySelectionPanel.c:32` |
| 10 | Gebaeude (building) panel | open-building |  | Gebaeude (building) panel | A panel is already on screen (the building panel), so the request is ignored. |  |  | `d2_OpenBuildingInfoPanel.c:48` |
| 11 | Gebaeude (building) panel | open-person |  | Gebaeude (building) panel | A panel is already on screen (the building panel), so the request is ignored. |  |  | `d2_OpenPersonInfoPanel.c:127` |
| 12 | Gebaeude (building) panel | open-transporter |  | Gebaeude (building) panel | A panel is already on screen (the building panel), so the request is ignored. |  |  | `d2_OpenTransporterInfoPanel.c:58` |
| 13 | Gebaeude (building) panel | destroy |  | No panel | The selection changed or was cleared. The building panel is removed and all its button ids are forgotten. |  | `d2_DestroyElement` `d2_DestroyForm` | `d2_DestroySelectionPanel.c:32` |
| 14 | Personen (person) panel | open-building |  | Personen (person) panel | A panel is already on screen (the person panel), so the request is ignored. |  |  | `d2_OpenBuildingInfoPanel.c:48` |
| 15 | Personen (person) panel | open-person |  | Personen (person) panel | A panel is already on screen (the person panel), so the request is ignored. |  |  | `d2_OpenPersonInfoPanel.c:127` |
| 16 | Personen (person) panel | open-transporter |  | Personen (person) panel | A panel is already on screen (the person panel), so the request is ignored. |  |  | `d2_OpenTransporterInfoPanel.c:58` |
| 17 | Personen (person) panel | destroy |  | No panel | The selection changed or was cleared. The person panel is removed and all its button ids are forgotten. |  | `d2_DestroyElement` `d2_DestroyForm` | `d2_DestroySelectionPanel.c:32` |
| 18 | Transporter (cart) panel | open-building |  | Transporter (cart) panel | A panel is already on screen (the transporter panel), so the request is ignored. |  |  | `d2_OpenBuildingInfoPanel.c:48` |
| 19 | Transporter (cart) panel | open-person |  | Transporter (cart) panel | A panel is already on screen (the transporter panel), so the request is ignored. |  |  | `d2_OpenPersonInfoPanel.c:127` |
| 20 | Transporter (cart) panel | open-transporter |  | Transporter (cart) panel | A panel is already on screen (the transporter panel), so the request is ignored. |  |  | `d2_OpenTransporterInfoPanel.c:58` |
| 21 | Transporter (cart) panel | destroy |  | No panel | The selection changed or was cleared. The transporter panel is removed and all its button ids are forgotten. |  | `d2_DestroyElement` `d2_DestroyForm` | `d2_DestroySelectionPanel.c:32` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open-building` | d2_OpenBuildingInfoPanel() | The HUD wants the building or standard panel. |
| `open-person` | d2_OpenPersonInfoPanel(e) | The HUD wants the panel for the selected person or persons. |
| `open-transporter` | d2_OpenTransporterInfoPanel(e) | The HUD wants the panel for the selected cart. |
| `destroy` | d2_DestroySelectionPanel() | The HUD drops the current panel. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `interior` | input | bool | 0 |  | d2_InteriorBuilding is not null: the camera is inside a building. |
| `visiting` | input | bool | 0 |  | d2_VisitedBuilding is not null: the player is visiting a building. |
| `own_building` | input | bool | 1 |  | The interior building's owner slot is the local player. |
| `has_parent` | input | bool | 1 |  | gm_ResolveParentEntity found the building that owns the cart. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenBuildingInfoPanel` | C source | RELOC | GOLDTL `0x0052e5a0` | [`d2_OpenBuildingInfoPanel.c`](../../../../src/Develop/Units/d2.v1/d2_OpenBuildingInfoPanel.c) |
| `d2_OpenPersonInfoPanel` | C source | RELOC | GOLDTL `0x0052e7b0` | [`d2_OpenPersonInfoPanel.c`](../../../../src/Develop/Units/d2.v1/d2_OpenPersonInfoPanel.c) |
| `d2_OpenTransporterInfoPanel` | C source | RELOC | GOLDTL `0x0052e450` | [`d2_OpenTransporterInfoPanel.c`](../../../../src/Develop/Units/d2.v1/d2_OpenTransporterInfoPanel.c) |
| `d2_DestroySelectionPanel` | C source | RELOC | GOLDTL `0x0052f710` | [`d2_DestroySelectionPanel.c`](../../../../src/Develop/Units/d2.v1/d2_DestroySelectionPanel.c) |

## Notes

- The four panel states all store a form id in d2_InfoPanelFormId. Which panel it is follows from the function that created it.
- Line numbers of d2_OpenPersonInfoPanel are for the GOLDTL body (lines 132-174).
