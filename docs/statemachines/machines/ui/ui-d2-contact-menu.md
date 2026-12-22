# Zigeuner contact menu

Generated from [`data/ui/ui-d2-contact-menu.json`](../../data/ui/ui-d2-contact-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Public places and guild houses](map-ui-places.md)

Menu loop that offers the Blutrache (blood feud) and Ehrerbietung (homage) contacts when mask 0x200 of d2_SelectedEntityUiFlags is set.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-contact-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 5 | 6 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Zigeuner contact menu](../../svg/ui/ui-d2-contact-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "d2_RunZigeunerBlutracheDialog" as s2
    state "d2_RunEhrerbietungDialog" as s3
    state "Loop ended" as s4
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-blutrache [ui_flags & 0x200]
    s1 --> s3: click-ehrerbietung [ui_flags & 0x200]
    s2 --> s1: sub-closed
    s3 --> s1: sub-closed
    s1 --> s4: leave
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Menu loop |  | normal | Each frame registers the contact texts, then tests sv_ClickedObjekt. |  |
| d2_RunZigeunerBlutracheDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_RunEhrerbietungDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| Loop ended |  | final | The player is no longer at the Zigeuner (gypsies) and their contacts can no longer be clicked. main_RunFrameLoop returned 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | open |  | Menu loop | The game calls the function, which starts this dialog. |  | `d2_ClearStatusTextSlots` | `d2_RunContactMenu.c:15` |
| 1 | Menu loop | click-blutrache | `ui_flags & 0x200` | d2_RunZigeunerBlutracheDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunZigeunerBlutracheDialog` | `d2_RunContactMenu.c:23` |
| 2 | Menu loop | click-ehrerbietung | `ui_flags & 0x200` | d2_RunEhrerbietungDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunEhrerbietungDialog` | `d2_RunContactMenu.c:26` |
| 3 | d2_RunZigeunerBlutracheDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunContactMenu.c:16` |
| 4 | d2_RunEhrerbietungDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunContactMenu.c:16` |
| 5 | Menu loop | leave |  | Loop ended | The frame loop ends, for example because the player left the room. |  |  | `d2_RunContactMenu.c:16` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunContactMenu() | The menu function is called. |
| `click-blutrache` | Click contact_BLUTRACHE | The player clicks the room object registered under this contact name. |
| `click-ehrerbietung` | Click contact_EHRERBIETUNG | The player clicks the room object registered under this contact name. |
| `sub-closed` | Nested dialog returns | The dialog opened from the menu has returned. |
| `leave` | main_RunFrameLoop returns 0 | The frame loop ends, for example when the player leaves the building or a close is requested. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ui_flags` | input | int | 512 |  | d2_SelectedEntityUiFlags. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunContactMenu` | C source | RELOC | GOLDTL `0x005e6840` | [`d2_RunContactMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunContactMenu.c) |

## Sub-machines

- [Ehrerbietung (homage) dialog](ui-d2-ehrerbietung-dialog.md): Zigeuner (gypsy camp) action that pays homage to a chosen person. The player picks a target, sets 2 to 8 points on a gauge and confirms; the target gains five times that in favour.

## Notes

- GoldTL and GoldDETL only. Loop flags 0x67fff.
- The two contact handles (x, y) start at 0 and keep their last value when mask 0x200 is cleared, so a click on a contact registered in an earlier frame still opens its dialog (lines 15 to 25). The ui_flags guard on the click transitions models only the usual case.
