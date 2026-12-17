# Sell objects confirmation

Generated from [`data/ui/ui-d2-sell-objects-dialog.json`](../../data/ui/ui-d2-sell-objects-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Sums the price of up to 32 objects, offers 40 percent of it in a yes/no message box and on yes removes the objects and credits the local player.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-sell-objects-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Sell objects confirmation](../../svg/ui/ui-d2-sell-objects-dialog.svg)

```mermaid
stateDiagram-v2
    state "Entry check" as s0
    state "Returned∶ count is 0 or above 0x20" as s1
    state "Message box 0xdc with flags 0x101" as s2
    state "Returned" as s3
    [*] --> s0
    s0 --> s1: call [n ＞ 0x20 || n == 0]
    s0 --> s2: call
    s2 --> s3: answer [yes]
    s2 --> s3: answer [!yes]
    s1 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Entry check |  | initial | The player wants to sell one or more owned objects. |  |
| Returned: count is 0 or above 0x20 |  | final | There is nothing to sell or the list is longer than 32 objects, so no offer is made. |  |
| Message box 0xdc with flags 0x101 |  | normal | One object shows its name text (id * 2 + 0x9a8), several show text 0xc10. Language 0 and 1 order the arguments differently. |  |
| Returned |  | final | The sale question is settled, either way. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Entry check | call | `n > 0x20 \|\| n == 0` | Returned: count is 0 or above 0x20 | The list is empty or too long, so the request is ignored. |  |  | `d2_SellObjectsDialog.c:22` |
| 1 | Entry check | call |  | Message box 0xdc with flags 0x101 | The game offers 40 percent of the combined object value and asks the player to confirm. |  | `eval_ObjektPreis2Credits` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_SellObjectsDialog.c:26` |
| 2 | Message box 0xdc with flags 0x101 | answer | `yes` | Returned | The player accepts: the objects are removed and the money is credited. | `sold = 1` | `gm_RemoveClientEntityLink` `cm_RequestMoveCredits` | `d2_SellObjectsDialog.c:48` |
| 3 | Message box 0xdc with flags 0x101 | answer | `!yes` | Returned | The player declines and keeps the objects. |  |  | `d2_SellObjectsDialog.c:48` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |
| `answer` | Message box answered | The player answers the yes/no message box. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `n` | input | int | 1 | 0..40 | Number of objects. |
| `yes` | input | bool | 1 |  | d2_ShowModalMessageBox(buf, 0x101) != 0. |
| `sold` | output | bool | 0 |  | Objects were removed and the money requested. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_SellObjectsDialog` | C source | RELOC | GOLDTL `0x005b9cb0` | [`d2_SellObjectsDialog.c`](../../../../src/Develop/Units/d2.v1/d2_SellObjectsDialog.c) |
