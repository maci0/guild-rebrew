# Seance menu loop

Generated from [`data/ui/ui-d2-seance-menu.json`](../../data/ui/ui-d2-seance-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Seance action flow](ui-d2-seance-action.md)

Modal loop over the rent a grave form during a seance. A button press on one of the 8 grave entries stores its index and opens d2_OpenSeanceDialog. A nonzero result closes the loop with return value 1. A right click closes it with 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-seance-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 4 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Seance menu loop](../../svg/ui/ui-d2-seance-menu.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Entry list loop" as s1
    state "Ritual selection" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: right-click
    s1 --> s2: press-entry
    s2 --> s1: ritual-chosen
    s2 --> s1: ritual-cancelled
    s1 --> s3: frame [close_requested]
    s1 --> s1: frame
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of this dialog is on screen. |  |
| Entry list loop |  | normal | The player sees up to 8 graves and can press the button of one of them. Frame mask 0x677c7. A right click takes priority over a button press in the same frame. |  |
| Ritual selection |  | normal | For the chosen grave the player selects which ritual to hold. The form is hidden while d2_OpenSeanceDialog runs and shown again after it. |  |
| Closed |  | final | The menu is over. The return value tells the caller whether a ritual was chosen. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Entry list loop | The grave list becomes interactive. | `ret = 0`<br>`selected = -1`<br>`close_requested = 0` |  | `d2_RunSeanceMenu.c:18` |
| 1 | Entry list loop | right-click |  | Entry list loop | The player backs out of the seance with the right mouse button. | `close_requested = 1` |  | `d2_RunSeanceMenu.c:21` |
| 2 | Entry list loop | press-entry |  | Ritual selection | The player picks a grave. The list is hidden and the ritual selection opens for that grave. | `selected = entry` | `d2_SetFormVisibility` `d2_OpenSeanceDialog` | `d2_RunSeanceMenu.c:26` |
| 3 | Ritual selection | ritual-chosen |  | Entry list loop | A ritual was chosen and can be afforded, so the menu will close and report success. | `ret = 1`<br>`close_requested = 1` | `d2_SetFormVisibility` | `d2_RunSeanceMenu.c:34` |
| 4 | Ritual selection | ritual-cancelled |  | Entry list loop | The player cancelled the ritual selection and sees the grave list again. |  | `d2_SetFormVisibility` | `d2_RunSeanceMenu.c:30` |
| 5 | Entry list loop | frame | `close_requested` | Closed | The close request takes effect and the return value goes back to the caller. This function does not destroy the form; d2_RunSeanceAction does that after it returns. |  |  | `d2_RunSeanceMenu.c:40` |
| 6 | Entry list loop | frame |  | Entry list loop | Nothing was decided in this frame, so the dialog stays open. |  |  | `d2_RunSeanceMenu.c:39` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunSeanceMenu(entity, s, resultOut) | The seance flow shows the list of rented graves and waits for a choice. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the standard way to dismiss a dialog. |
| `press-entry` | Button of a grave entry pressed | d2_DialogButtonAction is not -1 and d2_CurrentElementId matches one of the 8 entries. |
| `ritual-chosen` | d2_OpenSeanceDialog returns nonzero | The player chose a ritual in the selection dialog and passed its action point check. |
| `ritual-cancelled` | d2_OpenSeanceDialog returns 0 | The player left the ritual selection without a valid choice. |
| `frame` | main_RunFrameLoop returns | One pass of the shared frame loop ends. It returns 0 once a close was requested, which ends the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `entry` | input | int | 0 | 0..7 | Index of the pressed entry, matched against the element ids at s+0x28+i*0xc. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `selected` | output | int | -1 |  | Value written to s+0x88. |
| `ret` | output | int | 0 |  | Return value: 1 when a ritual was chosen. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunSeanceMenu` | C source | RELOC | GOLDTL `0x0058edc0` | [`d2_RunSeanceMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunSeanceMenu.c) |

## Notes

- The C file records only the GOLDDETL address. functions.tsv lists RELOC entries for GOLD, GOLDDETL and GOLDTL (0x0058edc0).
