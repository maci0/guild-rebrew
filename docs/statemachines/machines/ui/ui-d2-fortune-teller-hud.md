# Fortune teller menu

Generated from [`data/ui/ui-d2-fortune-teller-hud.json`](../../data/ui/ui-d2-fortune-teller-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Public places and guild houses](map-ui-places.md)

Menu loop at the fortune teller with the single contact FLUCH_WIRKEN (cast a curse).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-fortune-teller-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 4 | 4 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Fortune teller menu](../../svg/ui/ui-d2-fortune-teller-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "d2_RunBlutracheDialog" as s2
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
| d2_RunBlutracheDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| Loop ended |  | final | The player is no longer at the fortune teller. main_RunFrameLoop returned 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | open |  | Menu loop | The game calls the function, which starts this dialog. |  | `d2_ClearStatusTextSlots` | `d2_RunFortuneTellerHud.c:20` |
| 1 | Menu loop | click-fluch |  | d2_RunBlutracheDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunBlutracheDialog` | `d2_RunFortuneTellerHud.c:23` |
| 2 | d2_RunBlutracheDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunFortuneTellerHud.c:20` |
| 3 | Menu loop | leave |  | Loop ended | The frame loop ends, for example because the player left the room. |  |  | `d2_RunFortuneTellerHud.c:20` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunFortuneTellerHud() | The menu function is called. |
| `click-fluch` | Click contact_FLUCH_WIRKEN | The player clicks the room object registered under this contact name. |
| `sub-closed` | Nested dialog returns | The dialog opened from the menu has returned. |
| `leave` | main_RunFrameLoop returns 0 | The frame loop ends, for example when the player leaves the building or a close is requested. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunFortuneTellerHud` | C source | RELOC | GOLDTL `0x005e68e0` | [`d2_RunFortuneTellerHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunFortuneTellerHud.c) |
| `d2_RunFortuneTellerHud` | C source | RELOC | GOLD `0x005d9c70` | [`d2_RunFortuneTellerHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunFortuneTellerHud.c) |

## Notes

- The contact name says curse while the callee is named d2_RunBlutracheDialog (blood feud) in the current source. The callee orders a curse (action 0x9d), so the contact name is right.
- Loop flags 0x67fff.
- GOLD edition: the body is GOLD 0x005d9c70, the same 100 bytes with the same contact and loop flags. Its callee is GOLD 0x005d8de0, the GOLD twin of d2_RunBlutracheDialog.
