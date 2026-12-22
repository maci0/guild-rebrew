# Domizil cannon menu

Generated from [`data/ui/ui-d2-domizil-kanone-menu.json`](../../data/ui/ui-d2-domizil-kanone-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Residence rooms](map-ui-residence.md)

Menu loop of the Kanone (cannon) room in the Domizil. One contact opens the cannon view; while the record is busy every click opens the cabinet busy dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-domizil-kanone-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 5 | 7 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Domizil cannon menu](../../svg/ui/ui-d2-domizil-kanone-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "d2_RunKanoneUI" as s2
    state "d2_RunDomizilKabinettDialog" as s3
    state "Loop ended" as s4
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-kanone [!busy && (ui_flags & 0x400)]
    s1 --> s3: click-any [busy]
    s1 --> s4: right-click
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
| d2_RunKanoneUI |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_RunDomizilKabinettDialog |  | normal | The busy dialog is open. The menu resumes when it returns. | [Domizil cabinet busy dialog](ui-d2-domizil-kabinett-dialog.md) |
| Loop ended |  | final | The player has left the Kanone (cannon) room of the Domizil (residence). main_RunFrameLoop returned 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | open |  | Menu loop | The game calls the function, which starts this dialog. |  | `d2_ClearStatusTextSlots` | `d2_RunDomizilKanoneMenu.c:24` |
| 1 | Menu loop | click-kanone | `!busy && (ui_flags & 0x400)` | d2_RunKanoneUI | The player clicks this contact in the room and its dialog opens. |  | `d2_RunKanoneUI` | `d2_RunDomizilKanoneMenu.c:39` |
| 2 | Menu loop | click-any | `busy` | d2_RunDomizilKabinettDialog | The record is busy, so the click leads to the busy dialog. |  | `d2_RunDomizilKabinettDialog` | `d2_RunDomizilKanoneMenu.c:35` |
| 3 | Menu loop | right-click |  | Loop ended | The player right clicks to leave the room. |  |  | `d2_RunDomizilKanoneMenu.c:31` |
| 4 | d2_RunKanoneUI | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunDomizilKanoneMenu.c:24` |
| 5 | d2_RunDomizilKabinettDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunDomizilKanoneMenu.c:24` |
| 6 | Menu loop | leave |  | Loop ended | The frame loop ends, for example because the player left the room. |  |  | `d2_RunDomizilKanoneMenu.c:24` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunDomizilKanoneMenu() | The menu function is called. |
| `click-kanone` | Click contact_KANONE | The player clicks the room object registered under this contact name. |
| `click-any` | Click any room object | The player clicks any clickable object while the record is busy. |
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
| `d2_RunDomizilKanoneMenu` | C source | RELOC | GOLDTL `0x0058ae60` | [`d2_RunDomizilKanoneMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunDomizilKanoneMenu.c) |

## Notes

- GoldTL and GoldDETL only. Loop flags 0x67fff.
