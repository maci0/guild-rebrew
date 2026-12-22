# Modal message box

Generated from [`data/ui/ui-d2-modal-message-box.json`](../../data/ui/ui-d2-modal-message-box.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal message box. A reentrancy lock makes a nested call return 0 at once. Buttons form a radio group; button action 2 returns the selected index plus 1, button action 1 or the Escape key returns 0. Flag bits add a timeout gauge, an auto close after 500 game ticks and a keep on top mode.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-modal-message-box)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 3 | 6 | `d2_ModalMsgBoxActiveLock` |

Reviewed: a second reader compared every transition with the code.

![Modal message box](../../svg/ui/ui-d2-modal-message-box.svg)

```mermaid
stateDiagram-v2
    state "Not shown" as s0
    state "Box open" as s1
    state "Nested call returned 0" as s2
    [*] --> s0
    s0 --> s1: call
    s1 --> s2: call [locked]
    s1 --> s0: btn2
    s1 --> s0: btn1
    s1 --> s0: rmb
    s1 --> s0: timeout [(flags & 4) != 0]
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not shown | `0` | initial | No message box of this kind is on screen. |  |
| Box open | `1` | normal | Loop flags are main_LoopFlags without mask 0x38, or 0x717c6 with flag 8. d2_UpdateRadioGroup runs every frame. |  |
| Nested call returned 0 |  | final | A second box was requested while one is already open; the request is dropped and reports 0 (no). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not shown | call |  | Box open | A message or question is put in front of the player and the game waits for the answer. | `locked = 1`<br>`result = 0` | `d2_LoadForm` `d2_SetForm` `io_AppendText` `d2_CenterDialogWindows` `d2_CreateRadioGroup` `d2_AddToRadioGroup` `d2_SelectRadioGroup` `d2_AddWindowValueGauge` | `d2_ShowModalMessageBox.c:80` |
| 1 | Box open | call | `locked` | Nested call returned 0 | Only reachable from code that runs inside the box frame loop. |  |  | `d2_ShowModalMessageBox.c:62` |
| 2 | Box open | btn2 |  | Not shown | The player confirms. The caller gets the chosen button number, so any nonzero value means yes. | `result = sel + 1`<br>`locked = 0` | `d2_ClearRadioGroup` `d2_DestroyForm` | `d2_ShowModalMessageBox.c:116` |
| 3 | Box open | btn1 |  | Not shown | The player cancels with the cancel button or Escape; the caller gets 0, meaning no. | `result = 0`<br>`locked = 0` | `d2_ClearRadioGroup` `d2_DestroyForm` | `d2_ShowModalMessageBox.c:120` |
| 4 | Box open | rmb |  | Not shown | The result keeps its value, 0 unless a button fired in the same frame. | `locked = 0` | `d2_ClearRadioGroup` `d2_DestroyForm` | `d2_ShowModalMessageBox.c:124` |
| 5 | Box open | timeout | `(flags & 4) != 0` | Not shown | The box was opened with the auto close flag and its 500 game ticks are over, so it disappears by itself. | `locked = 0` | `d2_ClearRadioGroup` `d2_DestroyForm` | `d2_ShowModalMessageBox.c:130` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |
| `btn2` | Button action 2 (confirm) | The player presses the confirm button (dialog button action 2). |
| `btn1` | Button action 1 or key scancode 1 (Escape) | The player presses the cancel button (dialog button action 1). |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `timeout` | gm_GameTicks passes start + 500 | The auto close time of 500 game ticks has passed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `locked` | internal | bool | 0 |  | d2_ModalMsgBoxActiveLock: a box of this kind is already open. |
| `flags` | input | int | 0 |  | Flags argument. Form by flag: 2 Messagebox_Autosize, 0x10 Messagebox_BIG, 0x20 Messagebox_VERY_BIG, 0x100 Messagebox_NONE_PERGA, else Messagebox. 4 auto close after 500 ticks, 8 loop flags 0x717c6, 0x40 bring to front every frame, 0x80 show a 0 to 500 tick gauge. |
| `sel` | input | int | 0 | 0..3 | Selected radio item. |
| `result` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowModalMessageBox` | C source | RELOC | GOLDTL `0x00526120` | [`d2_ShowModalMessageBox.c`](../../../../src/Develop/Units/d2.v1/d2_ShowModalMessageBox.c) |

## Notes

- Button actions count only while d2_HoveredWindow is the text window of the box; the Escape key works regardless.
- Callers in this slice pass flags 0 for an information box, 1 or 0x101 for a yes/no question and test the result for nonzero. Mask 1 is not tested inside this function; the buttons come from the text markup.
