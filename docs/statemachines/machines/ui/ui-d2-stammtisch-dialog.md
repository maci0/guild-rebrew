# Stammtisch dialog

Generated from [`data/ui/ui-d2-stammtisch-dialog.json`](../../data/ui/ui-d2-stammtisch-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal view of the Stammtisch (regulars' table) in the Wirtshaus (tavern). Every frame it resolves the four seat entity ids at objekt+7 and redraws the person cards only when the set of seated persons changed. It closes on a right click.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-stammtisch-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Stammtisch dialog](../../svg/ui/ui-d2-stammtisch-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Scan seats" as s1
    state "Dialog loop" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: [seats_changed || (drawn == -1 && seated ＞ 0)]
    s1 --> s2
    s2 --> s2: right-click
    s2 --> s3: frame [close_requested]
    s2 --> s1: frame
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen; the game runs normally. |  |
| Scan seats |  | choice | The game looks up who sits on the four seats right now. Compacts the resolved records into sel[0..n-1] and clears the rest. |  |
| Dialog loop |  | normal | The player sees the persons at the table as portrait cards. Form locations\Wirtshaus\Stammtisch, frame mask 0x677c7. |  |
| Closed |  | final | The table view is gone. d2_DestroyForm. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Scan seats | The table view opens with no cards drawn yet. | `close_requested = 0`<br>`drawn = -1`<br>`view = 0` | `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetForm` `d2_InitWindowBounds` `d2_SetOverlayAnimation` | `d2_RunStammtischDialog.c:158` |
| 1 | Scan seats | automatic | `seats_changed \|\| (drawn == -1 && seated > 0)` | Dialog loop | Someone sat down or left, so the cards are drawn again. An empty table shows a notice, a full table an extra line. Cards are laid out in two columns, row height 130, first row at y 100. | `drawn = seated`<br>`view = seated == 0 ? 1 : (seated == 4 ? 3 : 2)` | `d2_SetForm` `d2_ClearWindowChildren` `io_AppendText` `d2_BuildPersonStatusDesc` `d2_DrawPersonCard` | `d2_RunStammtischDialog.c:191` |
| 2 | Scan seats | automatic |  | Dialog loop | The same persons sit at the table as before; the picture is kept. |  |  | `d2_RunStammtischDialog.c:220` |
| 3 | Dialog loop | right-click |  | Dialog loop | The player closes the table view with the right mouse button. | `close_requested = 1` |  | `d2_RunStammtischDialog.c:221` |
| 4 | Dialog loop | frame | `close_requested` | Closed | The player has closed the view of the Stammtisch (regulars' table), so its window is removed. |  | `d2_DestroyForm` | `d2_RunStammtischDialog.c:224` |
| 5 | Dialog loop | frame |  | Scan seats | The view stays open and the seats are checked again next frame. |  |  | `d2_RunStammtischDialog.c:223` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunStammtischDialog(gebaeude, objekt) | The player looks at the Stammtisch (regulars' table) of a Wirtshaus (tavern). |
| `right-click` | Right mouse button released | The player releases the right mouse button, the game's general way to back out of a dialog. |
| `frame` | main_RunFrameLoop returns | Returns 0 once d2_DialogCloseRequested is set. Otherwise the loop body runs again. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `seated` | input | int | 0 | 0..4 | Number of the four seat ids that gm_LookupEntityRecordById resolves this frame. |
| `seats_changed` | input | bool | 0 |  | At least one resolved record differs from the cached card entity of the same scan position. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `drawn` | internal | int | -1 | -1..4 | Seat count of the last redraw, -1 before the first one. |
| `view` | output | int | 0 | 0 = not drawn, 1 = text 0x188e, table empty, 2 = person cards, 3 = person cards and text 0x1892, table full | Content of the card window. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunStammtischDialog` | C source | RELOC | GOLDTL `0x005a1e40` | [`d2_RunStammtischDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunStammtischDialog.c) |

## Notes

- The change test compares each resolved record with the card at the current write position, and the cards start zeroed. With an empty table on the first frame nothing differs, so nothing is drawn, not even text 0x188e. Text 0x188e appears only after the table had guests and lost them.
- GOLD variant (GOLD.d2_RunStammtischDialog.c, 0x00598c60): the available width is read as a short at d2_CurrentWindow+8 instead of an int at +0xc, and the helpers have other names (d2_CenterTopLevelWindows, d2_UpdateWindowSpriteBounds, fcn_005be500, d2_FreeWindowSlot). The control flow is the same.
