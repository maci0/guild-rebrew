# Fluch (curse) contact menu

Generated from [`data/ui/ui-d2-curse-contact-dialog.json`](../../data/ui/ui-d2-curse-contact-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Public places and guild houses](map-ui-places.md)

Menu loop with a single contact that casts a curse on the selected character.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-curse-contact-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 4 | 4 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Fluch (curse) contact menu](../../svg/ui/ui-d2-curse-contact-dialog.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "he_ApplyFluchEffect" as s2
    state "Loop ended" as s3
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-fluch
    s2 --> s1: sub-closed
    s1 --> s3: leave
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Menu loop |  | normal | Each frame registers the contact texts, then tests sv_ClickedObjekt. |  |
| he_ApplyFluchEffect |  | normal | Nested call. The menu loop resumes when it returns. |  |
| Loop ended |  | final | The menu that offers the Fluch (curse) is over. main_RunFrameLoop returned 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | open |  | Menu loop | The game calls the function, which starts this dialog. |  | `d2_ClearStatusTextSlots` | `d2_RunCurseContactDialog.c:11` |
| 1 | Menu loop | click-fluch |  | he_ApplyFluchEffect | The player clicks this contact in the room and its dialog opens. |  | `he_ApplyFluchEffect` | `d2_RunCurseContactDialog.c:14` |
| 2 | he_ApplyFluchEffect | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunCurseContactDialog.c:11` |
| 3 | Menu loop | leave |  | Loop ended | The frame loop ends, for example because the player left the room. |  |  | `d2_RunCurseContactDialog.c:11` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunCurseContactDialog() | The menu function is called. |
| `click-fluch` | Click contact_FLUCH_WIRKEN | The player clicks the room object registered under this contact name. |
| `sub-closed` | Nested dialog returns | The dialog opened from the menu has returned. |
| `leave` | main_RunFrameLoop returns 0 | The frame loop ends, for example when the player leaves the building or a close is requested. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunCurseContactDialog` | C source | RELOC | GOLD `0x005d9c70` | [`d2_RunCurseContactDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunCurseContactDialog.c) |

## Notes

- GOLD 0x005d9c70 is the GOLD edition of d2_RunFortuneTellerHud (GoldTL 0x005e68e0, machine ui-d2-fortune-teller-hud): same 100 bytes, same contact and loop flags. Its callee, named he_ApplyFluchEffect here, is GOLD 0x005d8de0 (1103 bytes, no source), the GOLD twin of d2_RunBlutracheDialog: it loads the form Locations\zigeuner\blutrache, so it is a dialog. The loop continues after it returns.
- Loop flags 0x67fff.
