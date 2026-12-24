# Holzfaeller interior HUD

Generated from [`data/ui/ui-d2-holzfaeller-interior-hud.json`](../../data/ui/ui-d2-holzfaeller-interior-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Room HUD of the Holzfaeller (woodcutter) hut: store, wood production, Gelage (feast for the workers), transport and two training objects. The harvest handling runs every frame and the planting button of the info panel is served here.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-holzfaeller-interior-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 10 | 16 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Holzfaeller interior HUD](../../svg/ui/ui-d2-holzfaeller-interior-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "d2_OpenTransportPanel" as s2
    state "d2_ShowLagerOptions" as s3
    state "d2_RunMetalProduktionDialog" as s4
    state "d2_RunGelageDialog" as s5
    state "d2_RunWorkerTrainingDialog" as s6
    state "d2_RunWorkerTrainingDialog" as s7
    state "ob_HandleBepflanzung" as s8
    state "Loop ended" as s9
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-transport [(ui_flags & 0x200) != 0]
    s1 --> s3: click-lager [(ui_flags & 0x200) != 0]
    s1 --> s4: click-holz [(ui_flags & 0x200) != 0]
    s1 --> s5: click-gelage [(ui_flags & 0x200) != 0]
    s1 --> s6: click-zielscheibe [(ui_flags & 0x200) != 0]
    s1 --> s7: click-strohpuppe [(ui_flags & 0x200) != 0]
    s1 --> s8: click-planting
    s2 --> s1: sub-closed
    s3 --> s1: sub-closed
    s4 --> s1: sub-closed
    s5 --> s1: sub-closed
    s6 --> s1: sub-closed
    s7 --> s1: sub-closed
    s8 --> s1: sub-closed
    s1 --> s9: leave
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Menu loop |  | normal | Each frame registers the contact texts, then tests sv_ClickedObjekt. |  |
| d2_OpenTransportPanel |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_ShowLagerOptions |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_RunMetalProduktionDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_RunGelageDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_RunWorkerTrainingDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_RunWorkerTrainingDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| ob_HandleBepflanzung |  | normal | Bepflanzung (planting) handling for the hut's wood lot. |  |
| Loop ended |  | final | The player has left the hut of the Holzfaeller (woodcutter). main_RunFrameLoop returned 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | open |  | Menu loop | The game calls the function, which starts this dialog. |  | `d2_ClearStatusTextSlots` | `d2_RunHolzfaellerInteriorHud.c:40` |
| 1 | Menu loop | click-transport | `(ui_flags & 0x200) != 0` | d2_OpenTransportPanel | The player clicks this contact in the room and its dialog opens. |  | `d2_OpenTransportPanel` | `d2_RunHolzfaellerInteriorHud.c:53` |
| 2 | Menu loop | click-lager | `(ui_flags & 0x200) != 0` | d2_ShowLagerOptions | The player clicks this contact in the room and its dialog opens. |  | `d2_ShowLagerOptions` | `d2_RunHolzfaellerInteriorHud.c:56` |
| 3 | Menu loop | click-holz | `(ui_flags & 0x200) != 0` | d2_RunMetalProduktionDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunMetalProduktionDialog` | `d2_RunHolzfaellerInteriorHud.c:59` |
| 4 | Menu loop | click-gelage | `(ui_flags & 0x200) != 0` | d2_RunGelageDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunGelageDialog` | `d2_RunHolzfaellerInteriorHud.c:62` |
| 5 | Menu loop | click-zielscheibe | `(ui_flags & 0x200) != 0` | d2_RunWorkerTrainingDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunWorkerTrainingDialog` | `d2_RunHolzfaellerInteriorHud.c:66` |
| 6 | Menu loop | click-strohpuppe | `(ui_flags & 0x200) != 0` | d2_RunWorkerTrainingDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunWorkerTrainingDialog` | `d2_RunHolzfaellerInteriorHud.c:69` |
| 7 | Menu loop | click-planting |  | ob_HandleBepflanzung | The player presses the planting button. |  | `ob_HandleBepflanzung` | `d2_RunHolzfaellerInteriorHud.c:73` |
| 8 | d2_OpenTransportPanel | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunHolzfaellerInteriorHud.c:40` |
| 9 | d2_ShowLagerOptions | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunHolzfaellerInteriorHud.c:40` |
| 10 | d2_RunMetalProduktionDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunHolzfaellerInteriorHud.c:40` |
| 11 | d2_RunGelageDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunHolzfaellerInteriorHud.c:40` |
| 12 | d2_RunWorkerTrainingDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunHolzfaellerInteriorHud.c:40` |
| 13 | d2_RunWorkerTrainingDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunHolzfaellerInteriorHud.c:40` |
| 14 | ob_HandleBepflanzung | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunHolzfaellerInteriorHud.c:40` |
| 15 | Menu loop | leave |  | Loop ended | The frame loop ends, for example because the player left the room. |  |  | `d2_RunHolzfaellerInteriorHud.c:40` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunHolzfaellerInteriorHud() | The menu function is called. |
| `click-transport` | Click contact_TRANSPORT | The player clicks the room object registered under this contact name. |
| `click-lager` | Click contact_LAGER | The player clicks the room object registered under this contact name. |
| `click-holz` | Click contact_PRODUKTION_HOLZ | The player clicks the room object registered under this contact name. |
| `click-gelage` | Click contact_GELAGE | The player clicks the room object registered under this contact name. |
| `click-zielscheibe` | Click ob_ZIELSCHEIBE | The player clicks the room object registered under this contact name. |
| `click-strohpuppe` | Click ob_STROHPUPPE | The player clicks the room object registered under this contact name. |
| `click-planting` | Click the planting button of the info panel | The player clicks this control of the dialog. |
| `sub-closed` | Nested dialog returns | The dialog opened from the menu has returned. |
| `leave` | main_RunFrameLoop returns 0 | The frame loop ends, for example when the player leaves the building or a close is requested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ui_flags` | input | int | 512 |  | d2_SelectedEntityUiFlags; bit 0x200 lets the contacts register. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunHolzfaellerInteriorHud` | C source | RELOC | GOLDTL `0x0059c9a0` | [`d2_RunHolzfaellerInteriorHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunHolzfaellerInteriorHud.c) |

## Notes

- Zielscheibe (target) and Strohpuppe (straw dummy) open the same worker training dialog.
- Contact handles are kept from the last frame in which bit 0x200 was set, so the guard on the click transitions is slightly stricter than the code.
- d3_UpdateBuildingInteriorState and d2_HandleErnten (harvest) run every frame. Loop flags 0x67fff.
