# Friedhofskapelle menu

Generated from [`data/ui/ui-d2-friedhof-kapelle-menu.json`](../../data/ui/ui-d2-friedhof-kapelle-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Menu loop of the Friedhofskapelle (graveyard chapel) workshop: production, transport, master's certificate, helper book and store.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-friedhof-kapelle-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 8 | 12 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Friedhofskapelle menu](../../svg/ui/ui-d2-friedhof-kapelle-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "d2_RunProduktionDialog" as s2
    state "d2_OpenTransportPanel" as s3
    state "d2_OpenMeisterbriefDialog" as s4
    state "d2_RunPersonalbuchDialog" as s5
    state "d2_ShowLagerOptions" as s6
    state "Loop ended" as s7
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-produktion [ui_flags & 0x200]
    s1 --> s3: click-transport [ui_flags & 0x200]
    s1 --> s4: click-meisterbrief [ui_flags & 0x200]
    s1 --> s5: click-gehilfenbuch [ui_flags & 0x200]
    s1 --> s6: click-lager [ui_flags & 0x200]
    s2 --> s1: sub-closed
    s3 --> s1: sub-closed
    s4 --> s1: sub-closed
    s5 --> s1: sub-closed
    s6 --> s1: sub-closed
    s1 --> s7: leave
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Menu loop |  | normal | Each frame registers the contact texts, then tests sv_ClickedObjekt. |  |
| d2_RunProduktionDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_OpenTransportPanel |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_OpenMeisterbriefDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_RunPersonalbuchDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_ShowLagerOptions |  | normal | Nested call. The menu loop resumes when it returns. |  |
| Loop ended |  | final | The player has left the Friedhofskapelle (graveyard chapel). main_RunFrameLoop returned 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | open |  | Menu loop | The game calls the function, which starts this dialog. |  | `d2_ClearStatusTextSlots` | `d2_RunFriedhofKapelleMenu.c:46` |
| 1 | Menu loop | click-produktion | `ui_flags & 0x200` | d2_RunProduktionDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunProduktionDialog` | `d2_RunFriedhofKapelleMenu.c:58` |
| 2 | Menu loop | click-transport | `ui_flags & 0x200` | d2_OpenTransportPanel | The player clicks this contact in the room and its dialog opens. |  | `d2_OpenTransportPanel` | `d2_RunFriedhofKapelleMenu.c:61` |
| 3 | Menu loop | click-meisterbrief | `ui_flags & 0x200` | d2_OpenMeisterbriefDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_OpenMeisterbriefDialog` | `d2_RunFriedhofKapelleMenu.c:64` |
| 4 | Menu loop | click-gehilfenbuch | `ui_flags & 0x200` | d2_RunPersonalbuchDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunPersonalbuchDialog` | `d2_RunFriedhofKapelleMenu.c:67` |
| 5 | Menu loop | click-lager | `ui_flags & 0x200` | d2_ShowLagerOptions | The player clicks this contact in the room and its dialog opens. |  | `d2_ShowLagerOptions` | `d2_RunFriedhofKapelleMenu.c:70` |
| 6 | d2_RunProduktionDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFriedhofKapelleMenu.c:46` |
| 7 | d2_OpenTransportPanel | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFriedhofKapelleMenu.c:46` |
| 8 | d2_OpenMeisterbriefDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFriedhofKapelleMenu.c:46` |
| 9 | d2_RunPersonalbuchDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFriedhofKapelleMenu.c:46` |
| 10 | d2_ShowLagerOptions | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFriedhofKapelleMenu.c:46` |
| 11 | Menu loop | leave |  | Loop ended | The frame loop ends, for example because the player left the room. |  |  | `d2_RunFriedhofKapelleMenu.c:46` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunFriedhofKapelleMenu() | The menu function is called. |
| `click-produktion` | Click contact_PRODUKTION_FRIEDHOFSKAPELLE | The player clicks the room object registered under this contact name. |
| `click-transport` | Click contact_TRANSPORT | The player clicks the room object registered under this contact name. |
| `click-meisterbrief` | Click ob_MEISTERBRIEF | The player clicks the room object registered under this contact name. |
| `click-gehilfenbuch` | Click ob_GEHILFENBUCH | The player clicks the room object registered under this contact name. |
| `click-lager` | Click contact_LAGER | The player clicks the room object registered under this contact name. |
| `sub-closed` | Nested dialog returns | The dialog opened from the menu has returned. |
| `leave` | main_RunFrameLoop returns 0 | The frame loop ends, for example when the player leaves the building or a close is requested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ui_flags` | input | int | 512 |  | d2_SelectedEntityUiFlags. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunFriedhofKapelleMenu` | C source | RELOC | GOLDTL `0x0058fdc0` | [`d2_RunFriedhofKapelleMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunFriedhofKapelleMenu.c) |

## Notes

- d3_TriggerFriedhofChatScript runs every frame and he_DispatchEntityInteractReturn every frame in which the contacts are registered.
- Loop flags 0x67fff.
