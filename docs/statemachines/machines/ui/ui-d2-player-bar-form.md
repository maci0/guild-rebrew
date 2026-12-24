# Player bar form for person pick dialogs

Generated from [`data/ui/ui-d2-player-bar-form.json`](../../data/ui/ui-d2-player-bar-form.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

Dialogs that let the player pick one of their own people (training, healing, attack, Razzia, grave care and others) show the player bar, a side panel with up to 32 worker slots, in place of the info panel. d2_InitPlayerBar creates it once and d2_RestoreHudAfterDialog removes it and brings the info panel back.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-player-bar-form)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 5 | `d2_PlayerBarFormId` |

Reviewed: a second reader compared every transition with the code.

![Player bar form for person pick dialogs](../../svg/ui/ui-d2-player-bar-form.svg)

```mermaid
stateDiagram-v2
    state "-1 No player bar" as s0
    state "Player bar shown" as s1
    [*] --> s0
    s0 --> s1: init [load_ok]
    s0 --> s0: init
    s1 --> s1: init
    s1 --> s0: restore
    s0 --> s0: restore
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| -1 No player bar | `-1` | initial | The normal HUD with the info panel is shown. |  |
| Player bar shown |  | normal | The bar sits at the right screen edge (x = viewport width - 0x68, y = 0x106) with two scroll buttons and a picture (resource 0x51d). All 32 worker slots start empty. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | -1 No player bar | init | `load_ok` | Player bar shown | A pick dialog opens. The filter mode argument is stored, the info panel is hidden and selected entities with a stat category are deselected. | `info_visible = info_panel ? 0 : info_visible` | `d2_LoadForm` `d2_SetForm` `d2_GetWindowListItem` `d2_SetFormVisibility` `d2_AddWindowImage` | `d2_InitPlayerBar.c:52` |
| 1 | -1 No player bar | init |  | -1 No player bar | The form could not be loaded. The C body still writes control fields through the invalid id before this test. |  |  | `d2_InitPlayerBar.c:69` |
| 2 | Player bar shown | init |  | Player bar shown | The bar already exists, so the call does nothing. |  |  | `d2_InitPlayerBar.c:49` |
| 3 | Player bar shown | restore |  | -1 No player bar | The pick dialog ends. The bar is destroyed, the info panel returns and the selection panels are refreshed. | `info_visible = info_panel ? 1 : info_visible` | `d2_DestroyForm` `ResetDisplayCounters` `d2_SetFormVisibility` `d2_UpdateSelectionPanels` | `d2_RestoreHudAfterDialog.c:18` |
| 4 | -1 No player bar | restore |  | -1 No player bar | Restore without a bar still runs the same calls. d2_DestroyForm receives -1. | `info_visible = info_panel ? 1 : info_visible` | `d2_DestroyForm` `ResetDisplayCounters` `d2_SetFormVisibility` `d2_UpdateSelectionPanels` | `d2_RestoreHudAfterDialog.c:18` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | d2_InitPlayerBar(unused, filter mode) | A dialog that needs the player to pick one of their own people opens. |
| `restore` | d2_RestoreHudAfterDialog() | That dialog ends and the normal HUD should come back. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `low_res` | input | bool | 0 |  | main_ResolutionIndex is 0, which selects the first of two form files. |
| `info_panel` | input | bool | 1 |  | d2_InfoPanelFormId is not -1. |
| `load_ok` | input | bool | 1 |  | d2_LoadForm returned an id other than -1. |
| `info_visible` | output | bool | 1 |  | Visibility last set on the info panel. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_InitPlayerBar` | C source | RELOC | GOLDTL `0x0052a0c0` | [`d2_InitPlayerBar.c`](../../../../src/Develop/Units/d2.v1/d2_InitPlayerBar.c) |
| `d2_RestoreHudAfterDialog` | C source | RELOC | GOLDTL `0x0052a2d0` | [`d2_RestoreHudAfterDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RestoreHudAfterDialog.c) |

## Notes

- Both functions are RELOC in GOLDTL and GOLDDETL. d2_RestoreHudAfterDialog is also RELOC in GOLD (0x00525480). d2_InitPlayerBar has no GOLD row under that name; GOLD has the same body as d2_InitPlayerBar (0x00525260, RELOC, d2_InitPlayerBar.c).
- d2_PlayerBarEntityFilterMode selects which workers of the building d2_UpdateBuildingWorkerSlots lists (GOLDTL 0x005299b7..0x00529a17, read natively). Mode 0 lists workers whose kind byte (entity +0x165) equals one of the two worker kinds of the building prototype (+0x22f, +0x230). Mode 1, passed by d2_ShowTrainingDialog and d2_RunWorkerTrainingDialog (GOLDTL 0x005c7a18), lists workers whose kind gm_MapEntityToCategorySlot maps to slot 10, 11 or 12 (kinds 19-20, 1-2, 15-16). Both modes skip workers whose byte +0x164 is set. d2_RunProduktionDialog passes mode 2 for buildings of prototype category 0x1e (GOLDTL 0x00594539); any mode other than 0 and 1 lists every worker of the building, with no kind or +0x164 test (0x005299e9). The other callers pass 0.
- The slots are filled by other code after the form exists; that code is not covered by this machine.
