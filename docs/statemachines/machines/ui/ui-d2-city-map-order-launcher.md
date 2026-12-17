# City map order launchers (Razzia, Ueberfall, Friedhof Gehilfen)

Generated from [`data/ui/ui-d2-city-map-order-launcher.json`](../../data/ui/ui-d2-city-map-order-launcher.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Three building orders start the same way: if the owner is not blocked, the HUD switches to the player bar so workers can be selected, a picker runs with the order's own dialog as callback, and afterwards the HUD and selection are restored.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-city-map-order-launcher)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![City map order launchers (Razzia, Ueberfall, Friedhof Gehilfen)](../../svg/ui/ui-d2-city-map-order-launcher.svg)

```mermaid
stateDiagram-v2
    state "Not started" as s0
    state "May the owner give orders?" as s1
    state "Picker running" as s2
    state "Back in the room" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s3: [owner_blocked || !has_building]
    s1 --> s2
    s2 --> s3: picker-closed
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not started |  | initial | The player is in the building's room menu. |  |
| May the owner give orders? |  | choice | Orders are refused while the owner is blocked, for example while imprisoned (the exact conditions are in d2_CheckOwnerBlocked). |  |
| Picker running |  | normal | The player sees the city map (Razzia, Ueberfall) or the graveyard picker and chooses a target. The order's own dialog runs as callback for the picked target. |  |
| Back in the room |  | final | The normal HUD is back and no worker is selected. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not started | enter |  | May the owner give orders? | The player chose the order. The game first checks that the owner may act. |  | `d2_CheckOwnerBlocked` | `d2_OpenRazziaDialog.c:29` |
| 1 | May the owner give orders? | automatic | `owner_blocked \|\| !has_building` | Back in the room | The owner is blocked or, for the Razzia only, no building was given. Nothing opens. The Ueberfall and graveyard helper launchers do not test the building, and the graveyard helper launcher still calls d3_EndCameraAndUiMode on this exit. |  | `d3_EndCameraAndUiMode` | `d2_OpenRazziaDialog.c:42` |
| 2 | May the owner give orders? | automatic |  | Picker running | The player bar replaces the info panel and the picker opens. For the Razzia the map query asks for buildings (size 0x400, kind 7, mask 0x90010, title id 0x727). |  | `d2_InitPlayerBar` `d2_RunCityScrollMapDialog` | `d2_OpenRazziaDialog.c:37` |
| 3 | Picker running | picker-closed |  | Back in the room | The picker ended. The player bar is removed, the normal HUD returns and the worker selection is cleared. |  | `d2_RestoreHudAfterDialog` `sv_ClearObjectSelection` | `d2_OpenRazziaDialog.c:38` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenRazziaDialog(building) | The player chooses Razzia (raid by the town guard), Ueberfall (ambush) or the graveyard helper order in a building. |
| `picker-closed` | The picker dialog returns | The player picked a target and finished the order dialog, or left the picker. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owner_blocked` | input | bool | 0 |  | d2_CheckOwnerBlocked(building) returned nonzero. The owner cannot give orders here right now: the building's master runs the business and the player is told 'X is taking care of that!' (see character-script-flag). |
| `has_building` | input | bool | 1 |  | The building argument is not null (only tested by d2_OpenRazziaDialog). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenRazziaDialog` | C source | RELOC | GOLDTL `0x005af770` | [`d2_OpenRazziaDialog.c`](../../../../src/Develop/Units/d2.v1/d2_OpenRazziaDialog.c) |
| `d2_OpenUeberfallDialog` | C source | RELOC | GOLDTL `0x0059d020` | [`d2_OpenUeberfallDialog.c`](../../../../src/Develop/Units/d2.v1/d2_OpenUeberfallDialog.c) |
| `d2_OpenFriedhofGehilfenDialog` | C source | RELOC | GOLDTL `0x0058fba0` | [`d2_OpenFriedhofGehilfenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_OpenFriedhofGehilfenDialog.c) |

## Notes

- d2_OpenRazziaDialog (lines 29-41): map mode 1 with callback d2_RunStadtwacheDispatchDialog.
- d2_OpenUeberfallDialog (d2_OpenUeberfallDialog.c:16-21): map mode 4 without a query, callback d2_ConfirmUeberfall.
- d2_OpenFriedhofGehilfenDialog (d2_OpenFriedhofGehilfenDialog.c:21-24): runs d2_RunGraveyardPickerDialog with callback d2_ShowFriedhofGehilfenDialog, does not open the player bar and ends with d3_EndCameraAndUiMode instead of restoring the HUD.
- Exits differ per launcher: only d2_OpenRazziaDialog tests the building pointer (d2_OpenRazziaDialog.c:34); d2_OpenUeberfallDialog.c:16 and d2_OpenFriedhofGehilfenDialog.c:21-24 test only the owner, and the graveyard helper launcher calls d3_EndCameraAndUiMode on every exit, blocked or not. The check->closed transition lists that call for the graveyard variant.
