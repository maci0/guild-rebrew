# Trade route: choose good

Generated from [`data/ui/ui-d2-choose-routing-good-dialog.json`](../../data/ui/ui-d2-choose-routing-good-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Icon picker for the goods of a trade route. One button per route item with a value and positive weight, plus an empty entry and an OK item. Returns the picked good or 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-choose-routing-good-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 4 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Trade route: choose good](../../svg/ui/ui-d2-choose-routing-good-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Icons shown" as s1
    state "Good picked" as s2
    state "Returned" as s3
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-good
    s1 --> s1: click-empty
    s2 --> s3: frame
    s1 --> s3: click-ok
    s1 --> s3: right-click
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Icons shown |  | normal | Form misc\routing_choose_good_enhanced. Icons are laid out four per row, 64 pixels apart. |  |
| Good picked |  | normal | result is nonzero; the close is requested in the next frame. A click in that frame is still matched after the close request and overwrites result, so a click on the empty entry then returns 0. |  |
| Returned |  | final | d2_DestroyForm and io_ClearInputState. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Icons shown | The game calls the function, which starts this dialog. | `ret = 0` | `d2_LoadForm` `d2_AddElementToWindow` | `d2_RunChooseRoutingGoodDialog.c:78` |
| 1 | Icons shown | click-good |  | Good picked | The player picks a good for the route. | `ret = good` |  | `d2_RunChooseRoutingGoodDialog.c:107` |
| 2 | Icons shown | click-empty |  | Icons shown | The empty entry carries value 0, so it does not close the dialog. | `ret = 0` |  | `d2_RunChooseRoutingGoodDialog.c:107` |
| 3 | Good picked | frame |  | Returned | The pick is taken over and the picker closes. |  |  | `d2_RunChooseRoutingGoodDialog.c:100` |
| 4 | Icons shown | click-ok |  | Returned | The player closes the picker without a good. |  |  | `d2_RunChooseRoutingGoodDialog.c:101` |
| 5 | Icons shown | right-click |  | Returned | The player right clicks, which dismisses the dialog. |  |  | `d2_RunChooseRoutingGoodDialog.c:100` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunChooseRoutingGoodDialog(ctx, list) | The game calls this function. |
| `click-good` | Click a good icon | The player clicks this control of the dialog. |
| `click-empty` | Click the empty entry (resource 0x527) | The player clicks this control of the dialog. |
| `click-ok` | OK item (text 0x7d) | The player presses the OK entry. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |
| `frame` | Next frame | One more pass of the frame loop without player input. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `good` | input | int | 5 | 1..255 | Value of the clicked item (resource id is value + 0xdf). |
| `ret` | output | int | 0 |  | Return value: picked good, 0 for none. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunChooseRoutingGoodDialog` | C source | RELOC | GOLDTL `0x004bea00` | [`d2_RunChooseRoutingGoodDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunChooseRoutingGoodDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- At most 10 entry ids fit the local array (nine goods plus the empty entry); the code does not bound the count (lines 52 and 82).
- GOLD loads the form from an absolute address and uses other control field offsets (lines 15 to 29).
- Loop flags 0x657c7.
