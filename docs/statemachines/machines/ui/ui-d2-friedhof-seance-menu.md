# Friedhof seance menu

Generated from [`data/ui/ui-d2-friedhof-seance-menu.json`](../../data/ui/ui-d2-friedhof-seance-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Menu loop with the single contact SEANCE, which starts the seance action.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-friedhof-seance-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 4 | 4 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Friedhof seance menu](../../svg/ui/ui-d2-friedhof-seance-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "d2_RunSeanceAction" as s2
    state "Loop ended" as s3
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-seance
    s2 --> s1: sub-closed
    s1 --> s3: leave
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Menu loop |  | normal | Each frame registers the contact texts, then tests sv_ClickedObjekt. |  |
| d2_RunSeanceAction |  | normal | Nested call. The menu loop resumes when it returns. |  |
| Loop ended |  | final | The player has left the place where the seance is offered. main_RunFrameLoop returned 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | open |  | Menu loop | The game calls the function, which starts this dialog. The status text slots are not cleared first. |  |  | `d2_RunFriedhofSeanceMenu.c:17` |
| 1 | Menu loop | click-seance |  | d2_RunSeanceAction | The player clicks this contact in the room and its dialog opens. |  | `d2_RunSeanceAction` | `d2_RunFriedhofSeanceMenu.c:20` |
| 2 | d2_RunSeanceAction | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFriedhofSeanceMenu.c:17` |
| 3 | Menu loop | leave |  | Loop ended | The frame loop ends, for example because the player left the room. |  |  | `d2_RunFriedhofSeanceMenu.c:17` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunFriedhofSeanceMenu() | The menu function is called. |
| `click-seance` | Click contact_SEANCE | The player clicks the room object registered under this contact name. |
| `sub-closed` | Nested dialog returns | The dialog opened from the menu has returned. |
| `leave` | main_RunFrameLoop returns 0 | The frame loop ends, for example when the player leaves the building or a close is requested. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunFriedhofSeanceMenu` | C source | RELOC | GOLDTL `0x0058ff00` | [`d2_RunFriedhofSeanceMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunFriedhofSeanceMenu.c) |

## Notes

- Unlike the other menus this one does not call d2_ClearStatusTextSlots first. GoldTL and GoldDETL only. Loop flags 0x67fff.
