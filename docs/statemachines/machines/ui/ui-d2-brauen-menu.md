# Brauerei contact menu

Generated from [`data/ui/ui-d2-brauen-menu.json`](../../data/ui/ui-d2-brauen-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Menu loop inside the Brauerei (brewery). Registers the contact texts allowed by d2_SelectedEntityUiFlags each frame and opens the dialog of the clicked contact.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-brauen-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 8 | 12 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Brauerei contact menu](../../svg/ui/ui-d2-brauen-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "d2_ShowPersonalbuch" as s2
    state "d2_ShowLagerOptions" as s3
    state "d2_OpenMeisterbriefDialog" as s4
    state "d2_RunProduktionDialog" as s5
    state "d2_OpenTransportPanel" as s6
    state "Loop ended" as s7
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-personalbuch [ui_flags & 0x400]
    s1 --> s3: click-lager [ui_flags & 0x400]
    s1 --> s4: click-meisterbrief [ui_flags & 0x400]
    s1 --> s5: click-produktion [ui_flags & 0x200]
    s1 --> s6: click-transport [ui_flags & 0x400]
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
| d2_ShowPersonalbuch |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_ShowLagerOptions |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_OpenMeisterbriefDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_RunProduktionDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_OpenTransportPanel |  | normal | Nested call. The menu loop resumes when it returns. |  |
| Loop ended |  | final | The player is out of the Brauerei (brewery) and its contacts can no longer be clicked. main_RunFrameLoop returned 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | open |  | Menu loop | The game calls the function, which starts this dialog. |  | `d2_ClearStatusTextSlots` | `d2_RunBrauenMenu.c:34` |
| 1 | Menu loop | click-personalbuch | `ui_flags & 0x400` | d2_ShowPersonalbuch | The player clicks this contact in the room and its dialog opens. |  | `d2_ShowPersonalbuch` | `d2_RunBrauenMenu.c:48` |
| 2 | Menu loop | click-lager | `ui_flags & 0x400` | d2_ShowLagerOptions | The player clicks this contact in the room and its dialog opens. |  | `d2_ShowLagerOptions` | `d2_RunBrauenMenu.c:51` |
| 3 | Menu loop | click-meisterbrief | `ui_flags & 0x400` | d2_OpenMeisterbriefDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_OpenMeisterbriefDialog` | `d2_RunBrauenMenu.c:54` |
| 4 | Menu loop | click-produktion | `ui_flags & 0x200` | d2_RunProduktionDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunProduktionDialog` | `d2_RunBrauenMenu.c:57` |
| 5 | Menu loop | click-transport | `ui_flags & 0x400` | d2_OpenTransportPanel | The player clicks this contact in the room and its dialog opens. |  | `d2_OpenTransportPanel` | `d2_RunBrauenMenu.c:60` |
| 6 | d2_ShowPersonalbuch | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunBrauenMenu.c:35` |
| 7 | d2_ShowLagerOptions | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunBrauenMenu.c:35` |
| 8 | d2_OpenMeisterbriefDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunBrauenMenu.c:35` |
| 9 | d2_RunProduktionDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunBrauenMenu.c:35` |
| 10 | d2_OpenTransportPanel | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunBrauenMenu.c:35` |
| 11 | Menu loop | leave |  | Loop ended | The frame loop ends, for example because the player left the room. |  |  | `d2_RunBrauenMenu.c:35` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunBrauenMenu() | The menu function is called. |
| `click-personalbuch` | Click ob_PERSONALBUCH | The player clicks the room object registered under this contact name. |
| `click-lager` | Click contact_LAGER | The player clicks the room object registered under this contact name. |
| `click-meisterbrief` | Click ob_MEISTERBRIEF | The player clicks the room object registered under this contact name. |
| `click-produktion` | Click contact_PRODUKTION_BRAUEN | The player clicks the room object registered under this contact name. |
| `click-transport` | Click contact_TRANSPORT | The player clicks the room object registered under this contact name. |
| `sub-closed` | Nested dialog returns | The dialog opened from the menu has returned. |
| `leave` | main_RunFrameLoop returns 0 | The frame loop ends, for example when the player leaves the building or a close is requested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ui_flags` | input | int | 1536 |  | d2_SelectedEntityUiFlags. Mask 0x200 registers the production contact, mask 0x400 the four owner contacts. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunBrauenMenu` | C source | RELOC | GOLDTL `0x005a2f70` | [`d2_RunBrauenMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunBrauenMenu.c) |

## Notes

- d2_OpenContactEinkaufPanel runs every frame before the click test (line 44).
- A contact that was never registered keeps handle 0, so a click cannot match it. The handles are locals kept across frames, so a contact registered once stays clickable for the rest of the loop even if its mask later clears; the guards model only the current flags.
