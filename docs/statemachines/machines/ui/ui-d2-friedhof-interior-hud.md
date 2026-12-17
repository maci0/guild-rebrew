# Friedhof interior menu

Generated from [`data/ui/ui-d2-friedhof-interior-hud.json`](../../data/ui/ui-d2-friedhof-interior-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Menu loop of a Friedhof room with two owner contacts: improve the helpers and the fog of horror.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-friedhof-interior-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 5 | 6 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Friedhof interior menu](../../svg/ui/ui-d2-friedhof-interior-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "d2_RunFriedhofUpgradeWorkerDialog" as s2
    state "d2_OpenFriedhofFogDialog" as s3
    state "Loop ended" as s4
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-gehilfen-verbessern [ui_flags & 0x200]
    s1 --> s3: click-nebel [ui_flags & 0x200]
    s2 --> s1: sub-closed
    s3 --> s1: sub-closed
    s1 --> s4: leave
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Menu loop |  | normal | Each frame registers the contact texts, then tests sv_ClickedObjekt. |  |
| d2_RunFriedhofUpgradeWorkerDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_OpenFriedhofFogDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| Loop ended |  | final | The player has left the room of the Friedhof (graveyard) where helpers are improved and the fog of horror is called. main_RunFrameLoop returned 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | open |  | Menu loop | The game calls the function, which starts this dialog. |  | `d2_ClearStatusTextSlots` | `d2_RunFriedhofInteriorHud.c:22` |
| 1 | Menu loop | click-gehilfen-verbessern | `ui_flags & 0x200` | d2_RunFriedhofUpgradeWorkerDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunFriedhofUpgradeWorkerDialog` | `d2_RunFriedhofInteriorHud.c:29` |
| 2 | Menu loop | click-nebel | `ui_flags & 0x200` | d2_OpenFriedhofFogDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_OpenFriedhofFogDialog` | `d2_RunFriedhofInteriorHud.c:32` |
| 3 | d2_RunFriedhofUpgradeWorkerDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFriedhofInteriorHud.c:22` |
| 4 | d2_OpenFriedhofFogDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFriedhofInteriorHud.c:22` |
| 5 | Menu loop | leave |  | Loop ended | The frame loop ends, for example because the player left the room. |  |  | `d2_RunFriedhofInteriorHud.c:22` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunFriedhofInteriorHud() | The menu function is called. |
| `click-gehilfen-verbessern` | Click contact_GEHILFEN_VERBESSERN | The player clicks the room object registered under this contact name. |
| `click-nebel` | Click contact_NEBEL_DES_GRAUENS | The player clicks the room object registered under this contact name. |
| `sub-closed` | Nested dialog returns | The dialog opened from the menu has returned. |
| `leave` | main_RunFrameLoop returns 0 | The frame loop ends, for example when the player leaves the building or a close is requested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ui_flags` | input | int | 512 |  | d2_SelectedEntityUiFlags. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunFriedhofInteriorHud` | C source | RELOC | GOLDTL `0x00590330` | [`d2_RunFriedhofInteriorHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunFriedhofInteriorHud.c) |

## Sub-machines

- [Friedhof improve helper dialog](ui-d2-friedhof-upgrade-worker-dialog.md): Lets the graveyard owner raise one of three skills of a selected helper. Only possible in season 2 and while no such action runs for the building. Buttons for skills the helper has already maxed are disabled.

## Notes

- Loop flags 0x67fff.
