# Office, title and council screens

Generated from [`data/ui/map-ui-office.json`](../../data/ui/map-ui-office.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md)

Office, title and council screens: the 4 machines of this part of the game and what activates them. The player uses an office or takes part in a session, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-ui-office)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 5 | 8 |  |

![Office, title and council screens](../../svg/ui/map-ui-office.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "View shown" as s0
    state "Amtsbewerbung dialog" as s1
    state "Council session cutscene sequence" as s2
    state "High office privilege entry" as s3
    state "Title award popup" as s4
    [*] --> s0
    s0 --> s1: to-ui-d2-amtsbewerbung-dialog
    s1 --> s0: done
    s0 --> s2: to-ui-cut-office-sessions
    s2 --> s0: done
    s0 --> s3: to-ui-d2-high-office-privilege-dialog
    s3 --> s0: done
    s0 --> s4: to-ui-d2-title-award-popup
    s4 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| View shown |  | initial | The current view is on screen and the player does nothing. |  |
| Amtsbewerbung dialog |  | normal | Shows the applicants for one office as up to four person cards and polls them every frame. The form is created on the first frame with an office record and redrawn when the number of applicants changes. | [Amtsbewerbung (office application) dialog](ui-d2-amtsbewerbung-dialog.md) |
| Council session cutscene sequence |  | normal | Plays the yearly council sessions (Sitzungen) for the six office groups in the fixed order 6, 5, 4, 3, 2, 1 with the scenes Wohnsitz, Kirche, Rat, Diebe, Wache and Zunft. A group without human office holders is resolved silently. | [Council session cutscene sequence](ui-cut-office-sessions.md) |
| High office privilege entry |  | normal | Entry for the special privilege of the four guild master titles (grade 0x1e to 0x21). After an eligibility check it routes to the dialog that belongs to the player's title. | [High office privilege entry](ui-d2-high-office-privilege-dialog.md) |
| Title award popup |  | normal | Announces that a person received a title of the realm (Reichsamt). The action record is polled every frame. When its time has come a popup with fanfare and spoken address is created, and the record is freed once the player confirms it. | [Title award popup](ui-d2-title-award-popup.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | View shown | to-ui-d2-amtsbewerbung-dialog |  | Amtsbewerbung dialog | The player uses an office or takes part in a session. |  |  |  |
| 1 | Amtsbewerbung dialog | done |  | View shown | Amtsbewerbung dialog has finished its step and control returns to the caller. |  |  |  |
| 2 | View shown | to-ui-cut-office-sessions |  | Council session cutscene sequence | The player uses an office or takes part in a session. |  |  |  |
| 3 | Council session cutscene sequence | done |  | View shown | Council session cutscene sequence has finished its step and control returns to the caller. |  |  |  |
| 4 | View shown | to-ui-d2-high-office-privilege-dialog |  | High office privilege entry | The player uses an office or takes part in a session. |  |  |  |
| 5 | High office privilege entry | done |  | View shown | High office privilege entry has finished its step and control returns to the caller. |  |  |  |
| 6 | View shown | to-ui-d2-title-award-popup |  | Title award popup | The player uses an office or takes part in a session. |  |  |  |
| 7 | Title award popup | done |  | View shown | Title award popup has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-ui-d2-amtsbewerbung-dialog` | Amtsbewerbung dialog | The player uses an office or takes part in a session: Amtsbewerbung (office application) dialog. |
| `to-ui-cut-office-sessions` | Council session cutscene sequence | The player uses an office or takes part in a session: Council session cutscene sequence. |
| `to-ui-d2-high-office-privilege-dialog` | High office privilege entry | The player uses an office or takes part in a session: High office privilege entry. |
| `to-ui-d2-title-award-popup` | Title award popup | The player uses an office or takes part in a session: Title award popup. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunAmtsbewerbungDialog` | C source | RELOC | GOLDTL `0x005a96a0` | [`d2_RunAmtsbewerbungDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunAmtsbewerbungDialog.c) |
| `cut_RunOfficeSessions` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004da690` | [`cut_RunOfficeSessions.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunOfficeSessions.c) |
| `d2_RunHighOfficePrivilegeDialog` | C source | RELOC | GOLDTL `0x005aac20` | [`d2_RunHighOfficePrivilegeDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunHighOfficePrivilegeDialog.c) |
| `d2_ShowTitleAward` | C source | RELOC | GOLDTL `0x0055b020` | [`d2_ShowTitleAward.c`](../../../../src/Develop/Units/d2.v1/d2_ShowTitleAward.c) |

## Sub-machines

- [Amtsbewerbung (office application) dialog](ui-d2-amtsbewerbung-dialog.md): Shows the applicants for one office as up to four person cards and polls them every frame. The form is created on the first frame with an office record and redrawn when the number of applicants changes. Three buttons: apply, show the office list, show office info.
- [Council session cutscene sequence](ui-cut-office-sessions.md): Plays the yearly council sessions (Sitzungen) for the six office groups in the fixed order 6, 5, 4, 3, 2, 1 with the scenes Wohnsitz, Kirche, Rat, Diebe, Wache and Zunft. A group without human office holders is resolved silently. Otherwise the scene is flown in, every open dismissal motion (slot kind 2) is presented and voted on, then every vacant office (slot kind 3) is filled by acclamation, by lot or by vote. Results are sent as office commands by the machine that hosts the event.
- [High office privilege entry](ui-d2-high-office-privilege-dialog.md): Entry for the special privilege of the four guild master titles (grade 0x1e to 0x21). After an eligibility check it routes to the dialog that belongs to the player's title.
- [Title award popup](ui-d2-title-award-popup.md): Announces that a person received a title of the realm (Reichsamt). The action record is polled every frame. When its time has come a popup with fanfare and spoken address is created, and the record is freed once the player confirms it.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
