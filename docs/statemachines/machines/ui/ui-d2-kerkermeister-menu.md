# Kerkermeister menu loop

Generated from [`data/ui/ui-d2-kerkermeister-menu.json`](../../data/ui/ui-d2-kerkermeister-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu at the Kerkermeister (jailer). While the local player's slot field +0x1b1 is above 0 it offers contact_BESTECHEN and opens the bribe dialog on a click. It ends when main_RunFrameLoop returns 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-kerkermeister-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![Kerkermeister menu loop](../../svg/ui/ui-d2-kerkermeister-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: click-bribe [flag_1b1 && has_owner]
    s1 --> s2: loop-end
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The player is not in this room view. The menu function has not been called. |  |
| Menu loop |  | normal | The player faces the Kerkermeister (jailer). While the player is held (+0x1b1 above 0) the bribe hotspot is offered, so a prisoner can try to buy his release. The first main_RunFrameLoop call happens before any text is registered. | [Kerkermeister bribe dialog](ui-d2-kerkermeister-bribe-dialog.md) |
| Closed |  | final | The player has walked away from the jailer. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | The player walks up to the jailer and the hotspot list is cleared. | `opened = 0` | `d2_ClearStatusTextSlots` | `d2_RunKerkermeisterMenu.c:18` |
| 1 | Menu loop | click-bribe | `flag_1b1 && has_owner` | Menu loop | The imprisoned player clicks the bribe hotspot and the bribe dialog opens. It only works while the local player's field +0x1b1 (rounds still held) is above 0 and word +0x27 of the building (its owner slot) is not 0xffff. | `opened = 1` | `d2_RunKerkermeisterBribeDialog` | `d2_RunKerkermeisterMenu.c:29` |
| 2 | Menu loop | loop-end |  | Closed | The player leaves the room or the frame loop is ended from outside. The menu function returns to its caller. |  |  | `d2_RunKerkermeisterMenu.c:32` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunKerkermeisterMenu(obj) | The game calls this function to open the screen. |
| `click-bribe` | Click contact_BESTECHEN | The player clicks the contact_BESTECHEN (bribe) hotspot at the jailer. |
| `loop-end` | main_RunFrameLoop returns 0 | The frame loop reports that this room menu is over, for example because the player left the room. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `flag_1b1` | input | bool | 1 |  | Field +0x1b1 of the local player's entity slot is above 0: the rounds the player is still held (jail, kidnapping, ransom), so the player is a prisoner. Also selects the frame loop mask 0x677ff instead of 0x67fff. |
| `has_owner` | input | bool | 1 |  | Word obj+0x27 is not 0xffff. |
| `opened` | output | bool | 0 |  | d2_RunKerkermeisterBribeDialog was started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunKerkermeisterMenu` | C source | RELOC | GOLDTL `0x005ad260` | [`d2_RunKerkermeisterMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunKerkermeisterMenu.c) |

## Sub-machines

- [Kerkermeister bribe dialog](ui-d2-kerkermeister-bribe-dialog.md): Modal dialog that bribes the Kerkermeister (jailer, office type 0x11). Two prechecks can end it with a message box. In the loop the confirm button sends the money transfer and an action packet of type 0x39, HE_KERKER_MEISTER_BESTECHEN (bribe the jailer), then closes.
