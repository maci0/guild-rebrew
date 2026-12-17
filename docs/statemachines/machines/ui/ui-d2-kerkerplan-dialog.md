# Kerkerplan dialog

Generated from [`data/ui/ui-d2-kerkerplan-dialog.json`](../../data/ui/ui-d2-kerkerplan-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal read only list of the Kerkerplan (dungeon roster). It needs a query hit of type 0xba in the building, lists every person of the entity table who is held (+0x1b1 above 0) and is not kept as hostage in a thieves guild building, and closes on a right click.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-kerkerplan-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Kerkerplan dialog](../../svg/ui/ui-d2-kerkerplan-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Query check" as s1
    state "Dialog loop" as s2
    state "Closed" as s3
    state "Rejected" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [!query_hit]
    s1 --> s2
    s2 --> s2: right-click
    s2 --> s3: frame [close_requested]
    s2 --> s2: frame
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not open. The player has not triggered it yet. |  |
| Query check |  | choice | The game checks that the dungeon has the object (type 0xba) that carries the roster. |  |
| Dialog loop |  | normal | The player reads the Kerkerplan, a list of characters, and can only close it. Form locations\kerker\kerkerplan, frame mask 0x677c7. Text 0x19ad is the header, text 0x19ae one line per listed slot. |  |
| Closed |  | final | The roster is closed and the camera returns to normal play. d3_EndCameraAndUiMode then d2_DestroyForm. |  |
| Rejected |  | final | The dungeon has no roster object, so nothing was shown. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Query check | The player asks to see the dungeon roster. | `empty_text = 0`<br>`close_requested = 0` |  | `0x005aceb0` |
| 1 | Query check | automatic | `!query_hit` | Rejected | No roster object of type 0xba exists in this building. The function returns without a dialog. |  |  | `0x005aceb0` |
| 2 | Query check | automatic |  | Dialog loop | The roster opens. It lists every held person (byte +0x1b1 nonzero) who is not a hostage in a thieves guild building, numbered from 1 with the person's name index, or a placeholder line (text 0x19af) when there is none. The list is not limited to this building. | `empty_text = listed == 0` | `d2_LoadForm` `d2_CenterDialogWindows` `d2_SetForm` `io_AppendText` `gm_IsActiveWithoutThievesGuild` | `0x005aceb0` |
| 3 | Dialog loop | right-click |  | Dialog loop | The player right clicks to dismiss the dialog. Nothing is sent; the loop ends on the next frame. | `close_requested = 1` |  | `0x005aceb0` |
| 4 | Dialog loop | frame | `close_requested` | Closed | The frame loop sees the close request and ends. The form is removed and the player is back in the game view. |  | `d3_EndCameraAndUiMode` `d2_DestroyForm` | `0x005aceb0` |
| 5 | Dialog loop | frame |  | Dialog loop | A frame passes with no close request. The dialog stays on screen. |  |  | `0x005aceb0` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunKerkerplanDialog(obj) | The game calls this function to open the screen. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the common way to dismiss a dialog. |
| `frame` | main_RunFrameLoop returns | One pass of the modal frame loop: the game draws a frame, reads input and reports whether the dialog should go on. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `query_hit` | input | bool | 1 |  | gm_QueryEntities(building+0x5d, 1, 0, 0xba) is nonzero. |
| `listed` | input | int | 0 | 0..767 | Number of entity slots that pass gm_IsActiveWithoutThievesGuild: byte +0x1b1 (rounds still held) is nonzero and no building of category 4 (thieves guild) has the person's id in its hostage field +0x65. The walk covers the whole entity table (0x7f4ca0..0x85a0a0, 767 slots of 0x21c). |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `empty_text` | output | bool | 0 |  | Text 0x19af was appended because no slot was listed. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunKerkerplanDialog` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005aceb0` | [`d2_RunKerkerplanDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunKerkerplanDialog.c) |

## Notes

- GOLDTL and GOLDDETL are NEAR_MATCHING, GOLD is SIZE_MISMATCH. The GOLDTL decompile of 0x005aceb0 shows the same control flow as the C body: slot walk from 0x7f4ca0 to 0x85a0a0 in steps of 0x21c.
- GOLD 0x005a3b90 was read and has the same flow: gm_QueryEntities(list, 1, 0, 0xba) at 0x005a3ba3, form "locations\kerker\kerkerplan" (0x62bffc) at 0x005a3bb5, texts 0x19ad, 0x19ae per entry and 0x19af when none, slot walk 0x770b80..0x7d5f80 in steps of 0x21c (0x005a3be6..0x005a3c1d), loop flags 0x677c7, then d3_EndCameraAndUiMode and d2_FreeWindowSlot (the GOLD name of the form destroy call, 0x005a3c5f).
