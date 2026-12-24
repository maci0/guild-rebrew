# Kirche menu loop

Generated from [`data/ui/ui-d2-kirche-menu.json`](../../data/ui/ui-d2-kirche-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu in the Kirche (church). The entries depend on d2_SelectedEntityUiFlags bit 0x200 and on whether the church belongs to another player. Clicks open the sermon, baptism, confession or donation dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-kirche-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Kirche menu loop](../../svg/ui/ui-d2-kirche-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: click-predigt [ui_flag_200]
    s1 --> s1: click-weihwasser [ui_flag_200 || (foreign && owned)]
    s1 --> s1: click-beichtstuhl [foreign && owned && beicht_ok]
    s1 --> s1: click-spende [foreign && owned]
    s1 --> s1: key-30 [cheat]
    s1 --> s2: loop-end
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The player is not in this room view. The menu function has not been called. |  |
| Menu loop |  | normal | The player is inside the Kirche (church). The owner sees sermon and baptism, a visitor sees confession, donation and baptism. Frame mask 0x67fff. | [Kirche donation dialog](ui-d2-kirche-spenden-dialog.md) |
| Closed |  | final | The player has left the church. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Menu loop | The player enters the church and the hotspot list is cleared. | `opened = 0` | `d2_ClearStatusTextSlots` | `d2_RunKircheMenu:12` |
| 1 | Menu loop | click-predigt | `ui_flag_200` | Menu loop | The player clicks the pulpit hotspot and the Predigt (sermon) dialog opens. Bit 0x200 is read as: the player controls this building. | `opened = 1` | `d2_RunChurchSermonDialog` | `d2_RunKircheMenu:31` |
| 2 | Menu loop | click-weihwasser | `ui_flag_200 \|\| (foreign && owned)` | Menu loop | The player clicks the holy water font and the Taufe (baptism) dialog opens. With both conditions true the baptism dialog is called from d2_RunKircheMenu:34 and again from d2_RunKircheMenu:45. | `opened = 2` | `d2_RunTaufeDialog` | `d2_RunKircheMenu:34` |
| 3 | Menu loop | click-beichtstuhl | `foreign && owned && beicht_ok` | Menu loop | A visitor clicks the confessional. It is only offered when the church has a confessional object (type 0xf2). | `opened = 3` | `d2_OpenBeichteDialog` | `d2_RunKircheMenu:39` |
| 4 | Menu loop | click-spende | `foreign && owned` | Menu loop | A visitor clicks the donation box and the Spenden (donation) dialog opens. | `opened = 4` | `d2_RunKircheSpendenDialog` | `d2_RunKircheMenu:42` |
| 5 | Menu loop | key-30 | `cheat` | Menu loop | With the all entities controllable cheat active, key 0x30 opens the confession dialog directly. | `opened = 3` | `d2_OpenBeichteDialog` | `d2_RunKircheMenu:50` |
| 6 | Menu loop | loop-end |  | Closed | The player leaves the room or the frame loop is ended from outside. The menu function returns to its caller. |  |  | `d2_RunKircheMenu:13` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunKircheMenu(e, msg) | The game calls this function to open the screen. |
| `click-predigt` | Click contact_PREDIGT | The player clicks the pulpit hotspot (contact_PREDIGT). |
| `click-weihwasser` | Click ob_WEIHWASSERBECKEN | The player clicks the holy water font. |
| `click-beichtstuhl` | Click ob_KIRCHE_BEICHTSTUHLRAUM | The player clicks the confessional. |
| `click-spende` | Click ob_SPENDENKAESTCHEN | The player clicks the donation box. |
| `key-30` | Key scancode 0x30 with no click | io_LastKeyScancode is 0x30 and sv_ClickedObjekt is 0. |
| `loop-end` | main_RunFrameLoop returns 0 | The frame loop reports that this room menu is over, for example because the player left the room. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ui_flag_200` | input | bool | 0 |  | d2_SelectedEntityUiFlags & 0x200. Enables contact_PREDIGT and ob_WEIHWASSERBECKEN. |
| `foreign` | input | bool | 1 |  | Word e+0x27 differs from gm_LocalPlayerSlot. |
| `owned` | input | bool | 1 |  | Word e+0x27 is not 0xffff. |
| `beicht_ok` | input | bool | 1 |  | gm_QueryEntities(e+0x5d, 2, 6, 0, 0xf2) is nonzero, so ob_KIRCHE_BEICHTSTUHLRAUM is registered. |
| `cheat` | input | bool | 0 |  | gm_AllEntitiesControllable is nonzero. |
| `opened` | output | int | 0 | 0 = none, 1 = d2_RunChurchSermonDialog, 2 = d2_RunTaufeDialog, 3 = d2_OpenBeichteDialog, 4 = d2_RunKircheSpendenDialog | Last sub dialog started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunKircheMenu` | C source | RELOC | GOLDTL `0x005acc80` | [`d2_RunKircheMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunKircheMenu.c) |

## Sub-machines

- [Kirche donation dialog](ui-d2-kirche-spenden-dialog.md): Modal Spenden (donation) dialog in a church owned by another player. Four prechecks can skip it. If the local player cannot afford 1 percent of the combined wealth it only shows a refusal text. Otherwise the donate button moves the credits, raises favor with the owner and with every other person of the owner's faith, and closes.

## Notes

- The click dispatch at d2_RunKircheMenu:37 only tests e+0x27 against gm_LocalPlayerSlot, while registration at d2_RunKircheMenu:18 also needs e+0x27 != 0xffff. For an unowned church the handles keep their old values. The guards model the registered case.
- Addresses: GOLD 0x005a3960, GOLDDE 0x005a3810, GOLDTL 0x005acc80 and GOLDDETL 0x00591790.
