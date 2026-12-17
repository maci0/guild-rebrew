# Friedhof action menu

Generated from [`data/ui/ui-d2-friedhof-actions.json`](../../data/ui/ui-d2-friedhof-actions.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Menu loop of the Friedhof (graveyard). The owner gets eight contacts for the dark arts and the business side; visitors with mask 0x80 can rent a grave. In debug control mode seven keys open the dialogs directly.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-friedhof-actions)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 13 | 28 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Friedhof action menu](../../svg/ui/ui-d2-friedhof-actions.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "d2_RunAlternLassenDialog" as s2
    state "d2_ShowHauntingDialog" as s3
    state "d2_RunRohstoffsuchenDialog" as s4
    state "d2_StartGrabpflege" as s5
    state "d2_OpenFriedhofGehilfenDialog" as s6
    state "d2_RunDeathPactDialog" as s7
    state "d2_RunLiegeplanDialog" as s8
    state "d2_OpenTransportPanel" as s9
    state "d2_RunGraveyardDialog" as s10
    state "d2_OpenFriedhofFogDialog" as s11
    state "Loop ended" as s12
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-altern [ui_flags & 0x200]
    s1 --> s3: click-heimsuchung [ui_flags & 0x200]
    s1 --> s4: click-zutaten [ui_flags & 0x200]
    s1 --> s5: click-graeber [ui_flags & 0x200]
    s1 --> s6: click-gehilfen [ui_flags & 0x200]
    s1 --> s7: click-versicherung [ui_flags & 0x200]
    s1 --> s8: click-liegeplan [ui_flags & 0x200]
    s1 --> s9: click-transport [ui_flags & 0x200]
    s1 --> s10: click-grab-mieten [ui_flags & 0x80]
    s1 --> s2: key-a [cheat]
    s1 --> s7: key-v [cheat]
    s1 --> s11: key-g [cheat]
    s1 --> s3: key-h [cheat]
    s1 --> s5: key-p [cheat]
    s1 --> s10: key-u [cheat]
    s1 --> s6: key-w [cheat]
    s2 --> s1: sub-closed
    s3 --> s1: sub-closed
    s4 --> s1: sub-closed
    s5 --> s1: sub-closed
    s6 --> s1: sub-closed
    s7 --> s1: sub-closed
    s8 --> s1: sub-closed
    s9 --> s1: sub-closed
    s10 --> s1: sub-closed
    s11 --> s1: sub-closed
    s1 --> s12: leave
    s12 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Menu loop |  | normal | Each frame registers the contact texts, then tests sv_ClickedObjekt. |  |
| d2_RunAlternLassenDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_ShowHauntingDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_RunRohstoffsuchenDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_StartGrabpflege |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_OpenFriedhofGehilfenDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_RunDeathPactDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_RunLiegeplanDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_OpenTransportPanel |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_RunGraveyardDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_OpenFriedhofFogDialog |  | normal | The fog of horror dialog is open; from this menu only the debug key reaches it. |  |
| Loop ended |  | final | The player has left the Friedhof (graveyard) and its menu. main_RunFrameLoop returned 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | open |  | Menu loop | The game calls the function, which starts this dialog. |  | `d2_ClearStatusTextSlots` | `d2_RunFriedhofActions.c:48` |
| 1 | Menu loop | click-altern | `ui_flags & 0x200` | d2_RunAlternLassenDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunAlternLassenDialog` | `d2_RunFriedhofActions.c:65` |
| 2 | Menu loop | click-heimsuchung | `ui_flags & 0x200` | d2_ShowHauntingDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_ShowHauntingDialog` | `d2_RunFriedhofActions.c:68` |
| 3 | Menu loop | click-zutaten | `ui_flags & 0x200` | d2_RunRohstoffsuchenDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunRohstoffsuchenDialog` | `d2_RunFriedhofActions.c:71` |
| 4 | Menu loop | click-graeber | `ui_flags & 0x200` | d2_StartGrabpflege | The player clicks this contact in the room and its dialog opens. |  | `d2_StartGrabpflege` | `d2_RunFriedhofActions.c:74` |
| 5 | Menu loop | click-gehilfen | `ui_flags & 0x200` | d2_OpenFriedhofGehilfenDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_OpenFriedhofGehilfenDialog` | `d2_RunFriedhofActions.c:77` |
| 6 | Menu loop | click-versicherung | `ui_flags & 0x200` | d2_RunDeathPactDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunDeathPactDialog` | `d2_RunFriedhofActions.c:80` |
| 7 | Menu loop | click-liegeplan | `ui_flags & 0x200` | d2_RunLiegeplanDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunLiegeplanDialog` | `d2_RunFriedhofActions.c:83` |
| 8 | Menu loop | click-transport | `ui_flags & 0x200` | d2_OpenTransportPanel | The player clicks this contact in the room and its dialog opens. |  | `d2_OpenTransportPanel` | `d2_RunFriedhofActions.c:86` |
| 9 | Menu loop | click-grab-mieten | `ui_flags & 0x80` | d2_RunGraveyardDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunGraveyardDialog` | `d2_RunFriedhofActions.c:90` |
| 10 | Menu loop | key-a | `cheat` | d2_RunAlternLassenDialog | In debug control mode this key opens the dialog without a click. |  | `d2_RunAlternLassenDialog` | `d2_RunFriedhofActions.c:95` |
| 11 | Menu loop | key-v | `cheat` | d2_RunDeathPactDialog | In debug control mode this key opens the dialog without a click. |  | `d2_RunDeathPactDialog` | `d2_RunFriedhofActions.c:98` |
| 12 | Menu loop | key-g | `cheat` | d2_OpenFriedhofFogDialog | In debug control mode this key opens the dialog without a click. |  | `d2_OpenFriedhofFogDialog` | `d2_RunFriedhofActions.c:101` |
| 13 | Menu loop | key-h | `cheat` | d2_ShowHauntingDialog | In debug control mode this key opens the dialog without a click. |  | `d2_ShowHauntingDialog` | `d2_RunFriedhofActions.c:104` |
| 14 | Menu loop | key-p | `cheat` | d2_StartGrabpflege | In debug control mode this key opens the dialog without a click. |  | `d2_StartGrabpflege` | `d2_RunFriedhofActions.c:107` |
| 15 | Menu loop | key-u | `cheat` | d2_RunGraveyardDialog | In debug control mode this key opens the dialog without a click. |  | `d2_RunGraveyardDialog` | `d2_RunFriedhofActions.c:110` |
| 16 | Menu loop | key-w | `cheat` | d2_OpenFriedhofGehilfenDialog | In debug control mode this key opens the dialog without a click. |  | `d2_OpenFriedhofGehilfenDialog` | `d2_RunFriedhofActions.c:113` |
| 17 | d2_RunAlternLassenDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFriedhofActions.c:48` |
| 18 | d2_ShowHauntingDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFriedhofActions.c:48` |
| 19 | d2_RunRohstoffsuchenDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFriedhofActions.c:48` |
| 20 | d2_StartGrabpflege | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFriedhofActions.c:48` |
| 21 | d2_OpenFriedhofGehilfenDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFriedhofActions.c:48` |
| 22 | d2_RunDeathPactDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFriedhofActions.c:48` |
| 23 | d2_RunLiegeplanDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFriedhofActions.c:48` |
| 24 | d2_OpenTransportPanel | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFriedhofActions.c:48` |
| 25 | d2_RunGraveyardDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFriedhofActions.c:48` |
| 26 | d2_OpenFriedhofFogDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFriedhofActions.c:48` |
| 27 | Menu loop | leave |  | Loop ended | The frame loop ends, for example because the player left the room. |  |  | `d2_RunFriedhofActions.c:48` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunFriedhofActions() | The menu function is called. |
| `click-altern` | Click contact_ALTERN_LASSEN | The player clicks the room object registered under this contact name. |
| `click-heimsuchung` | Click contact_HEIMSUCHUNG | The player clicks the room object registered under this contact name. |
| `click-zutaten` | Click contact_ZUTATEN_SUCHEN | The player clicks the room object registered under this contact name. |
| `click-graeber` | Click contact_GRAEBER_PFLEGEN | The player clicks the room object registered under this contact name. |
| `click-gehilfen` | Click contact_GEHILFEN_ERSCHAFFEN | The player clicks the room object registered under this contact name. |
| `click-versicherung` | Click contact_VERSICHERUNG | The player clicks the room object registered under this contact name. |
| `click-liegeplan` | Click contact_LIEGEPLAN | The player clicks the room object registered under this contact name. |
| `click-transport` | Click contact_TRANSPORT | The player clicks the room object registered under this contact name. |
| `click-grab-mieten` | Click contact_GRAB_MIETEN | The player clicks the room object registered under this contact name. |
| `key-a` | Key scancode 0x1e | Debug shortcut, read only in a frame without a clicked object. |
| `key-v` | Key scancode 0x2f | Debug shortcut, read only in a frame without a clicked object. |
| `key-g` | Key scancode 0x22 | Debug shortcut, read only in a frame without a clicked object. |
| `key-h` | Key scancode 0x23 | Debug shortcut, read only in a frame without a clicked object. |
| `key-p` | Key scancode 0x19 | Debug shortcut, read only in a frame without a clicked object. |
| `key-u` | Key scancode 0x16 | Debug shortcut, read only in a frame without a clicked object. |
| `key-w` | Key scancode 0x11 | Debug shortcut, read only in a frame without a clicked object. |
| `sub-closed` | Nested dialog returns | The dialog opened from the menu has returned. |
| `leave` | main_RunFrameLoop returns 0 | The frame loop ends, for example when the player leaves the building or a close is requested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ui_flags` | input | int | 640 |  | d2_SelectedEntityUiFlags. Mask 0x200 registers the owner contacts, mask 0x80 allows renting a grave. |
| `cheat` | input | bool | 0 |  | gm_AllEntitiesControllable: debug mode in which every entity can be controlled. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunFriedhofActions` | C source | RELOC | GOLDTL `0x0058f0a0` | [`d2_RunFriedhofActions.c`](../../../../src/Develop/Units/d2.v1/d2_RunFriedhofActions.c) |

## Sub-machines

- [Friedhof bystander chat cooldown](ui-friedhof-chat-cooldown.md): While the Friedhof action menu or the Friedhof Kapelle menu is open, every frame calls d3_TriggerFriedhofChatScript. At most once per 4500 game ticks it may start a short chat: unless gm_AllEntitiesControllable is set it gives up in 90 percent of the attempts, then it picks one or two characters of type 0x14 standing in the active scene and calls function 3 of a gfx script with the first character's scene object and a voice code for each speaker.

## Notes

- d3_TriggerFriedhofChatScript and d3_UpdateBuildingInteriorState run every frame. he_DispatchEntityInteractReturn runs on every click while mask 0x200 is set, whatever object was clicked, before the owner contacts are compared (line 63).
- The VERSICHERUNG (insurance) contact opens the death pact dialog.
- Loop flags 0x67fff.
