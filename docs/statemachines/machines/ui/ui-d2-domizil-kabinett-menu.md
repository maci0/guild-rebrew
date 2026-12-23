# Domizil cabinet menu

Generated from [`data/ui/ui-d2-domizil-kabinett-menu.json`](../../data/ui/ui-d2-domizil-kabinett-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Residence rooms](map-ui-residence.md)

Menu loop of the Kabinett (cabinet) room in the Domizil (residence): poison, remove spies, creeping paralysis and forge evidence. While the cabinet is busy every click opens the busy dialog instead.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-domizil-kabinett-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 8 | 13 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Domizil cabinet menu](../../svg/ui/ui-d2-domizil-kabinett-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "d2_RunSpyCabinetDialog" as s2
    state "d2_ShowCabinetSpyDialog" as s3
    state "d2_RunSchleichendeLaehmungDialog" as s4
    state "d2_RunBeweiseFaelschenDialog" as s5
    state "d2_RunDomizilKabinettDialog" as s6
    state "Loop ended" as s7
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-vergiften [!busy && (ui_flags & 0x400)]
    s1 --> s3: click-spione [!busy && (ui_flags & 0x400)]
    s1 --> s4: click-laehmung [!busy && (ui_flags & 0x400)]
    s1 --> s5: click-beweise [!busy && (ui_flags & 0x400)]
    s1 --> s6: click-any [busy]
    s1 --> s7: right-click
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
| d2_RunSpyCabinetDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_ShowCabinetSpyDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_RunSchleichendeLaehmungDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_RunBeweiseFaelschenDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_RunDomizilKabinettDialog |  | normal | The busy dialog is open. The menu resumes when it returns. | [Domizil cabinet busy dialog](ui-d2-domizil-kabinett-dialog.md) |
| Loop ended |  | final | The player has left the Kabinett (cabinet) of the Domizil (residence). main_RunFrameLoop returned 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | open |  | Menu loop | The game calls the function, which starts this dialog. |  | `d2_ClearStatusTextSlots` | `d2_RunDomizilKabinettMenu.c:32` |
| 1 | Menu loop | click-vergiften | `!busy && (ui_flags & 0x400)` | d2_RunSpyCabinetDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunSpyCabinetDialog` | `d2_RunDomizilKabinettMenu.c:47` |
| 2 | Menu loop | click-spione | `!busy && (ui_flags & 0x400)` | d2_ShowCabinetSpyDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_ShowCabinetSpyDialog` | `d2_RunDomizilKabinettMenu.c:50` |
| 3 | Menu loop | click-laehmung | `!busy && (ui_flags & 0x400)` | d2_RunSchleichendeLaehmungDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunSchleichendeLaehmungDialog` | `d2_RunDomizilKabinettMenu.c:53` |
| 4 | Menu loop | click-beweise | `!busy && (ui_flags & 0x400)` | d2_RunBeweiseFaelschenDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunBeweiseFaelschenDialog` | `d2_RunDomizilKabinettMenu.c:56` |
| 5 | Menu loop | click-any | `busy` | d2_RunDomizilKabinettDialog | The cabinet is busy, so the click leads to the busy dialog whatever was clicked. |  | `d2_RunDomizilKabinettDialog` | `d2_RunDomizilKabinettMenu.c:43` |
| 6 | Menu loop | right-click |  | Loop ended | The player right clicks to leave the cabinet. |  |  | `d2_RunDomizilKabinettMenu.c:39` |
| 7 | d2_RunSpyCabinetDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunDomizilKabinettMenu.c:32` |
| 8 | d2_ShowCabinetSpyDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunDomizilKabinettMenu.c:32` |
| 9 | d2_RunSchleichendeLaehmungDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunDomizilKabinettMenu.c:32` |
| 10 | d2_RunBeweiseFaelschenDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunDomizilKabinettMenu.c:32` |
| 11 | d2_RunDomizilKabinettDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunDomizilKabinettMenu.c:32` |
| 12 | Menu loop | leave |  | Loop ended | The frame loop ends, for example because the player left the room. |  |  | `d2_RunDomizilKabinettMenu.c:32` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunDomizilKabinettMenu() | The menu function is called. |
| `click-vergiften` | Click contact_VERGIFTEN | The player clicks the room object registered under this contact name. |
| `click-spione` | Click contact_SPIONE_AUSSCHALTEN | The player clicks the room object registered under this contact name. |
| `click-laehmung` | Click contact_SCHLEICHENDE_LAEHMUNG | The player clicks the room object registered under this contact name. |
| `click-beweise` | Click contact_BEWEISE_FAELSCHEN | The player clicks the room object registered under this contact name. |
| `click-any` | Click any room object | The player clicks any clickable object while the cabinet is busy. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `sub-closed` | Nested dialog returns | The dialog opened from the menu has returned. |
| `leave` | main_RunFrameLoop returns 0 | The frame loop ends, for example when the player leaves the building or a close is requested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `busy` | input | bool | 0 |  | Field +0x1c of the cabinet record is nonzero. |
| `ui_flags` | input | int | 1024 |  | d2_SelectedEntityUiFlags. Mask 0x400 registers the owner contacts. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunDomizilKabinettMenu` | C source | RELOC | GOLDTL `0x0058af00` | [`d2_RunDomizilKabinettMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunDomizilKabinettMenu.c) |

## Sub-machines

- [Domizil cabinet busy dialog](ui-d2-domizil-kabinett-dialog.md): Shown instead of the cabinet contacts while the cabinet record has a pending entry (field +0x1c). Confirming costs the amount stored in field +0x20 and clears both fields.

## Notes

- The callee names follow the current C names: the VERGIFTEN handle opens d2_RunSpyCabinetDialog and the SPIONE_AUSSCHALTEN handle d2_ShowCabinetSpyDialog.
- Loop flags 0x67fff.
