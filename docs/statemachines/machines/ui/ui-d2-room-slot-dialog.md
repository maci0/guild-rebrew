# New storage slot dialog

Generated from [`data/ui/ui-d2-room-slot-dialog.json`](../../data/ui/ui-d2-room-slot-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal dialog Handel_Lager_Neuer_Slot that offers up to two purchase buttons for a new slot. The offered buttons depend on the room type and on the slot counts against the building prototype limits. It returns 0 for no purchase, 1 for the first button and 2 for the second.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-room-slot-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![New storage slot dialog](../../svg/ui/ui-d2-room-slot-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Build form" as s1
    state "Dialog loop" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: [room_116]
    s1 --> s2
    s2 --> s2: press-a [has_a]
    s2 --> s2: press-b [has_b]
    s2 --> s2: press-close
    s2 --> s2: right-click
    s2 --> s3: frame [close_requested]
    s2 --> s2: frame
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The storage slot dialog is not shown. |  |
| Build form |  | choice | The dialog decides which kinds of new storage slot it can still offer for this room and building type. Text 0x10b is the header. A full slot kind gets text 0x110 or 0x111 instead of a button. Text 0x10f closes the list. |  |
| Dialog loop |  | normal | The player sees the offer for a new storage slot, with a button per slot kind that is still available and a notice for each kind that is full. |  |
| Closed |  | final | The dialog is gone and the caller learns which slot kind the player bought, if any. d2_DestroyForm, then the result is returned. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Build form | The form is loaded and gets its heading. | `result = 0`<br>`close_requested = 0`<br>`has_a = 0`<br>`has_b = 0` | `d2_LoadForm` `d2_CenterDialogWindows` `io_AppendText` | `d2_RunRoomSlotDialog.c:40` |
| 1 | Build form | automatic | `room_116` | Dialog loop | Room type 0x116 has a single slot kind. It is offered unless the building type's limit for it is reached. | `has_a = !a_full` | `io_AppendText` `d2_GetWindowListItem` | `d2_RunRoomSlotDialog.c:58` |
| 2 | Build form | automatic |  | Dialog loop | Other rooms have two slot kinds. Each is offered unless the building type's limit for that kind is reached. | `has_a = !a_full`<br>`has_b = !b_full` | `io_AppendText` `d2_GetWindowListItem` | `d2_RunRoomSlotDialog.c:43` |
| 3 | Dialog loop | press-a | `has_a` | Dialog loop | The player buys the first slot kind. The caller performs the purchase. | `result = 1`<br>`close_requested = 1` |  | `d2_RunRoomSlotDialog.c:67` |
| 4 | Dialog loop | press-b | `has_b` | Dialog loop | The player buys the second slot kind. The caller performs the purchase. | `result = 2`<br>`close_requested = 1` |  | `d2_RunRoomSlotDialog.c:71` |
| 5 | Dialog loop | press-close |  | Dialog loop | The player closes the dialog without buying. | `close_requested = 1` |  | `d2_RunRoomSlotDialog.c:75` |
| 6 | Dialog loop | right-click |  | Dialog loop | The player cancels without buying. | `close_requested = 1` |  | `d2_RunRoomSlotDialog.c:79` |
| 7 | Dialog loop | frame | `close_requested` | Closed | The dialog is destroyed and the choice goes back to the caller. |  | `d2_DestroyForm` | `d2_RunRoomSlotDialog.c:82` |
| 8 | Dialog loop | frame |  | Dialog loop | Nothing asked for a close, so the dialog stays on screen for another frame. |  |  | `d2_RunRoomSlotDialog.c:82` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunRoomSlotDialog(room, building, slotCountA, slotCountB) | The player asked for a new slot in a storage room of a building. |
| `press-a` | First purchase button pressed | The player accepts the first slot offer. |
| `press-b` | Second purchase button pressed | The player accepts the second slot offer. |
| `press-close` | Other button with action 1 | The player presses the dialog's own close control. d2_DialogButtonAction equals 1 on an element that is neither purchase button. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the general cancel gesture of the 2D UI. |
| `frame` | main_RunFrameLoop returns | One frame of the game ran (input, rendering, network) and control came back to the dialog. Frame mask 0x677c7. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `room_116` | input | bool | 0 |  | *room equals 0x116. Then only one button exists and it is limited by prototype field dimension_242. |
| `a_full` | input | bool | 0 |  | slotCountA has reached the prototype limit (dimension_240, or dimension_242 for room 0x116). |
| `b_full` | input | bool | 0 |  | slotCountB has reached prototype field dimension_241. |
| `has_a` | internal | bool | 0 |  | Button x_dlg exists (text 0x10c, or 0x10e for room 0x116). |
| `has_b` | internal | bool | 0 |  | Button y_dlg exists (text 0x10d). |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `result` | output | int | 0 | 0 = nothing chosen, 1 = first button, 2 = second button | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunRoomSlotDialog` | C source | RELOC | GOLDTL `0x005bdfc0` | [`d2_RunRoomSlotDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunRoomSlotDialog.c) |

## Notes

- The button texts take the argument 0x1f40 (8000). The caller acts on the return value. This function sends no command.
- GOLD, GOLDDETL and GOLDTL are RELOC. The source has no edition differences besides the function address.
