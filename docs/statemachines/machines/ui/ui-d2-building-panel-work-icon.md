# Building panel work icon

Generated from [`data/ui/ui-d2-building-panel-work-icon.json`](../../data/ui/ui-d2-building-panel-work-icon.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md) / [Selection info panel](ui-d2-selection-info-panel.md) / [Selection info panel content refresh](ui-d2-selection-panel-refresh.md)

The work marker (element 0x4ff) on the building info panel shows that the selected building is being renovated, built or upgraded, or that one of its rooms is. It is created when one of four work flags is set and a matching Handlung (action) record exists, and destroyed when no flag is set.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-building-panel-work-icon)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 6 | `d2_InfoPanelSlotIconIds[0]` |

Reviewed: a second reader compared every transition with the code.

![Building panel work icon](../../svg/ui/ui-d2-building-panel-work-icon.svg)

```mermaid
stateDiagram-v2
    state "-1 No marker" as s0
    state "Marker element exists" as s1
    [*] --> s0
    s0 --> s1: refresh [f4 && handlung]
    s0 --> s1: refresh [!f4 && f1 && handlung]
    s0 --> s1: refresh [!f4 && !f1 && f40 && handlung]
    s0 --> s1: refresh [!f4 && !f1 && !f40 && f80 && handlung]
    s1 --> s0: refresh [!f4 && !f1 && !f40 && !f80]
    s1 --> s0: cleared
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| -1 No marker | `-1` | initial | d2_InfoPanelSlotIconIds[0] is -1: no marker on the panel. |  |
| Marker element exists |  | normal | Element 0x4ff at x = (window width - 0x30) / 2 + 0x2f, y = 0x4c on page 0 of the form. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | -1 No marker | refresh | `f4 && handlung` | Marker element exists | The building is renovated (work mask 4) and its Handlung record was found: add the marker and write the progress. | `kind = 0x1c` | `d2_SetForm` `d2_AddElementToWindow` `he_StartHandlungSearch` `gm_GetElapsedMinutes` | `0x0052ec14` |
| 1 | -1 No marker | refresh | `!f4 && f1 && handlung` | Marker element exists | The building is built (work mask 1) and its Handlung record was found: add the marker and write the progress. | `kind = 0xd` | `d2_SetForm` `d2_AddElementToWindow` `he_StartHandlungSearch` `gm_GetElapsedMinutes` | `0x0052ecc1` |
| 2 | -1 No marker | refresh | `!f4 && !f1 && f40 && handlung` | Marker element exists | The building is upgraded (work mask 0x40) and its Handlung record was found: add the marker and write the progress. | `kind = 0x1e` | `d2_SetForm` `d2_AddElementToWindow` `he_StartHandlungSearch` `gm_GetElapsedMinutes` | `0x0052edad` |
| 3 | -1 No marker | refresh | `!f4 && !f1 && !f40 && f80 && handlung` | Marker element exists | The building is getting a room upgrade (work mask 0x80) and its Handlung record was found: add the marker and write the progress. | `kind = 0x1f` | `d2_SetForm` `d2_AddElementToWindow` `he_StartHandlungSearch` `gm_GetElapsedMinutes` | `0x0052ee78` |
| 4 | Marker element exists | refresh | `!f4 && !f1 && !f40 && !f80` | -1 No marker | No work is going on any more (no work flag is set): destroy the marker. | `kind = 0` | `d2_DestroyElement` | `0x0052ee9e` |
| 5 | Marker element exists | cleared |  | -1 No marker | The slot icons are destroyed by another branch or together with the panel. | `kind = 0` | `d2_DestroyElement` | `0x0052f6e9` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `refresh` | Building branch of d2_UpdateSelectionPanel() | See ui-d2-selection-panel-refresh. |
| `cleared` | Another branch or panel teardown | The person, Transporter and empty branches and d2_DestroySelectionPanel destroy all four slot icons. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `f4` | input | bool | 0 |  | Mask 4 of the word at building+0x5a: the building is renovated. Handlung kind 0x1c, HE_GEB_RENOVIEREN (renovate the building). |
| `f1` | input | bool | 0 |  | Mask 1 of the word at building+0x5a: the building is built. Handlung kind 0xd, HE_GEBAEUDE_BAUEN (construct the building). |
| `f40` | input | bool | 0 |  | Mask 0x40 of the word at building+0x5a: the building is upgraded. Handlung kind 0x1e, HE_GEB_UPGRADEN (upgrade the building). |
| `f80` | input | bool | 0 |  | Mask 0x80 of the word at building+0x5a: the building is getting a room upgrade. Handlung kind 0x1f, HE_GEB_RAUM_UPGRADEN (upgrade a room). |
| `handlung` | input | bool | 0 |  | he_StartHandlungSearch(2, 0, kind, 3, building+1) found a record. |
| `kind` | output | int | 0 | 0 = none, 13 = 0xd construction, 28 = 0x1c renovation, 30 = 0x1e building upgrade, 31 = 0x1f room upgrade | Handlung kind whose progress the building icon shows. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateSelectionPanel` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0052ea30` | [`d2_UpdateSelectionPanel.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateSelectionPanel.c) |

## Notes

- Read from the GOLDTL bytes (0x0052eb5e to 0x0052eeb6); the C body is SIZE_MISMATCH.
- A set flag without a record leaves the marker as it is. For masks 4, 0x40 and 0x80 the function returns before touching the progress field. For mask 1 the progress field is written 0.05 without a record and with a record in phase (+0x70) below 4; from phase 4 on it is +0xc8 / +0xc4, never below 0.01 (floats 0x662b10 and 0x6640e8 read from the binary).
- For the renovation (0x1c) and the upgrades (0x1e, 0x1f) the progress is elapsed minutes from +0x44 to now over the minutes from +0x44 to +0xb8 (kind 0x1c) or +0x52 (kinds 0x1e and 0x1f).
- The meaning of the four bits of building+0x5a follows from the Handlung kind searched for each bit and its name in he_ActionNames.
- The same array slot holds the first gear icon in the person branch and the first cargo image in the Transporter branch.
