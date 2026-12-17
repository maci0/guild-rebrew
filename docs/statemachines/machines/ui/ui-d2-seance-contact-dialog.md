# Seance contact menu loop (GOLD)

Generated from [`data/ui/ui-d2-seance-contact-dialog.json`](../../data/ui/ui-d2-seance-contact-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu that offers contact_SEANCE and starts d2_RunSeanceAction on a click. It exists only in the GOLD edition.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-seance-contact-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![Seance contact menu loop (GOLD)](../../svg/ui/ui-d2-seance-contact-dialog.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: click-seance
    s1 --> s2: loop-end
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of this dialog is on screen. |  |
| Menu loop |  | normal | The seance hot spot is offered for clicking. Frame mask 0x67fff. The first main_RunFrameLoop call happens before the text is registered. | [Seance action flow](ui-d2-seance-action.md) |
| Closed |  | final | The menu is over. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | The player comes to the seance spot and can click it. | `started = 0` |  | `d2_RunSeanceContactDialog.c:12` |
| 1 | Menu loop | click-seance |  | Menu loop | The whole seance flow runs and the menu continues afterwards. | `started++` | `d2_RunSeanceAction` | `d2_RunSeanceContactDialog.c:19` |
| 2 | Menu loop | loop-end |  | Closed | The player leaves the spot. |  |  | `d2_RunSeanceContactDialog.c:21` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSeanceContactDialog(building) | In the GOLD edition the player stands at the seance spot of a graveyard. |
| `click-seance` | Click contact_SEANCE | The player clicks the seance hot spot. |
| `loop-end` | main_RunFrameLoop returns 0 | The shared frame loop returns 0, which ends the menu. What ends it is decided inside main_RunFrameLoop and is not visible in this function. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `started` | output | int | 0 |  | Number of times d2_RunSeanceAction was started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSeanceContactDialog` | C source | RELOC | GOLD `0x00587960` | [`d2_RunSeanceContactDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunSeanceContactDialog.c) |

## Notes

- functions.tsv has only a GOLD row (0x00587960, RELOC). The string at GOLD 0x62a83c reads contact_SEANCE in the GOLD listing. The text id comes from GOLD 0x144a764.
- In GOLDTL and GOLDDETL the seance is reached through d2_RunFriedhofSeanceMenu, which is not covered by this machine.
