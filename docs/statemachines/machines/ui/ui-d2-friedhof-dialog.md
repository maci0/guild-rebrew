# Friedhof grave slot dialog

Generated from [`data/ui/ui-d2-friedhof-dialog.json`](../../data/ui/ui-d2-friedhof-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Confirms placing an entry into a chosen grave slot. The graveyard owner pays nothing; anyone else pays 16000. The move is sent to the server and may be rejected.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-friedhof-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 4 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Friedhof grave slot dialog](../../svg/ui/ui-d2-friedhof-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Question shown" as s1
    state "Returned 1" as s2
    state "Returned 0" as s3
    [*] --> s0
    s0 --> s1: open
    s1 --> s1: click-ok [!is_owner && !can_pay]
    s1 --> s2: click-ok [server_ok]
    s1 --> s1: click-ok
    s1 --> s3: click-cancel
    s1 --> s3: right-click
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Question shown |  | normal | Form Locations\Friedhof\Friedhof. The owner sees text 0x4115, others text 0x4114 with the slot name and the price. |  |
| Returned 1 |  | final | The grave slot now holds the entry. |  |
| Returned 0 |  | final | Nothing changed. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Question shown | A grave slot was picked and must be confirmed. | `ret = 0` | `d2_LoadForm` `d2_InitWindowBounds` | `d2_RunFriedhofDialog.c:42` |
| 1 | Question shown | click-ok | `!is_owner && !can_pay` | Question shown | The player cannot pay the 16000, so nothing happens. |  | `gm_CheckEntityStock` | `d2_RunFriedhofDialog.c:65` |
| 2 | Question shown | click-ok | `server_ok` | Returned 1 | The server accepted the move. | `ret = 1` | `gv_SendMoveSlotEntry` `cm_GetCommandStatus` `main_RunFrameLoop` | `d2_RunFriedhofDialog.c:87` |
| 3 | Question shown | click-ok |  | Question shown | The server rejected the move (status 2); text 0x411b tells the player and the question stays. |  | `gv_SendMoveSlotEntry` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_RunFriedhofDialog.c:83` |
| 4 | Question shown | click-cancel |  | Returned 0 | The player presses the cancel button. |  |  | `d2_RunFriedhofDialog.c:92` |
| 5 | Question shown | right-click |  | Returned 0 | The player right clicks, which dismisses the dialog. |  |  | `d2_RunFriedhofDialog.c:60` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunFriedhofDialog(entity, a2, a3, choice) | The game calls this function. |
| `click-ok` | First item of text 0x4116 | The player presses the OK entry. |
| `click-cancel` | Second item of text 0x4116 | The player presses the cancel entry; the code compares d2_CurrentElementId with the second list item, not the action code. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_owner` | input | bool | 0 |  | The graveyard owner slot is the local player. |
| `can_pay` | input | bool | 1 |  | gm_CheckEntityStock(local player, 16000, town). |
| `server_ok` | input | bool | 1 |  | cm_GetCommandStatus of the move is not 2. |
| `ret` | output | int | 0 |  | Return value: 1 when the slot was taken. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunFriedhofDialog` | C source | RELOC | GOLDTL `0x0058c890` | [`d2_RunFriedhofDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunFriedhofDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- While waiting for the server the dialog pumps main_RunFrameLoop with flags 0x20007 and then sets main_LoopFlags to 0x677c7 (lines 77 to 80).
